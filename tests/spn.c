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

    /* ════════════════════════════════════════════════════════════
     * (2) CGS_StrView *src — returns the section and moves the view past it
     * ════════════════════════════════════════════════════════════ */

    TEST("cgs_spn: StrView walk (doc example)");
    {
        CGS_StrView walk = cgs_strv("123abc");
        CGS_StrView digits = cgs_spn(&walk, "0123456789");
        ASSERT_STR_EQ(digits, "123");
        ASSERT_STR_EQ(walk, "abc");
    }

    TEST("cgs_spn: StrView walk returns a view at the old start and moves past it");
    {
        const char *src = "aabxx";
        CGS_StrView walk = cgs_strv(src);
        CGS_StrView v = cgs_spn(&walk, "ab");
        ASSERT_TRUE(v.chars == src && v.len == 3);
        ASSERT_TRUE(walk.chars == src + 3);
        ASSERT_EQ(walk.len, 2);
    }

    TEST("cgs_cspn: StrView walk returns a view at the old start and moves past it");
    {
        const char *src = "abc;def";
        CGS_StrView walk = cgs_strv(src);
        CGS_StrView v = cgs_cspn(&walk, ";,");
        ASSERT_TRUE(v.chars == src && v.len == 3);
        ASSERT_TRUE(walk.chars == src + 3);
        ASSERT_EQ(walk.len, 4);
        ASSERT_STR_EQ(walk, ";def");
    }

    TEST("cgs_spn: StrView walk with an empty section is not moved");
    {
        const char *src = "xabc";
        CGS_StrView walk = cgs_strv(src);
        CGS_StrView v = cgs_spn(&walk, "abc");
        ASSERT_EQ(v.len, 0);
        ASSERT_TRUE(walk.chars == src);
        ASSERT_EQ(walk.len, 4);
    }

    TEST("cgs_cspn: StrView walk with an empty section is not moved");
    {
        const char *src = ",abc";
        CGS_StrView walk = cgs_strv(src);
        CGS_StrView v = cgs_cspn(&walk, ",");
        ASSERT_EQ(v.len, 0);
        ASSERT_TRUE(walk.chars == src);
        ASSERT_EQ(walk.len, 4);
    }

    TEST("cgs_spn, cgs_cspn: StrView walk consumed entirely");
    {
        CGS_StrView a = cgs_strv("12345");
        ASSERT_STR_EQ(cgs_spn(&a, "0123456789"), "12345");
        ASSERT_EQ(a.len, 0);

        CGS_StrView b = cgs_strv("hello");
        ASSERT_STR_EQ(cgs_cspn(&b, "xyz"), "hello");
        ASSERT_EQ(b.len, 0);

        CGS_StrView c = cgs_strv("abc");
        ASSERT_STR_EQ(cgs_cspn(&c, ""), "abc");
        ASSERT_EQ(c.len, 0);
    }

    TEST("cgs_spn, cgs_cspn: empty charset with spn leaves StrView walk unmoved");
    {
        CGS_StrView walk = cgs_strv("abc");
        ASSERT_EQ(cgs_spn(&walk, "").len, 0);
        ASSERT_EQ(walk.len, 3);
    }

    TEST("cgs_spn, cgs_cspn: empty StrView walk");
    {
        CGS_StrView walk = cgs_strv("");
        ASSERT_EQ(cgs_spn(&walk, "abc").len, 0);
        ASSERT_EQ(walk.len, 0);
        ASSERT_EQ(cgs_cspn(&walk, "abc").len, 0);
        ASSERT_EQ(walk.len, 0);
    }

    TEST("cgs_spn, cgs_cspn: StrView walk tokenizing loop");
    {
        CGS_StrView walk = cgs_strv("a;b,,c|d");
        const char *expected[] = { "a", "b", "c", "d" };
        int i = 0;
        for (;;)
        {
            cgs_spn(&walk, ",;|");
            if (walk.len == 0)
                break;
            CGS_StrView tok = cgs_cspn(&walk, ",;|");
            if (i < 4)
                ASSERT_STR_EQ(tok, expected[i]);
            i++;
        }
        ASSERT_EQ(i, 4);
    }

    TEST("cgs_spn, cgs_cspn: StrView walk with leading and trailing delimiters");
    {
        CGS_StrView walk = cgs_strv(" \t a b \n");
        cgs_spn(&walk, " \t\n");
        ASSERT_STR_EQ(cgs_cspn(&walk, " \t\n"), "a");
        cgs_spn(&walk, " \t\n");
        ASSERT_STR_EQ(cgs_cspn(&walk, " \t\n"), "b");
        ASSERT_STR_EQ(cgs_spn(&walk, " \t\n"), " \n");
        ASSERT_EQ(walk.len, 0);
    }

    TEST("cgs_spn, cgs_cspn: the charset may change between calls on a StrView walk");
    {
        CGS_StrView walk = cgs_strv("key=some value;rest");
        CGS_StrView key = cgs_cspn(&walk, "=");
        CGS_StrView eq  = cgs_spn(&walk, "=");
        CGS_StrView val = cgs_cspn(&walk, ";");
        ASSERT_STR_EQ(key, "key");
        ASSERT_STR_EQ(eq, "=");
        ASSERT_STR_EQ(val, "some value");
        ASSERT_STR_EQ(walk, ";rest");
    }

    TEST("cgs_spn, cgs_cspn: StrView walk does not look past the end of the view");
    {
        const char *src = "aaaa,";
        CGS_StrView a = cgs_strv(src, 0, 2);
        ASSERT_EQ(cgs_spn(&a, "a").len, 2);
        ASSERT_EQ(a.len, 0);
        ASSERT_TRUE(a.chars == src + 2);

        CGS_StrView b = cgs_strv(src, 0, 2);
        ASSERT_EQ(cgs_cspn(&b, ",").len, 2);
        ASSERT_EQ(b.len, 0);
        ASSERT_TRUE(b.chars == src + 2);

        CGS_StrView c = cgs_strv("ab cd", 0, 4);
        ASSERT_STR_EQ(cgs_cspn(&c, " "), "ab");
        cgs_spn(&c, " ");
        ASSERT_STR_EQ(cgs_cspn(&c, " "), "c");
        ASSERT_EQ(c.len, 0);
    }

    TEST("cgs_spn, cgs_cspn: StrView walk with high bytes");
    {
        CGS_StrView walk = cgs_strv("\xff\x80-ab\xff");
        ASSERT_STR_EQ(cgs_spn(&walk, "\x80\xff"), "\xff\x80");
        ASSERT_STR_EQ(cgs_cspn(&walk, "\xff"), "-ab");
        ASSERT_STR_EQ(walk, "\xff");
    }

    FOR_EACH_ANYSTR("cgs_spn: every anystr_t type as charset with a StrView walk", "ab",
        CGS_StrView walk = cgs_strv("abba#ab");
        ASSERT_STR_EQ(cgs_spn(&walk, s), "abba");
        ASSERT_STR_EQ(walk, "#ab"));

    FOR_EACH_ANYSTR("cgs_cspn: every anystr_t type as charset with a StrView walk", "ab",
        CGS_StrView walk = cgs_strv("xyz#ab");
        ASSERT_STR_EQ(cgs_cspn(&walk, s), "xyz#");
        ASSERT_STR_EQ(walk, "ab"));

    /* ════════════════════════════════════════════════════════════
     * (3) CGS_ZStrView *src
     * ════════════════════════════════════════════════════════════ */

    TEST("cgs_spn: ZStrView walk returns a view at the old start and moves past it");
    {
        const char *src = "123abc";
        CGS_ZStrView walk = cgs_zstrv(src);
        CGS_StrView v = cgs_spn(&walk, "0123456789");
        ASSERT_TRUE(v.chars == src && v.len == 3);
        ASSERT_TRUE(cgs_chars(walk) == src + 3);
        ASSERT_EQ(cgs_len(walk), 3);
        ASSERT_TRUE(strcmp(cgs_chars(walk), "abc") == 0);
    }

    TEST("cgs_cspn: ZStrView walk returns a view at the old start and moves past it");
    {
        const char *src = "  one, two";
        CGS_ZStrView walk = cgs_zstrv(src);

        cgs_spn(&walk, " ,");
        CGS_StrView t1 = cgs_cspn(&walk, " ,");
        ASSERT_TRUE(t1.chars == src + 2 && t1.len == 3);
        ASSERT_TRUE(cgs_chars(walk) == src + 5);
        ASSERT_EQ(cgs_len(walk), 5);
        ASSERT_TRUE(strcmp(cgs_chars(walk), ", two") == 0);

        cgs_spn(&walk, " ,");
        CGS_StrView t2 = cgs_cspn(&walk, " ,");
        ASSERT_STR_EQ(t2, "two");
        ASSERT_EQ(cgs_len(walk), 0);
        ASSERT_EQ(cgs_chars(walk)[0], '\0');
    }

    TEST("cgs_spn, cgs_cspn: ZStrView walk with an empty section is not moved");
    {
        const char *src = "x,y";
        CGS_ZStrView walk = cgs_zstrv(src);
        ASSERT_EQ(cgs_spn(&walk, ",").len, 0);
        ASSERT_TRUE(cgs_chars(walk) == src);
        cgs_advance(&walk, 1);
        ASSERT_EQ(cgs_cspn(&walk, ",").len, 0);
        ASSERT_TRUE(cgs_chars(walk) == src + 1);
        ASSERT_EQ(cgs_len(walk), 2);
    }

    TEST("cgs_spn, cgs_cspn: ZStrView walk consumed entirely");
    {
        CGS_ZStrView a = cgs_zstrv("aaaa");
        ASSERT_STR_EQ(cgs_spn(&a, "a"), "aaaa");
        ASSERT_EQ(cgs_len(a), 0);
        ASSERT_EQ(cgs_chars(a)[0], '\0');

        CGS_ZStrView b = cgs_zstrv("hello");
        ASSERT_STR_EQ(cgs_cspn(&b, ""), "hello");
        ASSERT_EQ(cgs_len(b), 0);
        ASSERT_EQ(cgs_chars(b)[0], '\0');
    }

    TEST("cgs_spn, cgs_cspn: empty ZStrView walk");
    {
        CGS_ZStrView walk = cgs_zstrv("");
        ASSERT_EQ(cgs_spn(&walk, "abc").len, 0);
        ASSERT_EQ(cgs_cspn(&walk, "abc").len, 0);
        ASSERT_EQ(cgs_len(walk), 0);
        ASSERT_EQ(cgs_chars(walk)[0], '\0');
    }

    TEST("cgs_spn, cgs_cspn: ZStrView walk tokenizing loop");
    {
        CGS_ZStrView walk = cgs_zstrv("foo\tbar baz\nqux\n");
        const char *expected[] = { "foo", "bar", "baz", "qux" };
        int i = 0;
        for (;;)
        {
            cgs_spn(&walk, " \t\n");
            if (cgs_len(walk) == 0)
                break;
            CGS_StrView tok = cgs_cspn(&walk, " \t\n");
            if (i < 4)
                ASSERT_STR_EQ(tok, expected[i]);
            i++;
        }
        ASSERT_EQ(i, 4);
        ASSERT_EQ(cgs_chars(walk)[0], '\0');
    }

    FOR_EACH_ANYSTR("cgs_spn, cgs_cspn: every anystr_t type as charset with a ZStrView walk", ",;",
        CGS_ZStrView walk = cgs_zstrv(";,a,b");
        ASSERT_STR_EQ(cgs_spn(&walk, s), ";,");
        ASSERT_STR_EQ(cgs_cspn(&walk, s), "a");
        ASSERT_STR_EQ(walk, ",b"));
}
