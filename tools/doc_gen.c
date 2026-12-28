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

#define TYPE_KIND_ENUM_VARIANT(T, arg) TYPE_KIND_##T,

#undef TYPE_KIND_ENUM_VARIANT

typedef struct Overload
{
    CGS_StrView decl;

    CGS_StrView desc;

    CGS_StrView ret;

    struct Overload *next;
} Overload;

typedef struct Example
{
    CGS_DStr code;
    struct Example *next;
} Example;

typedef struct StrViewNode
{
    CGS_StrView s;
    struct StrViewNode *next;
} StrViewNode;

typedef struct API
{
    StrViewNode *names;

    bool one_desc;
    bool one_ret;

    unsigned int desc_leading_spaces;
    unsigned int ret_leading_spaces;

    int n_overloads;
    Overload *overloads;

    Example *examples;

    struct API *next;
} API;

typedef struct Type
{
    CGS_StrView name;

    unsigned int desc_leading_spaces;
    CGS_StrView desc;
    Example *examples;
    struct Type *next;
} Type;

typedef struct ToParse
{
    CGS_DStr str;
    struct ToParse *next;
} ToParse;

typedef struct Word
{
    CGS_StrView s;
} Word;

enum ExpectNextFlags : unsigned char
{
    NO_SKIP_BEFORE          = 0b00000000,
    SKIP_BEFORE_NON_NEWLINE = 0b00000001,
    SKIP_BEFORE             = 0b00000011,

    NO_SKIP_AFTER          = 0b00000000,
    SKIP_AFTER_NON_NEWLINE = 0b00000100,
    SKIP_AFTER             = 0b00001100
};

#define expect_next(base, expect, flags) expect_next_(base, cgs_strv(expect), flags)

static bool expect_next_(CGS_StrView *base, CGS_StrView expect, enum ExpectNextFlags flags);
static API *parse_api(CGS_StrView src);
static Type *parse_type(CGS_StrView src);
void parse_examples(Example **next_example, CGS_StrView *walk);

void collect_to_parse_blocks(ToParse **next_node, CGS_StrView base, const char *identifying_word);

static void free_apis(API *api);
static void free_types(Type *t);

static CGS_Error write_function(CGS_Writer *dst, Overload func, CGS_StrView fmt_arg);
static CGS_Error write_api(CGS_Writer *dst, API api, CGS_StrView fmt_arg);
static CGS_Error write_type(CGS_Writer *dst, Type type, CGS_StrView fmt_arg);
static CGS_Error write_word(CGS_Writer *dst, Word word, CGS_StrView fmt_arg);

#define CGS_ADD_TOSTR Overload, write_function
#include "cgs.h"

#define CGS_ADD_TOSTR API, write_api
#include "cgs.h"

#define CGS_ADD_TOSTR Word, write_word
#include "cgs.h"

#define CGS_ADD_TOSTR Type, write_type
#include "cgs.h"

static API *apis   = NULL;
static Type *types = NULL;

int main()
{
    _Defer free_apis(apis);
    _Defer free_types(types);

    FILE *f        = fopen("../cgs.h", "r");
    CGS_DStr cgs_h = cgs_dstr_init();
    _Defer cgs_dstr_deinit(&cgs_h);

    cgs_fread_until(&cgs_h, f, EOF);
    fclose(f);

    ToParse *api_to_parse_head  = NULL;
    ToParse *type_to_parse_head = NULL;

    _Defer free_list(api_to_parse_head, cgs_dstr_deinit(&_n->str););
    _Defer free_list(type_to_parse_head, cgs_dstr_deinit(&_n->str););

    collect_to_parse_blocks(&api_to_parse_head, cgs_strv(cgs_h), "API");
    collect_to_parse_blocks(&type_to_parse_head, cgs_strv(cgs_h), "Type");

    CGS_DStr doc = cgs_dstr_init();
    _Defer cgs_dstr_deinit(&doc);

    cgs_appendf(&doc, "# Types\n\n");

    ToParse *it = api_to_parse_head;
    bool err    = false;

    API **next_api = &apis;

    while (it)
    {
        *next_api = parse_api(cgs_strv(it->str));
        err |= (*next_api == NULL);

        if (!err)
            next_api = &(*next_api)->next;

        it = it->next;
    }

    it               = type_to_parse_head;
    Type **next_type = &types;

    while (it)
    {
        *next_type = parse_type(cgs_strv(it->str));
        err |= (*next_type == NULL);

        if (!err)
            next_type = &(*next_type)->next;

        it = it->next;
    }

    Type *t = types;
    while (t)
    {
        cgs_appendf(&doc, "%[]", *t);
        t = t->next;
    }

    cgs_append(&doc, "\n# API Reference\n");

    API *api = apis;
    while (api)
    {
        StrViewNode *api_name = api->names;
        while (api_name)
        {
            cgs_appendf(&doc, "- <a href=\"#%[0]\">`%[0]`</a>\n", api_name->s);
            api_name = api_name->next;
        }
        api = api->next;
    }

    cgs_putc(&doc, '\n');

    api = apis;
    while (api)
    {
        cgs_appendf(&doc, "\n%[]\n", *api);
        api = api->next;
    }

    cgs_writeln(doc);

    return err;
}

