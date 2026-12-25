#include "cgs.h"
#include <assert.h>
#include <errno.h>
#include <string.h>

#define error_message(fmt, ...)                            \
    do                                                     \
    {                                                      \
        cgs_fprintfln(stderr, "error: " fmt, __VA_ARGS__); \
        exit_code = 1;                                     \
    } while (0)

#define non_newline_whitespace " \f\r\t\v"
#define whitespace non_newline_whitespace "\n"

typedef struct Section
{
    struct Section *next;
    CGS_StrView name;

    // "key=val" entries prepended by ascii code \x1e
    CGS_DStr entries;
} Section;

CGS_StrView ini   = {};
Section *sections = NULL;
int exit_code     = 0;

int get_lineno(const char *at);
int parse();
Section *parse_section(CGS_StrView *walk);
int parse_assignments(CGS_StrView *walk, Section *section);

CGS_Error write_section(CGS_Writer *dst, Section *section, CGS_StrView spec);

#define CGS_ADD_TOSTR Section*, write_section
#include "cgs.h"

int main(int argc, char **argv)
{
    if (argc > 2)
    {
        cgs_fprintfln(stderr, "Usage: %[] [FILE]", argv[0]);
        return 1;
    }

    const char *file_name = "example.ini";
    if (argc == 2)
    {
        file_name = argv[1];
    }

    FILE *file = fopen(file_name, "r");
    if (file == NULL)
    {
        error_message("could not open file '%[]' : %[]", file_name, strerror(errno));
        return exit_code;
    }

    CGS_DStr read_file = cgs_dstr_init();
    CGS_Error read_err = cgs_fread_until(&read_file, file, EOF);
    fclose(file);

    if (read_err.ec != CGS_OK)
    {
        error_message("could not read file '%[]' : %[]", file_name, strerror(errno));
        goto done;
    }

    ini       = cgs_strv(read_file);

    auto nul = cgs_find(ini, '\0');
    if (nul.err.ec == CGS_OK)
    {
        error_message("NUL byte at line %[]", get_lineno(ini.chars + nul.val));
        goto done;
    }

    exit_code = parse();

    if (exit_code)
        goto done;

    for (Section *section = sections; section; section = section->next)
        cgs_printf("%[]\n", section);

done:
    cgs_dstr_deinit(&read_file);

    Section *section = sections;
    while (section)
    {
        Section *tmp = section->next;
        cgs_dstr_deinit(&section->entries);
        free(section);
        section = tmp;
    }

    return exit_code;
}

CGS_Error write_section(CGS_Writer *dst, Section *section, CGS_StrView spec)
{
    CGS_Error err = {CGS_OK};

    cgs_appendf(dst, "section: %[]\n", section->name);

    if (section->entries.len == 0)
        return err;

    // every entry has \x1e before it, even the first entry
    // so split on entries + 1 to not get an empty entry at first iteration
    cgs_split_foreach(cgs_strv(section->entries, 1), "\x1e", entry)
    {
        CGS_StrView key = cgs_cspn(&entry, "=");
        assert(key.len);

        cgs_advance(&entry, 1);

        CGS_StrView val = entry;

        cgs_appendf(dst, "  '%[]' = '%[]'\n", key, val);
    }

    return err;
}

int parse()
{
    // the first section is the empty section (assignments without a header before them are added there)
    sections          = calloc(1, sizeof(Section));
    sections->name    = cgs_strv("");
    sections->entries = cgs_dstr_init();

    Section *current_section = sections;

    CGS_StrView walk = ini;
    while (walk.len)
    {
        int next_step = parse_assignments(&walk, current_section);

        switch (next_step)
        {
            case '[':
                Section *new_section = parse_section(&walk);
                if (new_section == NULL)
                {
                    return exit_code;
                }
                current_section = new_section;
                break;
            case EOF:
                return exit_code;
                break;
            default:
                unreachable();
        }
    }

    return exit_code;
}

