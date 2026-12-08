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

    TEST("cgs_spn: charset with multiple chars");
    {
        /* "abc123" charset "abc" → "abc" */
        CGS_StrView v = cgs_spn(cgs_strv("abc123"), cgs_strv("abc"));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("abc")));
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

    TEST("cgs_cspn: stop at first delimiter");
    {
        /* "hello world" charset " " → "hello" */
        CGS_StrView v = cgs_cspn(cgs_strv("hello world"), cgs_strv(" "));
        ASSERT_TRUE(cgs_equal(v, cgs_strv("hello")));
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

    /* ════════════════════════════════════════════════════════════
     * cgs_next_token —
     * delim_set is treated as a delimiter.
     * ════════════════════════════════════════════════════════════ */

    TEST("cgs_next_token: mixed single-char delimiters");
    {
        CGS_StrView base = cgs_strv("a;b,c|d");
        const char *expected[] = { "a", "b", "c", "d" };
        int i = 0;

        for (;;)
        {
            auto r = cgs_next_token(&base, cgs_strv(";,|"));
            if (r.err.ec == CGS_NOT_FOUND) break;
            ASSERT_TRUE(cgs_equal(r.val, cgs_strv(expected[i])));
            i++;
        }
        ASSERT_TRUE(i == 4);
    }

    TEST("cgs_next_token: skips leading delimiters from the set");
    {
        /* leading mix of ' ' and '\t' skipped */
        CGS_StrView base = cgs_strv(" \t a b");
        auto r = cgs_next_token(&base, cgs_strv(" \t"));
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, cgs_strv("a")));
    }

    TEST("cgs_next_token: collapses consecutive delimiters of differing kinds");
    {
        /* "a,;|b" with set ",;|" → "a" then "b" */
        CGS_StrView base = cgs_strv("a,;|b");

        auto r1 = cgs_next_token(&base, cgs_strv(",;|"));
        ASSERT_TRUE(cgs_equal(r1.val, cgs_strv("a")));

        auto r2 = cgs_next_token(&base, cgs_strv(",;|"));
        ASSERT_TRUE(cgs_equal(r2.val, cgs_strv("b")));

        auto r3 = cgs_next_token(&base, cgs_strv(",;|"));
        ASSERT_TRUE(r3.err.ec == CGS_NOT_FOUND);
    }

    TEST("cgs_next_token: whitespace tokenization");
    {
        CGS_StrView base = cgs_strv("foo\tbar baz\nqux");
        const char *expected[] = { "foo", "bar", "baz", "qux" };
        int i = 0;

        for (;;)
        {
            auto r = cgs_next_token(&base, cgs_strv(" \t\n"));
            if (r.err.ec == CGS_NOT_FOUND) break;
            ASSERT_TRUE(cgs_equal(r.val, cgs_strv(expected[i])));
            i++;
        }
        ASSERT_TRUE(i == 4);
    }

    TEST("cgs_next_token: empty base → NOT_FOUND");
    {
        CGS_StrView base = cgs_strv("");
        auto r = cgs_next_token(&base, cgs_strv(",;"));
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND);
    }

    TEST("cgs_next_token: base entirely delimiters → NOT_FOUND");
    {
        CGS_StrView base = cgs_strv(";,;,");
        auto r = cgs_next_token(&base, cgs_strv(",;"));
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND);
    }

    TEST("cgs_next_token: no delimiter present → whole string");
    {
        CGS_StrView base = cgs_strv("single");
        auto r1 = cgs_next_token(&base, cgs_strv(",;|"));
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, cgs_strv("single")));

        auto r2 = cgs_next_token(&base, cgs_strv(",;|"));
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND);
    }

    TEST("cgs_next_token: single-element delim set behaves like next_tok");
    {
        CGS_StrView base = cgs_strv("a,b,c");
        const char *expected[] = { "a", "b", "c" };
        int i = 0;

        for (;;)
        {
            auto r = cgs_next_token(&base, cgs_strv(","));
            if (r.err.ec == CGS_NOT_FOUND) break;
            ASSERT_TRUE(cgs_equal(r.val, cgs_strv(expected[i])));
            i++;
        }
        ASSERT_TRUE(i == 3);
    }
}