static Overload parse_func(CGS_StrView *walk)
{
    Overload func = {};

    cgs_skip_any(walk, whitespace);
    const char *func_begin = walk->chars;

    auto end_found = cgs_find(*walk, ';');
    if (end_found.err.ec == CGS_NOT_FOUND)
    {
        cgs_fprintfln(stderr, "expected ';'");
        return (Overload) {};
    }

    func.decl = cgs_strv(func_begin, 0, end_found.val + 1);

    cgs_advance(walk, end_found.val + 1);

    return func;
}

static void free_apis(API *api)
{
    free_list(api, auto tmp_n = _n; free_list(tmp_n->overloads); free_list(tmp_n->names); free_list(tmp_n->examples, cgs_dstr_deinit(&_n->code);););
}

static void free_types(Type *type)
{
    free_list(type, auto tmp_n = _n; free_list(tmp_n->examples, cgs_dstr_deinit(&_n->code);););
}

static CGS_StrView trim_end(CGS_StrView s)
{
    while (s.len && isspace(s.chars[s.len - 1]))
        s.len -= 1;
    return s;
}

#define parse_text_section(memb)                                                                                           \
    do                                                                                                                     \
    {                                                                                                                      \
        if (walk.chars[0] == '\n')                                                                                         \
            cgs_advance(&walk, 1);                                                                                         \
                                                                                                                           \
        api->one_##memb = api->n_overloads <= 1 || cgs_skip_any(walk, non_newline_whitespace).chars[0] != '1';             \
                                                                                                                           \
        Overload *o = api->overloads;                                                                                      \
        int i       = 0;                                                                                                   \
                                                                                                                           \
        if (!api->one_##memb)                                                                                              \
        {                                                                                                                  \
            api->memb##_leading_spaces = cgs_spn(walk, non_newline_whitespace).len + 2;                                    \
            api->memb##_leading_spaces += cgs_spn(cgs_strv(walk, api->memb##_leading_spaces), non_newline_whitespace).len; \
            while (o)                                                                                                      \
            {                                                                                                              \
                expect_next(&walk, ((char[]) {'1' + i++, '.', 0}), SKIP_BEFORE_NON_NEWLINE | SKIP_AFTER_NON_NEWLINE);      \
                                                                                                                           \
                CGS_Result(unsigned) next_boundary;                                                                        \
                if (o->next)                                                                                               \
                    next_boundary = cgs_find(walk, ((char[]) {'1' + i, '.', 0}));                                          \
                else                                                                                                       \
                {                                                                                                          \
                    next_boundary = cgs_find(walk, '@');                                                                   \
                    if (next_boundary.err.ec == CGS_NOT_FOUND)                                                             \
                    {                                                                                                      \
                        next_boundary = (CGS_Result(unsigned)) {.val = walk.len};                                          \
                        stage         = DONE_STAGE;                                                                        \
                    }                                                                                                      \
                    else                                                                                                   \
                    {                                                                                                      \
                        stage += 1;                                                                                        \
                    }                                                                                                      \
                }                                                                                                          \
                                                                                                                           \
                if (next_boundary.err.ec != CGS_OK)                                                                        \
                {                                                                                                          \
                    cgs_printf("could not find next description");                                                         \
                    cgs_fwriteln(stderr, cgs_strv(walk, 0, cgs_find(walk, '\n').val));                                     \
                    return NULL;                                                                                           \
                }                                                                                                          \
                                                                                                                           \
                o->memb = trim_end(cgs_strv(walk, 0, next_boundary.val));                                                  \
                cgs_advance(&walk, next_boundary.val);                                                                     \
                                                                                                                           \
                o = o->next;                                                                                               \
            }                                                                                                              \
        }                                                                                                                  \
        else                                                                                                               \
        {                                                                                                                  \
            api->memb##_leading_spaces = cgs_spn(walk, non_newline_whitespace).len;                                        \
            auto next_boundary         = cgs_find(walk, "@");                                                              \
            if (next_boundary.err.ec == CGS_NOT_FOUND)                                                                     \
            {                                                                                                              \
                                                                                                                           \
                stage         = DONE_STAGE;                                                                                \
                next_boundary = (CGS_Result(unsigned)) {.val = walk.len};                                                  \
            }                                                                                                              \
            else                                                                                                           \
            {                                                                                                              \
                stage += 1;                                                                                                \
            }                                                                                                              \
            o->memb = trim_end(cgs_strv(walk, 0, next_boundary.val));                                                      \
            cgs_advance(&walk, next_boundary.val);                                                                         \
        }                                                                                                                  \
    } while (0)

static API *parse_api(CGS_StrView src)
{
    enum
    {
        API_STAGE,
        OVERLOADS_STAGE,
        DESCRIPTION_STAGE,
        RETURN_STAGE,
        EXAMPLES_STAGE,
        DONE_STAGE,
    } stage = API_STAGE;

    CGS_StrView walk = src;

    API *api = calloc(1, sizeof(API));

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
                    cgs_fprintfln(stderr, "error finding `@ API:`: %[]", api_found.err);
                    cgs_fwriteln(stderr, cgs_strv(walk, 0, cgs_find(walk, '\n').val));
                    return NULL;
                }
                cgs_advance(&walk, api_found.val);

                StrViewNode **next_name = &api->names;

                bool first = true;
                while (walk.chars[0] != '@')
                {
                    if (first)
                    {
                        first = false;
                        cgs_skip_any(&walk, whitespace);
                    }
                    else
                    {
                        expect_next(&walk, ",", SKIP_BEFORE | SKIP_AFTER);
                    }

                    *next_name      = calloc(1, sizeof(StrViewNode));
                    (*next_name)->s = cgs_spn(walk, ident_charset);

                    cgs_advance(&walk, (*next_name)->s.len);

                    next_name = &(*next_name)->next;

                    cgs_skip_any(&walk, whitespace);
                }

                stage = OVERLOADS_STAGE;
            }
            break;

            case OVERLOADS_STAGE:
            {
                auto overloads_found = cgs_starts_with_tokens(walk, whitespace, "@", "Synopsis", ":");
                if (overloads_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Synopsis:`: %[]", overloads_found.err);
                    cgs_fwriteln(stderr, cgs_strv(walk, 0, cgs_find(walk, '\n').val));
                    return NULL;
                }

                cgs_advance(&walk, overloads_found.val);
                cgs_skip_any(&walk, whitespace);

                Overload **next_overload = &api->overloads;

                if (walk.chars[0] != '1')
                {
                    api->n_overloads = 1;
                    *next_overload   = calloc(1, sizeof(Overload));
                    **next_overload  = parse_func(&walk);
                }
                else
                {
                    // at most 9 overloads (more than needed, probably ok).
                    int next_digit = '1';

                    // parsing the C function declarations (kind of)
                    while (next_digit <= '9' && walk.chars[0] == next_digit)
                    {
                        next_digit++;
                        api->n_overloads++;

                        cgs_advance(&walk, 1);
                        expect_next(&walk, ".", NO_SKIP_BEFORE | SKIP_AFTER);
                        cgs_skip_any(&walk, whitespace);

                        *next_overload  = calloc(1, sizeof(Overload));
                        **next_overload = parse_func(&walk);

                        next_overload = &(*next_overload)->next;

                        cgs_skip_any(&walk, whitespace);
                    }
                }
                stage = DESCRIPTION_STAGE;
            }
            break;

            case DESCRIPTION_STAGE:
            {
                auto desc_found = cgs_starts_with_tokens(walk, whitespace, "@", "Description", ":");
                if (desc_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Description:`: %[]", desc_found.err);
                    cgs_fwriteln(stderr, cgs_strv(walk, 0, cgs_find(walk, '\n').val));
                    return NULL;
                }
                cgs_advance(&walk, desc_found.val);
                cgs_skip_any(&walk, non_newline_whitespace);

                parse_text_section(desc);
            }
            break;

            case RETURN_STAGE:
            {
                auto return_found = cgs_starts_with_tokens(walk, whitespace, "@", "Return", ":");
                if (return_found.err.ec != CGS_OK)
                {
                    cgs_fprintfln(stderr, "error finding `@ Return:`: %[]", return_found.err);
                    cgs_fwriteln(stderr, cgs_strv(walk, 0, cgs_find(walk, '\n').val));
                    return NULL;
                }
                cgs_advance(&walk, return_found.val);
                cgs_skip_any(&walk, non_newline_whitespace);

                parse_text_section(ret);
            }
            break;

            case EXAMPLES_STAGE:
            {
                parse_examples(&api->examples, &walk);

                assert(walk.len == 0);
                stage = DONE_STAGE;
            }
            break;

            case DONE_STAGE:
                return api;
        }
    }

    return api;
}

