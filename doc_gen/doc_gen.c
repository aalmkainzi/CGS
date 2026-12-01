#include "cgs.h"
#include <assert.h>
#include <ctype.h>

#define non_newline_whitespace " \f\r\t\v"
#define whitespace non_newline_whitespace "\n"
#define ident_charset "_0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"

#define free_list(head, ...)     \
    do                           \
    {                            \
        auto _n = head;          \
        while (_n)               \
        {                        \
            __VA_ARGS__          \
            auto tmp = _n;       \
            _n       = _n->next; \
            free(tmp);           \
        }                        \
    } while (0)

#define TYPE_KIND_LIST(X, arg) \
    X(anystr_t, arg)           \
    X(mutstr_t, arg)           \
    X(CGS_StrView, arg)        \
    X(CGS_StrView_Ptr, arg)    \
    X(CGS_StrBuf, arg)         \
    X(CGS_StrBuf_Ptr, arg)     \
    X(CGS_DStr, arg)           \
    X(CGS_DStr_Ptr, arg)       \
    X(CGS_MutStrRef, arg)      \
    X(CGS_Allocator, arg)      \
    X(CGS_Allocator_Ptr, arg)  \
    X(CGS_Error, arg)          \
    X(CGS_Writer, arg)         \
    X(CGS_Writer_Ptr, arg)     \
    X(CGS_ChainWriter, arg)    \
    X(CGS_LenWriter, arg)      \
    X(CGS_Result, arg)

#define TYPE_KIND_ENUM_VARIANT(T, arg) TYPE_KIND_##T,

typedef enum TypeKind
{
    TYPE_KIND_LIST(TYPE_KIND_ENUM_VARIANT, ignore)

    TYPE_KIND_OTHER,
    TYPE_KIND_COUNT,
} TypeKind;

typedef struct Type
{
    TypeKind kind;
    TypeKind of; // for CGS_Result. If we ever decide to use CGS_Tuple, we may need a more robust system
    CGS_StrView view;
} Type;

#undef TYPE_KIND_ENUM_VARIANT

typedef struct Arg Arg;

typedef struct Overload
{
    Type return_type;
    CGS_StrView name;

    struct Arg
    {
        Type type;
        CGS_StrView name;

        bool is_default_arg;
        CGS_StrView rhs;

        Arg *next;
    } *arg;

    struct Overload *next;
} Overload;

typedef struct API
{
    CGS_StrView name;
    Overload *overloads;
    CGS_StrView desc;
    CGS_StrView ret;
    struct API *next;
} API;

typedef struct ToParse
{
    CGS_DStr api_block;
    struct ToParse *next;
} ToParse;

#define expect_next(base, expect) expect_next_(base, cgs_strv(expect))

static bool expect_next_(CGS_StrView *base, CGS_StrView expect);
static API *parse_api(CGS_StrView src, bool *err);
static void free_api(API *api);

static CGS_Error stringify_function(CGS_Writer *dst, Overload func, CGS_StrView fmt_arg);
static CGS_Error stringify_api(CGS_Writer *dst, API api, CGS_StrView fmt_arg);

#define ADD_TOSTR (Overload, stringify_function)
#include "cgs.h"

#define ADD_TOSTR (API, stringify_api)
#include "cgs.h"

int main()
{
    setvbuf(stdout, NULL, _IONBF, 0);

    FILE *f        = fopen("../cgs.h", "r");
    CGS_DStr cgs_h = cgs_dstr_init();
    _Defer cgs_dstr_deinit(&cgs_h);

    cgs_fread_until(&cgs_h, f, EOF);

    ToParse *to_parse_head = NULL;
    _Defer free_list(to_parse_head, cgs_dstr_deinit(&_n->api_block););

    ToParse **to_parse_next = &to_parse_head;

    CGS_StrView walk = cgs_strv(cgs_h);
    CGS_Result(CGS_StrView) found_api;
    while ((found_api = cgs_find_tokens(walk, non_newline_whitespace, "//", "@", "API", ":")), found_api.err.ec == CGS_OK)
    {
        walk = cgs_strv(walk, found_api.val.chars - walk.chars);

        CGS_DStr api_comment_block = cgs_dstr_init();

        while (cgs_starts_with(walk, "//"))
        {
            CGS_StrView line = cgs_strv(walk, 2, cgs_find(walk, '\n').val + 1);
            cgs_append(&api_comment_block, cgs_skip_any(line, non_newline_whitespace));

            cgs_advance(&walk, 2 + line.len); // skip the `//` the line content, and the `\n`
        }

        (*to_parse_next)            = calloc(1, sizeof(ToParse));
        (*to_parse_next)->api_block = api_comment_block;
        to_parse_next               = &(*to_parse_next)->next;
    }

    CGS_DStr doc = cgs_dstr_init();
    _Defer cgs_dstr_deinit(&doc);

    FILE *doc_base_file = fopen("base.md", "r");
    cgs_fread_until(&doc, doc_base_file, EOF);
    fclose(doc_base_file);

    ToParse *it = to_parse_head;
    bool err    = false;

    API *api_head = NULL;
    _Defer free_api(api_head);
    API **next_api = &api_head;

    while (it->next)
    {
        bool parse_err = false;
        *next_api      = parse_api(cgs_strv(it->api_block), &parse_err);
        next_api       = &(*next_api)->next;

        err |= parse_err;
        it = it->next;
    }

    API *api = api_head;
    while (api)
    {
        cgs_appendf(&doc, "- <a href=\"#%[0]\">`%[0]`</a>\n", api->name);
        api = api->next;
    }

    cgs_putc(&doc, '\n');

    api = api_head;
    while (api)
    {
        cgs_appendf(&doc, "\n%?\n", *api);
        api = api->next;
    }

    cgs_writeln(doc);

    return err;
}

