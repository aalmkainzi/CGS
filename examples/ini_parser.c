#include "cgs.h"
#include <errno.h>

#define error_message(fmt, ...) \
cgs_fprintfln(stderr, "error: " fmt, __VA_ARGS__)

int get_lineno(CGS_StrView base, CGS_StrView at);
CGS_StrView parse_section(CGS_StrView *walk);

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
        return 1;
    }

    CGS_Error err;
    CGS_DStr line = cgs_dstr_init();
    while (!feof(file))
    {
        err = cgs_fread_line(&line, file);
        if (err.ec != CGS_OK)
        {
            error_message("could not read line : %[]", strerror(errno));
            cgs_dstr_deinit(&line);
            return 1;
        }

        CGS_StrView walk = cgs_strv(line);

        while (walk.len)
        {
            auto tok = cgs_next_token(&walk, " \t");
            if (tok.err.ec == CGS_NOT_FOUND)
                continue;

            if (tok.val.chars[0] == '[')
            {
                CGS_StrView section = parse_section(&walk);
            }
        }
    }
}

int get_lineno(CGS_StrView base, CGS_StrView at)
{
    ptrdiff_t loc = at.chars - base.chars;
    CGS_StrView until_error_loc = cgs_strv(base.chars, 0, loc);
    return cgs_count(until_error_loc, '\n') + 1;
}

CGS_StrView parse_section(CGS_StrView *walk)
{
    // skip the [
    cgs_advance(walk, 1);

    const char *begin = walk->chars;

    auto close = cgs_find(*walk, ']');
    if (close.err.ec == CGS_NOT_FOUND)
    {
        return (CGS_StrView){};
    }

    cgs_advance(walk, close.val);
    const char *end = walk->chars;
    cgs_advance(walk, 1);

    return cgs_strv(begin, 0, end - begin);
}