static Type *parse_type(CGS_StrView src)
{
    Type *type = calloc(1, sizeof(Type));

    CGS_StrView walk = src;
    CGS_Result(unsigned) type_found;
    if ((type_found = cgs_starts_with_tokens(walk, whitespace, "@", "Type", ":")).err.ec != CGS_OK)
    {
        cgs_fprintfln(stderr, "expected '@ Type:'");
        return NULL;
    }
    cgs_advance(&walk, type_found.val);
    cgs_skip_any(&walk, non_newline_whitespace);

    type->name = cgs_spn(walk, ident_charset);
    cgs_advance(&walk, type->name.len);
    cgs_skip_any(&walk, whitespace);

    CGS_Result(unsigned) desc_found;
    if ((desc_found = cgs_starts_with_tokens(walk, whitespace, "@", "Description", ":")).err.ec != CGS_OK)
    {
        cgs_fprintfln(stderr, "expected '@ Description:'");
        cgs_fwriteln(stderr, cgs_strv(walk, 0, cgs_find(walk, '\n').val));
        return NULL;
    }
    cgs_advance(&walk, desc_found.val);
    cgs_skip_any(&walk, non_newline_whitespace);

    if (walk.chars[0] == '\n')
        cgs_advance(&walk, 1);

    type->desc_leading_spaces = cgs_spn(walk, non_newline_whitespace).len;

    bool has_examples = true;

    auto next_boundary = cgs_find(walk, '@');
    if (next_boundary.err.ec == CGS_NOT_FOUND)
    {
        next_boundary = (CGS_Result(unsigned)) {.val = walk.len};
        has_examples  = false;
    }

    type->desc = cgs_strv(walk, 0, next_boundary.val);
    cgs_advance(&walk, next_boundary.val);

    if (has_examples)
    {
        parse_examples(&type->examples, &walk);
    }

    assert(walk.len == 0);

    return type;
}