static TypeKind parse_type_kind(CGS_StrView *walk)
{
    TypeKind ret = -1;

#define assign_type_kind(T, arg)         \
    else if (cgs_starts_with(*walk, #T)) \
    {                                    \
        ret = TYPE_KIND_##T;             \
        cgs_advance(walk, strlen(#T));   \
    }

    if (0)
        ;
    TYPE_KIND_LIST(assign_type_kind, ignore)
    else
    {
        ret                   = TYPE_KIND_OTHER;
        CGS_StrView type_kind = cgs_spn(*walk, ident_charset);
        cgs_advance(walk, type_kind.len);
    }

    return ret;
}

static Type parse_type(CGS_StrView *walk)
{
    if (!isalpha(walk->chars[0]))
    {
        cgs_fprintfln(stderr, "expected identifier, got '%?'", walk->chars[0]);
        return (Type) {.kind = -1};
    }

    cgs_skip_any(walk, whitespace);

    const char *type_begin = walk->chars;
    Type type              = {.kind = TYPE_KIND_COUNT};

    type.kind = parse_type_kind(walk);

    const char *type_end = walk->chars;

    cgs_skip_any(walk, whitespace);
    if (type.kind == TYPE_KIND_CGS_Result)
    {
        expect_next(walk, "(");

        type.of = parse_type_kind(walk);

        expect_next(walk, ")");
        type_end = walk->chars;
    }
    else if (walk->chars[0] == '*')
    {
        if (type.kind != TYPE_KIND_OTHER)
            type.kind += 1; // converts it to its _Ptr variant

        cgs_advance(walk, 1);
        type_end = walk->chars;
    }

    type.view = cgs_strv(type_begin, 0, type_end - type_begin);
    return type;
}

static Arg parse_arg(CGS_StrView *walk)
{
    Arg arg = {};

    // 1. arg type
    arg.type = parse_type(walk);

    cgs_skip_any(walk, whitespace);

    // 2. arg name
    if (!isalpha(walk->chars[0]))
    {
        cgs_fprintf(stderr, "expected identifier, got '%?'", walk->chars[0]);
        return (Arg) {};
    }

    arg.name = cgs_spn(*walk, ident_charset);
    cgs_advance(walk, arg.name.len);

    // 3. default arg
    cgs_skip_any(walk, whitespace);
    if (walk->chars[0] == '=')
    {
        cgs_advance(walk, 1);

        arg.is_default_arg = true;
        cgs_skip_any(walk, whitespace);

        const char *rhs_begin = walk->chars;
        int lvl               = 0;
        while (walk->chars[0] != ',' && !(walk->chars[0] == ')' && lvl == 0))
        {
            if (walk->chars[0] == '(')
                lvl += 1;
            else if (walk->chars[0] == ')')
                lvl -= 1;

            cgs_advance(walk, 1);
        }
        const char *rhs_end = walk->chars;
        arg.rhs             = cgs_strv(rhs_begin, 0, rhs_end - rhs_begin);
    }

    return arg;
}

static Overload parse_func(CGS_StrView *walk, API *api)
{
    Overload func    = {};
    func.return_type = parse_type(walk);

    cgs_skip_any(walk, whitespace);

    func.name = cgs_spn(*walk, ident_charset);
    if (!cgs_equal(func.name, api->name))
    {
        cgs_fprintfln(stderr, "Overload name does not match API name ('%?' vs. '%?')", api->name, func.name);
        return (Overload) {};
    }

    cgs_advance(walk, func.name.len);

    expect_next(walk, "(");

    Arg **arg_node = &func.arg;

    bool first = true;
    while (walk->chars[0] != ')')
    {
        if (first)
            first = false;
        else
            expect_next(walk, ",");

        *arg_node  = calloc(1, sizeof(Arg));
        **arg_node = parse_arg(walk);
        arg_node   = &arg_node[0]->next;

        cgs_skip_any(walk, whitespace);
    }

    expect_next(walk, ")");
    expect_next(walk, ";");

    return func;
}

static void free_api(API *api)
{
    free_list(api, auto tmp_n = _n; free_list(tmp_n->overloads, auto tmp_nn = _n; free_list(tmp_nn->arg);););
}

static API *parse_api(CGS_StrView src, bool *err)
{
    *err = false;

    enum
    {
        API_STAGE,
        OVERLOADS_STAGE,
        DESCRIPTION_STAGE,
        RETURN_STAGE
    } stage = API_STAGE;

    CGS_StrView walk = src;

    API *api                 = calloc(1, sizeof(API));
    Overload **overload_node = NULL;

    while (walk.len)
    {
        cgs_skip_any(&walk, whitespace);

        switch (stage)
        {
            case API_STAGE:
            {
                auto api_found = cgs_starts_with_tokens(walk, whitespace, "@", "API", ":");
                if (api_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ API:`: %?", api_found.err);
                    *err = true;
                    return NULL;
                }
                cgs_advance(&walk, api_found.val);

                cgs_skip_any(&walk, whitespace);
                CGS_StrView api_name = cgs_spn(walk, ident_charset);

                api->name     = api_name;
                overload_node = &api->overloads;

                cgs_advance(&walk, api->name.len);

                stage = OVERLOADS_STAGE;
            }
            break;
            case OVERLOADS_STAGE:
            {
                auto overloads_found = cgs_starts_with_tokens(walk, whitespace, "@", "Overloads", ":");
                if (overloads_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Overloads:`: %?", overloads_found.err);
                    *err = true;
                    return NULL;
                }

                cgs_advance(&walk, overloads_found.val);
                cgs_skip_any(&walk, whitespace);

                // at most 9 overloads (more than needed, probably ok).
                int next_digit = '1';

                // parsing the C function declarations (kind of)
                while (next_digit <= '9' && walk.chars[0] == next_digit)
                {
                    next_digit++;
                    cgs_advance(&walk, 1);
                    expect_next(&walk, ".");
                    cgs_skip_any(&walk, whitespace);

                    *overload_node  = calloc(1, sizeof(Overload));
                    **overload_node = parse_func(&walk, api);

                    // cgs_printfln("parse func: '%?'", **overload_node);

                    overload_node = &(*overload_node)->next;

                    cgs_skip_any(&walk, whitespace);
                }
                stage = DESCRIPTION_STAGE;
            }
            break;
            case DESCRIPTION_STAGE:
            {
                auto desc_found = cgs_starts_with_tokens(walk, whitespace, "@", "Description", ":");
                if (desc_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Description:`: %?", desc_found.err);
                    *err = true;
                    return NULL;
                }
                cgs_advance(&walk, desc_found.val);

                unsigned next_section = cgs_find(walk, "@").val;

                api->desc = cgs_strv(walk, 0, next_section);
                cgs_advance(&walk, api->desc.len);

                stage = RETURN_STAGE;
            }
            break;
            case RETURN_STAGE:
            {
                auto return_found = cgs_starts_with_tokens(walk, whitespace, "@", "Return", ":");
                if (return_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Return:`: %?", return_found.err);
                    *err = true;
                    return NULL;
                }
                cgs_advance(&walk, return_found.val);

                api->ret = walk;

                // cgs_printfln("----\n%?\n----", *api);
                return api;
            }
            break;
        }
    }

    return api;
}

static bool expect_next_(CGS_StrView *base, CGS_StrView expect)
{
    cgs_skip_any(base, whitespace);
    if (!cgs_starts_with(*base, expect))
    {
        cgs_fprintfln(stderr, "expected '%?', but got '%?'", expect, base->chars[0]);
        return false;
    }
    cgs_advance(base, expect.len);
    cgs_skip_any(base, whitespace);
    return true;
}

static CGS_Error stringify_function(CGS_Writer *dst, Overload func, CGS_StrView fmt_arg)
{
    cgs_appendf(dst, "%? %?(", func.return_type.view, func.name);
    Arg *arg   = func.arg;
    bool first = true;
    while (arg)
    {
        if (first)
            first = false;
        else
            cgs_append(dst, ", ");

        cgs_appendf(dst, "%? %?", arg->type.view, arg->name);
        arg = arg->next;
    }
    cgs_append(dst, ");");

    return (CGS_Error) {CGS_OK};
}

static CGS_Error stringify_api(CGS_Writer *dst, API api, CGS_StrView fmt_arg)
{
    cgs_appendf(dst, "### `%[0]`\n", api.name);
    cgs_appendf(dst, "#### Description\n%?\n", cgs_trim_view(api.desc));
    cgs_appendf(dst, "\n#### Synopsis\n");

    bool multi = api.overloads->next;
    int i       = 1;
    Overload *o = api.overloads;
    while (o)
    {
        if (multi)
            cgs_appendf(dst, "**(%?)**\n\n", i);
        cgs_appendf(dst, "```c\n%?\n```\n\n", *o);

        i++;
        o = o->next;
    }

    if (api.ret.chars)
    {
        cgs_appendf(dst, "\n#### Return\n");
        cgs_appendf(dst, "%?\n", api.ret);
    }

    return (CGS_Error) {CGS_OK};
}