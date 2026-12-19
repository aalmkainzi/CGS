#include "test_common.h"

// ============================================================================
// cgs_chars
// ============================================================================

void test_chars() {
    TEST("cgs_chars: char array returns the array itself");
    {
        char arr[16] = "array";
        char *p = cgs_chars(arr);
        ASSERT_TRUE(p == arr);
        ASSERT_TRUE(strcmp(p, "array") == 0);
    }

    TEST("cgs_chars: unsigned char array returns the array itself");
    {
        unsigned char arr[16] = "uarr";
        char *p = cgs_chars(arr);
        ASSERT_TRUE(p == (char *)arr);
        ASSERT_TRUE(strcmp(p, "uarr") == 0);
    }

    TEST("cgs_chars: char pointer returns the same pointer");
    {
        char arr[] = "ptr";
        char *src = arr;
        ASSERT_TRUE(cgs_chars(src) == arr);
    }

    TEST("cgs_chars: const char pointer returns the same pointer");
    {
        const char *lit = "literal";
        ASSERT_TRUE(cgs_chars(lit) == lit);
    }

    TEST("cgs_chars: const unsigned char pointer returns the same pointer");
    {
        const unsigned char *lit = (const unsigned char *)"ulit";
        ASSERT_TRUE(cgs_chars(lit) == (const char *)lit);
    }

    TEST("cgs_chars: ZStrView points into the source and is null-terminated");
    {
        const char *src = "hello world";
        CGS_ZStrView z = cgs_zstrv(src, 6);
        char *p = cgs_chars(z);
        ASSERT_TRUE(p == src + 6);
        ASSERT_TRUE(strcmp(p, "world") == 0);
    }

    TEST("cgs_chars: ZStrView at the end gives an empty null-terminated string");
    {
        const char *src = "abc";
        CGS_ZStrView z = cgs_zstrv(src, 3);
        char *p = cgs_chars(z);
        ASSERT_TRUE(p == src + 3);
        ASSERT_TRUE(p[0] == '\0');
    }

    TEST("cgs_chars: StrBuf value and pointer return its buffer");
    {
        char mem[16] = "buf";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        ASSERT_TRUE(cgs_chars(sb) == mem);
        ASSERT_TRUE(cgs_chars(&sb) == mem);
    }

    TEST("cgs_chars: StrBuf chars stay null-terminated after appends");
    {
        char mem[16];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        cgs_append(&sb, "ab");
        cgs_putc(&sb, 'c');
        ASSERT_TRUE(strcmp(cgs_chars(&sb), "abc") == 0);
    }

    TEST("cgs_chars: StrBuf chars are null-terminated after a truncated write");
    {
        char mem[4];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        cgs_append(&sb, "abcdef");
        ASSERT_TRUE(strcmp(cgs_chars(&sb), "abc") == 0);
    }

    TEST("cgs_chars: DStr value and pointer return its chars");
    {
        CGS_DStr s = cgs_dstr_init_from("dstr");
        ASSERT_TRUE(cgs_chars(s) == s.chars);
        ASSERT_TRUE(cgs_chars(&s) == s.chars);
        ASSERT_TRUE(strcmp(cgs_chars(&s), "dstr") == 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_chars: DStr chars are null-terminated after edits");
    {
        CGS_DStr s = cgs_dstr_init_from("hello world");
        cgs_del(&s, 5, 11);
        ASSERT_TRUE(strcmp(cgs_chars(&s), "hello") == 0);
        cgs_insert(&s, "!", 5);
        ASSERT_TRUE(strcmp(cgs_chars(&s), "hello!") == 0);
        cgs_clear(&s);
        ASSERT_TRUE(strcmp(cgs_chars(&s), "") == 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_chars: DStr pointer follows reallocation");
    {
        CGS_DStr s = cgs_dstr_init_from("x");
        cgs_dstr_shrink_to_fit(&s);
        cgs_dstr_ensure_cap(&s, 100000);
        ASSERT_TRUE(cgs_chars(&s) == s.chars);
        ASSERT_TRUE(strcmp(cgs_chars(&s), "x") == 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_chars: CGS_MutStrRef returns the referenced buffer");
    {
        char mem[16] = "ref";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem);
        ASSERT_TRUE(cgs_chars(ref) == mem);
    }

    TEST("cgs_chars: CGS_MutStrRef to a DStr returns the DStr's chars");
    {
        CGS_DStr s = cgs_dstr_init_from("in dstr");
        CGS_MutStrRef ref = cgs_mutstr_ref(&s);
        ASSERT_TRUE(cgs_chars(ref) == s.chars);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_chars: writing through the pointer changes the string");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        cgs_chars(&sb)[0] = 'X';
        ASSERT_TRUE(cgs_equal(&sb, "Xbc"));
    }

    FOR_EACH_ZSTR("cgs_chars: every zstr_t type", "hello",
        ASSERT_TRUE(strcmp(cgs_chars(s), "hello") == 0));
}