void parse_examples(Example **next_example, CGS_StrView *walk)
{
    CGS_Result(unsigned) eg_found;
    if ((eg_found = cgs_starts_with_tokens(*walk, whitespace, "@", "Examples", ":")).err.ec != CGS_OK)
    {
        cgs_fprintfln(stderr, "expected '@ Examples:'");
        return;
    }
    cgs_advance(walk, eg_found.val);
    cgs_skip_any(walk, whitespace);

    int i = '1';
    while (walk->chars[0] == i)
    {
        cgs_advance(walk, 1);
        if (!cgs_starts_with(*walk, ".\n"))
        {
            cgs_fprintf(stderr, "Example not starting with %[].", i);
            return;
        }
        cgs_advance(walk, 2);
        i++;

        auto next_boundary                   = cgs_find(*walk, ((char[]) {i, '.', '\n', 0}));
        unsigned int last_newline_of_example = next_boundary.val;
        if (next_boundary.err.ec == CGS_NOT_FOUND)
        {
            last_newline_of_example = walk->len - 1;
            next_boundary           = (CGS_Result(unsigned)) {.val = walk->len};
        }
        else
        {
            while (walk->chars[last_newline_of_example] != '\n')
            {
                last_newline_of_example--;
            }
        }

        bool first                    = true;
        unsigned int leading_spaces   = 0;
        CGS_StrView example_code      = cgs_strv(*walk, 0, last_newline_of_example);
        CGS_DStr trimmed_example_code = cgs_dstr_init();
        cgs_split_foreach(example_code, "\n", line)
        {
            if (line.len == 0)
                continue;

            CGS_StrView leading_spaces_view = cgs_spn(line, " ");
            if (first)
            {
                leading_spaces = leading_spaces_view.len;
                first          = false;
            }
            if (leading_spaces_view.len < leading_spaces)
            {
                __builtin_debugtrap();
                cgs_fprintfln(stderr, "non space character appears in leading spaces section of example");
                return;
            }
            cgs_advance(&line, leading_spaces);
            cgs_appendln(&trimmed_example_code, line);
        }

        *next_example         = calloc(1, sizeof(Example));
        (*next_example)->code = trimmed_example_code;
        next_example          = &(*next_example)->next;

        cgs_advance(walk, next_boundary.val);
    }
}

