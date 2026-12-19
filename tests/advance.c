#include "test_common.h"

// ============================================================================
// cgs_advance
// ============================================================================

#define ADV_IS_ZSTRV(x) _Generic((x), CGS_ZStrView: 1, default: 0)
#define ADV_IS_STRV(x)  _Generic((x), CGS_StrView: 1, default: 0)

void test_advance() {
    /* ── (1) zstr_t source → CGS_ZStrView ───────────────────────────────── */

    TEST("cgs_advance: doc example with a literal");
    {
        ASSERT_TRUE(cgs_equal(cgs_advance("> command", 2), "command"));
    }

    TEST("cgs_advance: zstr_t sources give a CGS_ZStrView");
    {
        char arr[8] = "abc";
        unsigned char uarr[8] = "abc";
        char mem[8] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("abc");
        ASSERT_TRUE(ADV_IS_ZSTRV(cgs_advance("abc", 1)));
        ASSERT_TRUE(ADV_IS_ZSTRV(cgs_advance(arr, 1)));
        ASSERT_TRUE(ADV_IS_ZSTRV(cgs_advance(uarr, 1)));
        ASSERT_TRUE(ADV_IS_ZSTRV(cgs_advance(&sb, 1)));
        ASSERT_TRUE(ADV_IS_ZSTRV(cgs_advance(&d, 1)));
        ASSERT_TRUE(ADV_IS_ZSTRV(cgs_advance(cgs_zstrv("abc"), 1)));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_advance: by 0 gives the whole source");
    {
        const char *src = "hello";
        CGS_ZStrView z = cgs_advance(src, 0);
        ASSERT_TRUE(cgs_chars(z) == src);
        ASSERT_EQ(cgs_len(z), 5);
    }

    TEST("cgs_advance: by a middle amount points into the source");
    {
        const char *src = "hello world";
        CGS_ZStrView z = cgs_advance(src, 6);
        ASSERT_TRUE(cgs_chars(z) == src + 6);
        ASSERT_TRUE(cgs_equal(z, "world"));
        ASSERT_EQ(cgs_len(z), 5);
    }

    TEST("cgs_advance: by the full length gives an empty, null-terminated view");
    {
        const char *src = "abc";
        CGS_ZStrView z = cgs_advance(src, 3);
        ASSERT_EQ(cgs_len(z), 0);
        ASSERT_TRUE(cgs_chars(z) == src + 3);
        ASSERT_TRUE(cgs_chars(z)[0] == '\0');
    }

    TEST("cgs_advance: empty source by 0");
    {
        CGS_ZStrView z = cgs_advance("", 0);
        ASSERT_EQ(cgs_len(z), 0);
        ASSERT_TRUE(cgs_chars(z)[0] == '\0');
    }

    TEST("cgs_advance: result is null-terminated like the source");
    {
        CGS_ZStrView z = cgs_advance("prefix:value", 7);
        ASSERT_TRUE(strcmp(cgs_chars(z), "value") == 0);
    }

    TEST("cgs_advance: from a DStr");
    {
        CGS_DStr d = cgs_dstr_init_from("key=val");
        CGS_ZStrView z = cgs_advance(&d, 4);
        ASSERT_TRUE(cgs_equal(z, "val"));
        ASSERT_TRUE(cgs_chars(z) == d.chars + 4);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_advance: from a StrBuf");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_ZStrView z = cgs_advance(&sb, 2);
        ASSERT_TRUE(cgs_equal(z, "cdef"));
        ASSERT_TRUE(cgs_chars(z) == mem + 2);
    }

    TEST("cgs_advance: from a char array");
    {
        char arr[16] = "0123456789";
        CGS_ZStrView z = cgs_advance(arr, 9);
        ASSERT_TRUE(cgs_equal(z, "9"));
    }

    TEST("cgs_advance: from a ZStrView adds to its start");
    {
        const char *src = "abcdef";
        CGS_ZStrView z = cgs_advance(cgs_zstrv(src, 2), 3);
        ASSERT_TRUE(cgs_chars(z) == src + 5);
        ASSERT_TRUE(cgs_equal(z, "f"));
    }

    TEST("cgs_advance: chained advances add up");
    {
        CGS_ZStrView z = cgs_advance(cgs_advance("abcdef", 1), 2);
        ASSERT_TRUE(cgs_equal(z, "def"));
    }

    TEST("cgs_advance: source is not modified");
    {
        char arr[8] = "abc";
        cgs_advance(arr, 2);
        ASSERT_TRUE(strcmp(arr, "abc") == 0);
    }

    /* ── (2) CGS_StrView source → CGS_StrView ───────────────────────────── */

    TEST("cgs_advance: StrView source gives a CGS_StrView");
    {
        ASSERT_TRUE(ADV_IS_STRV(cgs_advance(cgs_strv("abc"), 1)));
    }

    TEST("cgs_advance: StrView source keeps its end");
    {
        const char *src = "0123456789";
        CGS_StrView v = cgs_advance(cgs_strv(src, 2, 6), 3);
        ASSERT_TRUE(v.chars == src + 5);
        ASSERT_EQ(v.len, 1);
        ASSERT_TRUE(cgs_equal(v, "5"));
    }

    TEST("cgs_advance: StrView by its full length is empty at its end");
    {
        const char *src = "0123456789";
        CGS_StrView v = cgs_advance(cgs_strv(src, 2, 6), 4);
        ASSERT_EQ(v.len, 0);
        ASSERT_TRUE(v.chars == src + 6);
    }

    TEST("cgs_advance: StrView by 0 is unchanged");
    {
        const char *src = "abc";
        CGS_StrView v = cgs_advance(cgs_strv(src, 1, 3), 0);
        ASSERT_TRUE(v.chars == src + 1);
        ASSERT_EQ(v.len, 2);
    }

    /* ── (3) CGS_StrView* ───────────────────────────────────────────────── */

    TEST("cgs_advance: doc example with a StrView walk");
    {
        CGS_StrView s = cgs_strv("> command");
        if (cgs_starts_with(s, "> "))
            cgs_advance(&s, 2);
        ASSERT_TRUE(cgs_equal(s, "command"));
    }

    TEST("cgs_advance: StrView walk moves its start and shrinks its length");
    {
        const char *src = "abcdef";
        CGS_StrView s = cgs_strv(src);
        cgs_advance(&s, 2);
        ASSERT_TRUE(s.chars == src + 2);
        ASSERT_EQ(s.len, 4);
        cgs_advance(&s, 3);
        ASSERT_TRUE(s.chars == src + 5);
        ASSERT_EQ(s.len, 1);
    }

    TEST("cgs_advance: StrView walk by 0 is unchanged");
    {
        const char *src = "abc";
        CGS_StrView s = cgs_strv(src);
        cgs_advance(&s, 0);
        ASSERT_TRUE(s.chars == src);
        ASSERT_EQ(s.len, 3);
    }

    TEST("cgs_advance: StrView walk by its length becomes empty");
    {
        const char *src = "abc";
        CGS_StrView s = cgs_strv(src);
        cgs_advance(&s, 3);
        ASSERT_EQ(s.len, 0);
        ASSERT_TRUE(s.chars == src + 3);
    }

    TEST("cgs_advance: StrView walk into a sub-range keeps its end");
    {
        CGS_StrView s = cgs_strv("[abc]", 1, 4);
        cgs_advance(&s, 1);
        ASSERT_TRUE(cgs_equal(s, "bc"));
    }

    /* ── (4) CGS_ZStrView* ──────────────────────────────────────────────── */

    TEST("cgs_advance: ZStrView walk moves its start");
    {
        const char *src = "abcdef";
        CGS_ZStrView z = cgs_zstrv(src);
        cgs_advance(&z, 4);
        ASSERT_TRUE(cgs_chars(z) == src + 4);
        ASSERT_EQ(cgs_len(z), 2);
        ASSERT_TRUE(cgs_equal(z, "ef"));
    }

    TEST("cgs_advance: ZStrView walk by its length is empty and null-terminated");
    {
        CGS_ZStrView z = cgs_zstrv("ab");
        cgs_advance(&z, 2);
        ASSERT_EQ(cgs_len(z), 0);
        ASSERT_TRUE(cgs_chars(z)[0] == '\0');
    }

    TEST("cgs_advance: ZStrView walk by 0 is unchanged");
    {
        const char *src = "xyz";
        CGS_ZStrView z = cgs_zstrv(src);
        cgs_advance(&z, 0);
        ASSERT_TRUE(cgs_chars(z) == src);
        ASSERT_EQ(cgs_len(z), 3);
    }

    TEST("cgs_advance: ZStrView walk used to consume a prefix");
    {
        CGS_ZStrView z = cgs_zstrv("--flag");
        while (cgs_starts_with(z, '-'))
            cgs_advance(&z, 1);
        ASSERT_TRUE(cgs_equal(z, "flag"));
    }

    FOR_EACH_ZSTR("cgs_advance: every zstr_t type", "hello",
        CGS_ZStrView r = cgs_advance(s, 2);
        ASSERT_TRUE(strcmp(cgs_chars(r), "llo") == 0);
        ASSERT_EQ(cgs_len(r), 3);
        ASSERT_TRUE(cgs_chars(r) == cgs_chars(s) + 2));
}