int get_lineno(const char *at)
{
    ptrdiff_t loc               = at - ini.chars;
    CGS_StrView until_error_loc = cgs_strv(ini, 0, loc);
    return cgs_count(until_error_loc, '\n') + 1;
}

Section *parse_section(CGS_StrView *walk)
{
    CGS_StrView line = cgs_cspn(walk, "\n");

    // skip the [
    cgs_advance(&line, 1);

    const char *begin = line.chars;

    auto close = cgs_find(line, ']');
    if (close.err.ec == CGS_NOT_FOUND)
    {
        error_message("invalid section header at line %[]", get_lineno(begin));
        return NULL;
    }

    cgs_advance(&line, close.val);
    const char *end = line.chars;
    cgs_advance(&line, 1);

    cgs_spn(&line, non_newline_whitespace);

    if (line.len != 0)
    {
        error_message("invalid section header at line %[]", get_lineno(begin));
        return NULL;
    }

    CGS_StrView section_name = cgs_strv(begin, 0, end - begin);
    if (section_name.len == 0)
    {
        error_message("invalid section header at line %[]", get_lineno(begin));
        return NULL;
    }

    Section *section = sections;
    while (section)
    {
        if (cgs_equal(section->name, section_name))
            break;

        section = section->next;
    }

    if (section == NULL)
    {
        section          = calloc(1, sizeof(Section));
        section->name    = section_name;
        section->entries = cgs_dstr_init();
        section->next    = sections;
        sections         = section;
    }

    return section;
}

int parse_assignments(CGS_StrView *walk, Section *section)
{
    cgs_skip_any(walk, whitespace);
    while (walk->len)
    {
        if (walk->chars[0] == '[')
        {
            return '[';
        }
        else if (walk->chars[0] == ';' || walk->chars[0] == '#')
        {
            cgs_cspn(walk, "\n");
        }
        else
        {
            CGS_StrView line = cgs_cspn(walk, "\n");

            CGS_StrView tok = cgs_cspn(&line, "=");
            if (tok.len == 0)
            {
                error_message("invalid key at line %[]", get_lineno(line.chars));
                return EOF;
            }

            CGS_StrView key = cgs_trim_view(tok);
            if (cgs_find(key, "\x1e").err.ec != CGS_NOT_FOUND)
            {
                error_message("key contains invalid character 0x1e at line %[]", get_lineno(key.chars));
                return EOF;
            }

            if (key.len == 0)
            {
                error_message("empty key at line %[]", get_lineno(key.chars));
                return EOF;
            }

            if (line.len == 0)
            {
                error_message("expected '=' at line %[]", get_lineno(line.chars));
                return EOF;
            }

            cgs_advance(&line, 1);

            CGS_StrView val = cgs_trim_view(line);
            if (cgs_find(val, "\x1e").err.ec != CGS_NOT_FOUND)
            {
                error_message("val contains invalid character 0x1e at line %[]", get_lineno(key.chars));
                return EOF;
            }

            CGS_DStr tmp = cgs_asprintf("\x1e%[]=", key);
            auto exists  = cgs_find(section->entries, tmp);

            cgs_dstr_deinit(&tmp);

            // there's already an entry for this key
            if (exists.err.ec == CGS_OK)
            {
                CGS_StrView entry = cgs_strv(section->entries, exists.val + 1);
                cgs_advance(&entry, key.len);
                cgs_advance(&entry, 1); // =

                CGS_StrView old_val = cgs_cspn(&entry, "\x1e");

                ptrdiff_t at = old_val.chars - section->entries.chars;
                cgs_replace_range(&section->entries, at, at + old_val.len, val);
            }
            else
            {
                cgs_appendf(&section->entries, "\x1e%[]=%[]", key, val);
            }
        }

        cgs_skip_any(walk, whitespace);
    }

    return EOF;
}