static bool expect_next_(CGS_StrView *base, CGS_StrView expect, enum ExpectNextFlags flags)
{
    unsigned char l = flags & 0b00000011;
    char *skip      = "";
    switch (l)
    {
        case SKIP_BEFORE:
            skip = whitespace;
            break;
        case SKIP_BEFORE_NON_NEWLINE:
            skip = non_newline_whitespace;
    }
    cgs_skip_any(base, skip);

    if (!cgs_starts_with(*base, expect))
    {
        cgs_fprintfln(stderr, "expected '%[]', but got '%[]'", expect, base->chars[0]);
        __builtin_debugtrap();
        return false;
    }
    cgs_advance(base, expect.len);

    unsigned char t = flags & 0b00001100;
    switch (t)
    {
        case SKIP_AFTER:
            skip = whitespace;
            break;
        case SKIP_AFTER_NON_NEWLINE:
            skip = non_newline_whitespace;
    }
    cgs_skip_any(base, skip);

    return true;
}

static CGS_Error write_function(CGS_Writer *dst, Overload func, CGS_StrView)
{
    return cgs_append(dst, cgs_trim_view(func.decl));
}

static void write_words(CGS_Writer *dst, CGS_StrView s, int line_leading_spaces)
{
    bool in_tick = false;

    int i = 0;
    while (s.chars[0] == ' ' && i < line_leading_spaces)
    {
        cgs_advance(&s, 1);
        i++;
    }

    while (s.len)
    {
        if (isalpha(s.chars[0]) && !in_tick)
        {
            Word word = {cgs_spn(s, ident_charset)};
            if (cgs_equal(word.s, "CGS_Result") && s.chars[word.s.len] == '(')
            {
                auto close_found = cgs_find(&s.chars[word.s.len], ')');
                if (close_found.err.ec == CGS_NOT_FOUND)
                {
                    cgs_fprintfln(stderr, "expected ')'");
                    return;
                }
                word.s = cgs_strv(s, 0, word.s.len + close_found.val + 1);
            }

            if (cgs_equal(word.s, "const"))
            {
                CGS_StrView walk = s;
                cgs_advance(&walk, word.s.len);
                cgs_skip_any(&walk, non_newline_whitespace);
                CGS_StrView next_word = cgs_spn(walk, ident_charset);
                word.s                = cgs_strv(s, 0, (next_word.chars + next_word.len) - s.chars);
            }

            if (cgs_ends_with(word.s, "unsigned"))
            {
                CGS_StrView walk = s;
                cgs_advance(&walk, word.s.len);
                cgs_skip_any(&walk, non_newline_whitespace);
                CGS_StrView next_word = cgs_spn(walk, ident_charset);
                word.s                = cgs_strv(s, 0, (next_word.chars + next_word.len) - s.chars);
            }

            if (word.s.chars[word.s.len] == '*')
            {
                word.s.len += 1; // include the * in the word (its probably a pointer type)
            }
            if (word.s.chars[word.s.len] == '[' && word.s.chars[word.s.len + 1] == ']')
            {
                word.s.len += 2; // include []
            }

            if (word.s.chars[word.s.len] == '(')
            {
                auto close_found = cgs_find(word.s.chars + word.s.len, ')');
                if (close_found.err.ec == CGS_OK)
                    word.s.len += close_found.val + 1;
            }

            cgs_append_tostr(dst, word);
            cgs_advance(&s, word.s.len);
            continue;
        }
        if ((s.chars[0] == '\'' || s.chars[0] == '\"') && !in_tick)
        {
            char quote_char = s.chars[0];
            CGS_StrView next_word = cgs_cspn(cgs_strv(s, 1), whitespace "\'\"");
            
            // we dont want to tick things like: can't
            // so it must be either "", or be a single continuous word between ''
            if (quote_char == '\"' || (next_word.len && next_word.chars[next_word.len] == '\''))
            {
                cgs_putc(dst, '`');
                cgs_putc(dst, quote_char);
                cgs_advance(&s, 1);
                
                while (s.len && s.chars[0] != quote_char)
                {
                    cgs_putc(dst, s.chars[0]);
                    cgs_advance(&s, 1);
                }
                cgs_putc(dst, quote_char);
                cgs_putc(dst, '`');
                cgs_advance(&s, 1);
                continue;
            }
        }

        if (s.chars[0] == '\n')
        {
            while (s.chars[0] == '\n')
            {
                cgs_putc(dst, '\n');
                cgs_advance(&s, 1);
            }

            int i = 0;
            while (s.chars[0] == ' ' && i < line_leading_spaces)
            {
                cgs_advance(&s, 1);
                i++;
            }

            continue;
        }

        if (s.chars[0] == '`')
            in_tick = !in_tick;

        cgs_putc(dst, s.chars[0]);
        cgs_advance(&s, 1);
    }
}

