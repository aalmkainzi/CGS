#include "test_common.h"

// ============================================================================
// cgs_next_token
// ============================================================================

void test_next_token() {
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

    FOR_EACH_ANYSTR("cgs_next_token: every anystr_t type as charset", ",;",
        CGS_StrView walk = cgs_strv(";a,b");
        CGS_Result(CGS_StrView) r = cgs_next_token(&walk, s);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a")));

    TEST("cgs_next_token: walk stops just past the sequence, at the delimiter");
    {
        const char *src = "  one, two";
        CGS_StrView walk = cgs_strv(src);

        CGS_Result(CGS_StrView) r = cgs_next_token(&walk, " ,");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(r.val.chars == src + 2 && r.val.len == 3);
        ASSERT_TRUE(walk.chars == src + 5);
        ASSERT_STR_EQ(walk, ", two");

        r = cgs_next_token(&walk, " ,");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(r.val.chars == src + 7 && r.val.len == 3);
        ASSERT_EQ(walk.len, 0);

        ASSERT_EQ(cgs_next_token(&walk, " ,").err.ec, CGS_NOT_FOUND);
    }

    TEST("cgs_next_token: an empty charset gives all that is left");
    {
        CGS_StrView walk = cgs_strv("a b,c");
        CGS_Result(CGS_StrView) r = cgs_next_token(&walk, "");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_STR_EQ(r.val, "a b,c");
        ASSERT_EQ(walk.len, 0);
    }

    TEST("cgs_next_token: the charset may change between calls");
    {
        CGS_StrView walk = cgs_strv("key=some value;rest");
        CGS_Result(CGS_StrView) key   = cgs_next_token(&walk, "=");
        CGS_Result(CGS_StrView) value = cgs_next_token(&walk, "=;");
        ASSERT_STR_EQ(key.val, "key");
        ASSERT_STR_EQ(value.val, "some value");
        ASSERT_STR_EQ(walk, ";rest");
    }

    TEST("cgs_next_token: does not look past the end of the view");
    {
        CGS_StrView walk = cgs_strv("ab cd", 0, 4);
        CGS_Result(CGS_StrView) first  = cgs_next_token(&walk, " ");
        CGS_Result(CGS_StrView) second = cgs_next_token(&walk, " ");
        ASSERT_STR_EQ(first.val, "ab");
        ASSERT_STR_EQ(second.val, "c");
        ASSERT_EQ(cgs_next_token(&walk, " ").err.ec, CGS_NOT_FOUND);
    }

    /* ── (2) CGS_ZStrView* walk ─────────────────────────────────────────── */

    TEST("cgs_next_token: ZStrView walk stops just past the sequence, at the delimiter");
    {
        const char *src = "  one, two";
        CGS_ZStrView walk = cgs_zstrv(src);

        CGS_Result(CGS_StrView) r = cgs_next_token(&walk, " ,");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(r.val.chars == src + 2 && r.val.len == 3);
        ASSERT_TRUE(cgs_chars(walk) == src + 5);
        ASSERT_TRUE(strcmp(cgs_chars(walk), ", two") == 0);
        ASSERT_EQ(cgs_len(walk), 5);

        r = cgs_next_token(&walk, " ,");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_STR_EQ(r.val, "two");
        ASSERT_EQ(cgs_len(walk), 0);
        ASSERT_EQ(cgs_chars(walk)[0], '\0');

        ASSERT_EQ(cgs_next_token(&walk, " ,").err.ec, CGS_NOT_FOUND);
    }

    TEST("cgs_next_token: ZStrView walk that is empty or made only of delimiters");
    {
        CGS_ZStrView empty = cgs_zstrv("");
        CGS_ZStrView delims = cgs_zstrv(" ,, ");
        ASSERT_EQ(cgs_next_token(&empty, " ,").err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_next_token(&delims, " ,").err.ec, CGS_NOT_FOUND);
    }
}
