#include "test_common.h"

// ============================================================================
// cgs_skip
// ============================================================================

#define SKIP_IS_ZSTRV(x) _Generic((x), CGS_ZStrView: 1, default: 0)
#define SKIP_IS_STRV(x)  _Generic((x), CGS_StrView: 1, default: 0)

void test_skip() {
    /* ── (1) zstr_t source → CGS_ZStrView ───────────────────────────────── */

    TEST("cgs_skip: doc example");
    {
        CGS_ZStrView s = cgs_skip("    hello world", ' ');
        ASSERT_TRUE(cgs_equal(s, "hello world"));
    }

    TEST("cgs_skip: zstr_t sources give a CGS_ZStrView");
    {
        char arr[8] = "  a";
        char mem[8] = "  b";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("  c");
        ASSERT_TRUE(SKIP_IS_ZSTRV(cgs_skip("  x", ' ')));
        ASSERT_TRUE(SKIP_IS_ZSTRV(cgs_skip(arr, ' ')));
        ASSERT_TRUE(SKIP_IS_ZSTRV(cgs_skip(&sb, ' ')));
        ASSERT_TRUE(SKIP_IS_ZSTRV(cgs_skip(&d, ' ')));
        ASSERT_TRUE(SKIP_IS_ZSTRV(cgs_skip(cgs_zstrv("  z"), ' ')));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_skip: result points into the source");
    {
        const char *src = "---abc";
        CGS_ZStrView s = cgs_skip(src, '-');
        ASSERT_TRUE(cgs_chars(s) == src + 3);
        ASSERT_EQ(cgs_len(s), 3);
    }

    TEST("cgs_skip: only leading delims are skipped, inner and trailing are kept");
    {
        CGS_ZStrView s = cgs_skip("..a.b..", '.');
        ASSERT_TRUE(cgs_equal(s, "a.b.."));
    }

    TEST("cgs_skip: no leading delim leaves the source unchanged");
    {
        const char *src = "abc  ";
        CGS_ZStrView s = cgs_skip(src, ' ');
        ASSERT_TRUE(cgs_chars(s) == src);
        ASSERT_TRUE(cgs_equal(s, "abc  "));
    }

    TEST("cgs_skip: source made only of delims gives an empty, null-terminated view");
    {
        const char *src = "     ";
        CGS_ZStrView s = cgs_skip(src, ' ');
        ASSERT_EQ(cgs_len(s), 0);
        ASSERT_TRUE(cgs_chars(s) == src + 5);
        ASSERT_TRUE(cgs_chars(s)[0] == '\0');
    }

    TEST("cgs_skip: empty source gives an empty view");
    {
        CGS_ZStrView s = cgs_skip("", ' ');
        ASSERT_EQ(cgs_len(s), 0);
        ASSERT_TRUE(cgs_chars(s)[0] == '\0');
    }

    TEST("cgs_skip: result is null-terminated like the source");
    {
        CGS_ZStrView s = cgs_skip("xxhey", 'x');
        ASSERT_TRUE(strcmp(cgs_chars(s), "hey") == 0);
    }

    TEST("cgs_skip: only the given delim is skipped");
    {
        CGS_ZStrView s = cgs_skip(" \t hi", ' ');
        ASSERT_TRUE(cgs_equal(s, "\t hi"));
    }

    TEST("cgs_skip: delim is case-sensitive");
    {
        CGS_ZStrView s = cgs_skip("aAab", 'a');
        ASSERT_TRUE(cgs_equal(s, "Aab"));
    }

    TEST("cgs_skip: high byte delim");
    {
        CGS_ZStrView s = cgs_skip("\xff\xff" "abc", '\xff');
        ASSERT_TRUE(cgs_equal(s, "abc"));
    }

    TEST("cgs_skip: from a DStr");
    {
        CGS_DStr d = cgs_dstr_init_from("000123");
        CGS_ZStrView s = cgs_skip(&d, '0');
        ASSERT_TRUE(cgs_equal(s, "123"));
        ASSERT_TRUE(cgs_chars(s) == d.chars + 3);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_skip: from a StrBuf");
    {
        char mem[16] = "##tag";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_ZStrView s = cgs_skip(&sb, '#');
        ASSERT_TRUE(cgs_equal(s, "tag"));
    }

    TEST("cgs_skip: from a ZStrView");
    {
        CGS_ZStrView z = cgs_zstrv("ab   cd", 2);
        CGS_ZStrView s = cgs_skip(z, ' ');
        ASSERT_TRUE(cgs_equal(s, "cd"));
    }

    TEST("cgs_skip: source is not modified");
    {
        char arr[16] = "  keep";
        cgs_skip(arr, ' ');
        ASSERT_TRUE(strcmp(arr, "  keep") == 0);
    }

    /* ── (2) CGS_StrView source → CGS_StrView ───────────────────────────── */

    TEST("cgs_skip: StrView source gives a CGS_StrView");
    {
        ASSERT_TRUE(SKIP_IS_STRV(cgs_skip(cgs_strv("  a"), ' ')));
    }

    TEST("cgs_skip: StrView source skips leading delims");
    {
        CGS_StrView s = cgs_skip(cgs_strv("   word   "), ' ');
        ASSERT_TRUE(cgs_equal(s, "word   "));
    }

    TEST("cgs_skip: StrView does not look past its length");
    {
        const char *src = "  ab";
        CGS_StrView s = cgs_skip(cgs_strv(src, 0, 2), ' ');
        ASSERT_EQ(s.len, 0);
        ASSERT_TRUE(s.chars == src + 2);
    }

    TEST("cgs_skip: StrView that ends inside a run of delims");
    {
        const char *src = "x     ";
        CGS_StrView s = cgs_skip(cgs_strv(src, 1, 3), ' ');
        ASSERT_EQ(s.len, 0);
        ASSERT_TRUE(s.chars == src + 3);
    }

    TEST("cgs_skip: StrView into the middle keeps its end");
    {
        CGS_StrView s = cgs_skip(cgs_strv("..a.b..", 1, 5), '.');
        ASSERT_TRUE(cgs_equal(s, "a.b"));
    }

    TEST("cgs_skip: empty StrView");
    {
        const char *src = "abc";
        CGS_StrView s = cgs_skip(cgs_strv(src, 1, 1), 'b');
        ASSERT_EQ(s.len, 0);
    }

    /* ── (3) CGS_StrView* walk ──────────────────────────────────────────── */

    TEST("cgs_skip: doc example with a StrView walk");
    {
        CGS_StrView walk = cgs_strv("    hello world");
        cgs_skip(&walk, ' ');
        ASSERT_TRUE(cgs_equal(walk, "hello world"));
    }

    TEST("cgs_skip: StrView walk with nothing to skip is unchanged");
    {
        const char *src = "abc";
        CGS_StrView walk = cgs_strv(src);
        cgs_skip(&walk, ' ');
        ASSERT_TRUE(walk.chars == src);
        ASSERT_EQ(walk.len, 3);
    }

    TEST("cgs_skip: StrView walk made only of delims becomes empty");
    {
        const char *src = "----";
        CGS_StrView walk = cgs_strv(src);
        cgs_skip(&walk, '-');
        ASSERT_EQ(walk.len, 0);
        ASSERT_TRUE(walk.chars == src + 4);
    }

    TEST("cgs_skip: StrView walk does not look past its length");
    {
        const char *src = "   abc";
        CGS_StrView walk = cgs_strv(src, 0, 2);
        cgs_skip(&walk, ' ');
        ASSERT_EQ(walk.len, 0);
        ASSERT_TRUE(walk.chars == src + 2);
    }

    TEST("cgs_skip: StrView walk used with cgs_next_token to parse words");
    {
        CGS_StrView walk = cgs_strv("  one  two ");
        cgs_skip(&walk, ' ');
        CGS_Result(CGS_StrView) t1 = cgs_next_token(&walk, " ");
        cgs_skip(&walk, ' ');
        CGS_Result(CGS_StrView) t2 = cgs_next_token(&walk, " ");
        cgs_skip(&walk, ' ');
        ASSERT_EQ(t1.err.ec, CGS_OK);
        ASSERT_EQ(t2.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(t1.val, "one"));
        ASSERT_TRUE(cgs_equal(t2.val, "two"));
        ASSERT_EQ(walk.len, 0);
    }

    /* ── (4) CGS_ZStrView* walk ─────────────────────────────────────────── */

    TEST("cgs_skip: ZStrView walk skips leading delims");
    {
        const char *src = "\n\n\nend";
        CGS_ZStrView walk = cgs_zstrv(src);
        cgs_skip(&walk, '\n');
        ASSERT_TRUE(cgs_equal(walk, "end"));
        ASSERT_TRUE(cgs_chars(walk) == src + 3);
    }

    TEST("cgs_skip: ZStrView walk made only of delims becomes empty and null-terminated");
    {
        CGS_ZStrView walk = cgs_zstrv("   ");
        cgs_skip(&walk, ' ');
        ASSERT_EQ(cgs_len(walk), 0);
        ASSERT_TRUE(cgs_chars(walk)[0] == '\0');
    }

    TEST("cgs_skip: ZStrView walk with nothing to skip is unchanged");
    {
        const char *src = "abc";
        CGS_ZStrView walk = cgs_zstrv(src);
        cgs_skip(&walk, 'x');
        ASSERT_TRUE(cgs_chars(walk) == src);
        ASSERT_EQ(cgs_len(walk), 3);
    }

    TEST("cgs_skip: skipping twice is the same as once");
    {
        CGS_ZStrView walk = cgs_zstrv("  a b");
        cgs_skip(&walk, ' ');
        cgs_skip(&walk, ' ');
        ASSERT_TRUE(cgs_equal(walk, "a b"));
    }

    FOR_EACH_ZSTR("cgs_skip: every zstr_t type", "--a-b",
        CGS_ZStrView r = cgs_skip(s, '-');
        ASSERT_TRUE(strcmp(cgs_chars(r), "a-b") == 0);
        ASSERT_EQ(cgs_len(r), 3);
        ASSERT_TRUE(cgs_chars(r) == cgs_chars(s) + 2));
}