static CGS_Error write_api(CGS_Writer *dst, API api, CGS_StrView)
{
    StrViewNode *name = api.names;
    while (name)
    {
        cgs_appendf(dst, "<a id=\"%[0]\"></a>\n", name->s);
        name = name->next;
    }

    cgs_appendf(dst, "## ");

    name = api.names;
    while (name)
    {
        cgs_appendf(dst, "%[]`%[]`", name == api.names ? "" : ", ", name->s);
        name = name->next;
    }

    cgs_appendf(dst, "\n\n### Synopsis\n");

    bool multi  = api.n_overloads > 1;
    Overload *o = api.overloads;
    int i       = 1;
    while (o)
    {
        if (multi)
        {
            cgs_appendf(dst, "%[].\n\n", i);
        }
        cgs_appendf(dst, "```c++\n%[]\n```\n", *o);
        o = o->next;
        i++;
    }

    cgs_appendf(dst, "\n### Description\n\n");

    o = api.overloads;
    if (api.one_desc)
    {
        write_words(dst, o->desc, api.desc_leading_spaces);
    }
    else
    {
        i = 1;
        while (o)
        {
            cgs_appendf(dst, "%[]. ", i);
            write_words(dst, o->desc, api.desc_leading_spaces);
            cgs_putc(dst, '\n');
            o = o->next;
            i++;
        }
    }

    cgs_appendf(dst, "\n\n### Return\n\n");
    o = api.overloads;

    if (api.one_ret)
    {
        write_words(dst, o->ret, api.ret_leading_spaces);
    }
    else
    {
        i = 1;
        while (o)
        {
            cgs_appendf(dst, "%[]. ", i);
            write_words(dst, o->ret, api.ret_leading_spaces);
            cgs_putc(dst, '\n');
            o = o->next;
            i++;
        }
    }

    if (api.examples)
    {
        cgs_appendf(dst, "\n\n### Examples\n\n");
        Example *e = api.examples;
        while (e)
        {
            cgs_appendf(dst, "```c\n%[]%[]```\n\n", e->code, cgs_ends_with(e->code, '\n') ? "" : "\n");
            e = e->next;
        }
    }

    return (CGS_Error) {CGS_OK};
}

