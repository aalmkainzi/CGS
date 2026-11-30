#include "cgs.h"
#include <assert.h>
#include <ctype.h>

#define non_newline_whitespace " \f\r\t\v"
#define whitespace non_newline_whitespace "\n"
#define ident_charset "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"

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
    struct API *next;
} API;

typedef struct ToParse
{
    CGS_DStr api_block;
    struct ToParse *next;
} ToParse;

#define expect_next(base, expect) expect_next_(base, cgs_strv(expect))

static bool expect_next_(CGS_StrView *base, CGS_StrView expect);
static int parse(CGS_StrView src);

int main()
{
    FILE *f        = fopen("../cgs.h", "r");
    CGS_DStr cgs_h = cgs_dstr_init();
    _Defer cgs_dstr_deinit(&cgs_h);

    cgs_fread_until(&cgs_h, f, EOF);

    ToParse *head = calloc(1, sizeof(ToParse));
    ToParse *list = head;

    CGS_StrView walk = cgs_strv(cgs_h);
    CGS_Result(CGS_StrView) found_api;
    while ((found_api = cgs_find_tokens(walk, non_newline_whitespace, "//", "@", "API", ":")), found_api.err.ec == CGS_OK)
    {
        walk = cgs_strv(walk, found_api.val.chars - walk.chars);

        CGS_DStr api_comment_block = cgs_dstr_init();

        while (cgs_starts_with(walk, "//"))
        {
            CGS_StrView line = cgs_strv(walk, 2, cgs_find(walk, '\n').val);
            cgs_append(&api_comment_block, line);

            cgs_advance(&walk, 2 + line.len + 1); // skip the `//` the line content, and the `\n`
        }

        list->api_block = api_comment_block;
        list->next      = calloc(1, sizeof(ToParse));
        list            = list->next;
    }

    int exit_code = 0;

    ToParse *it = head;
    while (it->next)
    {
        assert(cgs_find(it->api_block, '\n').err.ec == CGS_NOT_FOUND);

        exit_code |= parse(cgs_strv(it->api_block));

        cgs_dstr_deinit(&it->api_block);
        ToParse *tmp = it;
        it           = it->next;
        free(tmp);
    }

    return exit_code;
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
        ret = TYPE_KIND_OTHER;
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

    cgs_skip_any(walk, whitespace);
    if (type.kind == TYPE_KIND_CGS_Result)
    {
        expect_next(walk, "(");
        cgs_skip_any(walk, whitespace);

        type.of = parse_type_kind(walk);

        expect_next(walk, ")");
    }
    else if (walk->chars[0] == '*')
    {
        if (type.kind != TYPE_KIND_OTHER)
            type.kind += 1; // converts it to its _Ptr variant

        cgs_advance(walk, 1);
    }
    const char *type_end = walk->chars;
    type.view            = cgs_strv(type_begin, 0, type_end - type_begin);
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
        arg.is_default_arg = true;
        cgs_skip_any(walk, whitespace);

        const char *rhs_begin = walk->chars;
        int lvl               = 0;
        while (walk->chars[0] != ',' && (walk->chars[0] != ')' && lvl == 0))
        {
            if (walk->chars[0] == '(')
                lvl += 1;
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

    CGS_StrView func_name = cgs_spn(*walk, ident_charset);
    if (!cgs_equal(func_name, api->name))
    {
        cgs_fprintfln(stderr, "Overload name does not match API name ('%?' vs. '%?')", api->name, func_name);
        return (Overload) {};
    }

    expect_next(walk, "(");
    cgs_skip_any(walk, whitespace);

    Arg **arg_node = &func.arg;

    bool first = false;
    while (walk->chars[0] != ')')
    {
        if (first)
        {
            first = false;
        }
        else
        {
            expect_next(walk, ",");
            cgs_skip_any(walk, whitespace);
        }

        *arg_node  = calloc(1, sizeof(Arg));
        **arg_node = parse_arg(walk);
        arg_node   = &arg_node[0]->next;

        cgs_skip_any(walk, whitespace);
    }

    expect_next(walk, ")");
    expect_next(walk, ";");

    return func;
}

static int parse(CGS_StrView src)
{
    enum
    {
        API_STAGE,
        OVERLOADS_STAGE,
        DESCRIPTION_STAGE,
        RETURN_STAGE
    } stage = API_STAGE;

    CGS_StrView walk = cgs_strv(src);

    API head = {};
    _Defer
    {
        API *n = head.next;
        while (n)
        {
            API *tmp = n;
            n        = n->next;
            free(tmp);
        }
    }

    API **api = &head.next;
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
                    return 1;
                }
                cgs_advance(&walk, api_found.val);

                cgs_skip_any(&walk, whitespace);
                CGS_StrView api_name = cgs_spn(walk, ident_charset);

                *api         = calloc(1, sizeof(API));
                (*api)->name = api_name;
                overload_node = &(*api)->overloads;

                stage        = OVERLOADS_STAGE;
            }
            break;
            case OVERLOADS_STAGE:
            {
                auto overloads_found = cgs_starts_with_tokens(walk, whitespace, "@", "Overloads", ":");
                if (overloads_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Overloads:`: %?", overloads_found.err);
                    return 1;
                }
                cgs_skip_any(&walk, whitespace);

                // at most 9 overloads currently (more than needed, probably ok).
                int next_digit = '1';

                // parsing the C function declarations (kind of)
                while (walk.chars[0] == next_digit++)
                {
                    cgs_advance(&walk, 1);
                    expect_next(&walk, ".");
                    cgs_skip_any(&walk, whitespace);

                    *overload_node = calloc(1, sizeof(Overload));
                    **overload_node = parse_func(&walk, *api);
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
                    return 1;
                }
                // TODO continue this
            }
            break;
        }
    }
}

static bool expect_next_(CGS_StrView *base, CGS_StrView expect)
{
    if (!cgs_starts_with(*base, expect))
    {
        cgs_fprintfln(stderr, "expected '%?', but got '%?'", expect, base->chars[0]);
        return false;
    }
    cgs_advance(base, expect.len);
    return true;
}