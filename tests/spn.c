#include "test_common.h"
#define cgs_debug_break()


void test_spn()
{
    /* ════════════════════════════════════════════════════════════
     * cgs_spn — first chunk made up ONLY of chars in charset
     * ════════════════════════════════════════════════════════════ */

    TEST("cgs_spn: leading run of charset chars");
    {
        /* "aaabbb" with charset "a" → "aaa" */
        CGS_StrView v = cgs_spn(cgs_strv("aaabbb"), cgs_strv("a"));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("aaa")));
    }

    TEST("cgs_spn: whole string matches charset");
    {
        CGS_StrView v = cgs_spn(cgs_strv("12345"), cgs_strv("0123456789"));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("12345")));
    }

    TEST("cgs_spn: first char not in charset → empty view");
    {
        CGS_StrView v = cgs_spn(cgs_strv("xabc"), cgs_strv("abc"));
        ASSERT_TRUE(v.len == 0);
    }

    TEST("cgs_spn: empty source → empty view");
    {
        CGS_StrView v = cgs_spn(cgs_strv(""), cgs_strv("abc"));
        ASSERT_TRUE(v.len == 0);
    }

    TEST("cgs_spn: empty charset → empty view");
    {
        CGS_StrView v = cgs_spn(cgs_strv("abc"), cgs_strv(""));
        ASSERT_TRUE(v.len == 0);
    }

    TEST("cgs_spn: view begins at start of source");
    {
        CGS_StrView src = cgs_strv("aabxx");
        CGS_StrView v = cgs_spn(src, cgs_strv("ab"));
        ASSERT_TRUE(v.chars == src.chars);
        ASSERT_TRUE(cgs_equal(v, cgs_strv("aab")));
    }

    TEST("cgs_spn: repeated charset chars are handled");
    {
        /* charset "aА" duplicate-free behaviour: "aaa bbb", charset "a " */
        CGS_StrView v = cgs_spn(cgs_strv("aaa bbb"), cgs_strv("a "));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("aaa ")));
    }

    /* ════════════════════════════════════════════════════════════
     * cgs_cspn — first chunk made up ONLY of chars NOT in charset
     * ════════════════════════════════════════════════════════════ */

    TEST("cgs_cspn: stop at first charset char");
    {
        /* "abc123" charset "0123456789" → "abc" */
        CGS_StrView v = cgs_cspn(cgs_strv("abc123"), cgs_strv("0123456789"));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("abc")));
    }

    TEST("cgs_cspn: no charset char present → whole string");
    {
        CGS_StrView v = cgs_cspn(cgs_strv("hello"), cgs_strv("xyz"));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("hello")));
    }

    TEST("cgs_cspn: first char in charset → empty view");
    {
        CGS_StrView v = cgs_cspn(cgs_strv(",abc"), cgs_strv(","));
        ASSERT_TRUE(v.len == 0);
    }

    TEST("cgs_cspn: empty source → empty view");
    {
        CGS_StrView v = cgs_cspn(cgs_strv(""), cgs_strv(","));
        ASSERT_TRUE(v.len == 0);
    }

    TEST("cgs_cspn: empty charset → whole string");
    {
        /* nothing to stop at, so the whole string qualifies */
        CGS_StrView v = cgs_cspn(cgs_strv("abc"), cgs_strv(""));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("abc")));
    }

    TEST("cgs_cspn: multi-char charset, stop at earliest match");
    {
        /* "abc;def,ghi" charset ";," → "abc" (';' comes first) */
        CGS_StrView v = cgs_cspn(cgs_strv("abc;def,ghi"), cgs_strv(";,"));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("abc")));
    }

    FOR_EACH_ANYSTR("cgs_spn, cgs_cspn: every anystr_t type as src", "aab,c",
        const char *begin = cgs_strv(s).chars;
        CGS_StrView in = cgs_spn(s, "ab");
        CGS_StrView out = cgs_cspn(s, ",;");
        ASSERT_TRUE(in.chars == begin && in.len == 3);
        ASSERT_TRUE(out.chars == begin && out.len == 3));

    FOR_EACH_ANYSTR("cgs_spn, cgs_cspn: every anystr_t type as charset", "ab",
        ASSERT_TRUE(cgs_equal(cgs_spn("abba#ab", s), "abba"));
        ASSERT_TRUE(cgs_equal(cgs_cspn("xyz#ab", s), "xyz#")));

    TEST("cgs_spn, cgs_cspn: do not look past the end of a view");
    {
        CGS_StrView v = cgs_strv("aaaa,", 0, 2);
        ASSERT_EQ(cgs_len(cgs_spn(v, "a")), 2);
        ASSERT_EQ(cgs_len(cgs_cspn(v, ",")), 2);
    }

    TEST("cgs_spn, cgs_cspn: high bytes");
    {
        ASSERT_STR_EQ(cgs_spn("\xff\x80-", "\x80\xff"), "\xff\x80");
        ASSERT_STR_EQ(cgs_cspn("ab\xff-", "\xff"), "ab");
    }
}