static CGS_Error write_type(CGS_Writer *dst, Type type, CGS_StrView)
{
    cgs_appendf(dst, "<a id=\"%[0]\"></a>\n\n## `%[0]`\n", type.name);
    cgs_appendf(dst, "\n### Description\n\n");
    write_words(dst, type.desc, type.desc_leading_spaces);
    cgs_putc(dst, '\n');
    if (type.examples)
    {
        cgs_appendf(dst, "\n### Examples\n");
        Example *e = type.examples;
        while (e)
        {
            cgs_appendf(dst, "```c\n%[]%[]```\n\n", e->code, cgs_ends_with(e->code, '\n') ? "" : "\n");
            e = e->next;
        }
    }

    return (CGS_Error) {CGS_OK};
}

#define STRLIT_(s) #s
#define STRLIT(s) STRLIT_(s)

static bool api_exists(CGS_StrView name)
{
    API *a = apis;
    while (a)
    {
        StrViewNode *api_name = a->names;
        while (api_name)
        {
            if (cgs_equal(api_name->s, name))
                return true;

            api_name = api_name->next;
        }
        a = a->next;
    }
    return false;
}

static bool type_exists(CGS_StrView name)
{
    Type *t = types;
    while (t)
    {
        if (cgs_equal(name, t->name))
            return true;
        t = t->next;
    }
    return false;
}

static CGS_Error write_word(CGS_Writer *dst, Word word, CGS_StrView)
{
    CGS_StrView ref_id = cgs_trim_view(word.s);
    if (cgs_starts_with(ref_id, "const "))
        cgs_advance(&ref_id, strlen("const "));
    if (cgs_ends_with(ref_id, '*'))
        ref_id.len -= 1;
    if (cgs_ends_with(ref_id, "[]"))
        ref_id.len -= 2;

    CGS_StrView ref_id_word = cgs_spn(ref_id, ident_charset);
    if (ref_id_word.chars[ref_id_word.len] == '(')
        ref_id = ref_id_word;

    if (cgs_starts_with(word.s, "CGS_Result"))
        ref_id = cgs_strv("CGS_Result");

    if (type_exists(ref_id) || api_exists(ref_id))
        return cgs_appendf(dst, "<a href=\"#%[]\">`%[]`</a>", ref_id, word.s);
    if ((cgs_starts_with_tokens(ref_id, non_newline_whitespace, "char ").err.ec == CGS_OK) ||
        (cgs_starts_with_tokens(ref_id, non_newline_whitespace, "unsigned ").err.ec == CGS_OK))
        return cgs_appendf(dst, "`%[]`", word.s); // here

#define is_word_a_cgs_error(e) else if (cgs_equal(ref_id, STRLIT(CGS_##e))) to_tick = true;

    bool to_tick = false;

    if (cgs_equal(ref_id, "FILE"))
        to_tick = true;
    CGS__ERROR_NAMES(is_word_a_cgs_error)

    if (cgs_equal(ref_id, "cgs_assert"))
        to_tick = true;

    if (to_tick)
        return cgs_appendf(dst, "`%[]`", word.s);
    else
        return cgs_append(dst, word.s);
}

void collect_to_parse_blocks(ToParse **next_node, CGS_StrView base, const char *identifying_word)
{
    CGS_StrView walk = cgs_strv(base);
    CGS_Result(CGS_StrView) found;
    while ((found = cgs_find_tokens(walk, non_newline_whitespace, "//", "@", identifying_word, ":")), found.err.ec == CGS_OK)
    {
        walk = cgs_strv(walk, found.val.chars - walk.chars);

        CGS_DStr comment_block = cgs_dstr_init();

        while (cgs_starts_with(walk, "//"))
        {
            CGS_StrView line = cgs_strv(walk, 2, cgs_find(walk, '\n').val + 1);
            cgs_append(&comment_block, line);

            cgs_advance(&walk, 2 + line.len); /* skip the `//` and the line content */
        }

        (*next_node)      = calloc(1, sizeof(**next_node));
        (*next_node)->str = comment_block;
        next_node         = &(*next_node)->next;
    }
}
