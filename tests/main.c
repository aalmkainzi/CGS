
void test_advance();
void test_alignfmt();
void test_allocator();
void test_append();
void test_appender();
void test_arrfmt();
void test_asprintf();
void test_cap();
void test_chain_writer();
void test_chars();
void test_clear();
void test_copy();
void test_count();
void test_custom_writer();
void test_del();
void test_dstr();
void test_dup();
void test_equal();
void test_find();
void test_find_tokens();
void test_fmt();
void test_fmt_spec();
void test_has_tostr();
void test_insert();
void test_io();
void test_join();
void test_len();
void test_map_chars();
void test_mutstr_ref();
void test_next_token();
void test_nfmt();
void test_prepend();
void test_putc();
void test_repeatfmt();
void test_replace();
void test_replace_first();
void test_replace_range();
void test_skip();
void test_skip_any();
void test_split();
void test_split_foreach();
void test_spn();
void test_starts_with_ends_with();
void test_starts_with_tokens();
void test_strbuf();
void test_stress();
void test_strv();
void test_strv_arr();
void test_tostr();
void test_tostr_io();
void test_tostr_len();
void test_tostr_many();
void test_trim();
void test_upper_lower_case();
void test_write();
void test_writer();
void test_writer_counter();
void test_zstrv();
void test_read_stdin();

#include <stdio.h>
#include <string.h>

int         test_number         = 0;
int         test_counter        = 0;
int         passed_count        = 0;
bool        test_print_all      = false;
bool        test_exit_early     = false;
const char *test_current_name   = "";
bool        test_header_printed = false;

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "-all") == 0)
            test_print_all = true;
        else if (strcmp(argv[i], "-e") == 0 || strcmp(argv[i], "-early") == 0)
            test_exit_early = true;
        else
        {
            fprintf(stderr, "usage: %s [-a|-all] [-e|-early]\n", argv[0]);
            return 2;
        }
    }

    test_advance();
    test_alignfmt();
    test_allocator();
    test_append();
    test_appender();
    test_arrfmt();
    test_asprintf();
    test_cap();
    test_chain_writer();
    test_chars();
    test_clear();
    test_copy();
    test_count();
    test_custom_writer();
    test_del();
    test_dstr();
    test_dup();
    test_equal();
    test_find();
    test_find_tokens();
    test_fmt();
    test_fmt_spec();
    test_has_tostr();
    test_insert();
    test_io();
    test_join();
    test_len();
    test_map_chars();
    test_mutstr_ref();
    test_next_token();
    test_nfmt();
    test_prepend();
    test_putc();
    test_repeatfmt();
    test_replace();
    test_replace_first();
    test_replace_range();
    test_skip();
    test_skip_any();
    test_split();
    test_split_foreach();
    test_spn();
    test_starts_with_ends_with();
    test_starts_with_tokens();
    test_strbuf();
    test_stress();
    test_strv();
    test_strv_arr();
    test_tostr();
    test_tostr_io();
    test_tostr_len();
    test_tostr_many();
    test_trim();
    test_upper_lower_case();
    test_write();
    test_writer();
    test_writer_counter();
    test_zstrv();
    test_read_stdin();

    return passed_count == test_counter ? 0 : 1;
}
