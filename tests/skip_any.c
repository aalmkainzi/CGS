#include "test_common.h"

// ============================================================================
// cgs_skip_any
// ============================================================================

#define SKIPANY_IS_ZSTRV(x) _Generic((x), CGS_ZStrView: 1, default: 0)
#define SKIPANY_IS_STRV(x)  _Generic((x), CGS_StrView: 1, default: 0)

void test_skip_any() {
    /* ── (1) zstr_t source → CGS_ZStrView ───────────────────────────────── */

    TEST("cgs_skip_any: doc example");
    {
        CGS_ZStrView s = cgs_skip_any("\n\n    hello world", " \n");
        ASSERT_TRUE(cgs_equal(s, "hello world"));
    }

    TEST("cgs_skip_any: zstr_t sources give a CGS_ZStrView");
    {
        char arr[8] = " \ta";
        CGS_DStr d = cgs_dstr_init_from(" \tc");
        ASSERT_TRUE(SKIPANY_IS_ZSTRV(cgs_skip_any(" \tx", " \t")));
        ASSERT_TRUE(SKIPANY_IS_ZSTRV(cgs_skip_any(arr, " \t")));
        ASSERT_TRUE(SKIPANY_IS_ZSTRV(cgs_skip_any(&d, " \t")));
        ASSERT_TRUE(SKIPANY_IS_ZSTRV(cgs_skip_any(cgs_zstrv(" z"), " ")));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_skip_any: mixed leading charset characters in any order");
    {
        CGS_ZStrView s = cgs_skip_any("\t \n\r \tvalue", " \t\r\n");
        ASSERT_TRUE(cgs_equal(s, "value"));
    }

    TEST("cgs_skip_any: inner and trailing charset characters are kept");
    {
        CGS_ZStrView s = cgs_skip_any(", a, b, ", ", ");
        ASSERT_TRUE(cgs_equal(s, "a, b, "));
    }

    TEST("cgs_skip_any: result points into the source");
    {
        const char *src = "0x00ff";
        CGS_ZStrView s = cgs_skip_any(src, "0x");
        ASSERT_TRUE(cgs_chars(s) == src + 4);
        ASSERT_TRUE(cgs_equal(s, "ff"));
    }

    TEST("cgs_skip_any: no leading charset character leaves the source unchanged");
    {
        const char *src = "abc";
        CGS_ZStrView s = cgs_skip_any(src, "xyz");
        ASSERT_TRUE(cgs_chars(s) == src);
        ASSERT_EQ(cgs_len(s), 3);
    }

    TEST("cgs_skip_any: empty charset skips nothing");
    {
        const char *src = "  abc";
        CGS_ZStrView s = cgs_skip_any(src, "");
        ASSERT_TRUE(cgs_chars(s) == src);
        ASSERT_TRUE(cgs_equal(s, "  abc"));
    }

    TEST("cgs_skip_any: charset with repeated characters");
    {
        CGS_ZStrView s = cgs_skip_any("aaabbbc", "aabbaa");
        ASSERT_TRUE(cgs_equal(s, "c"));
    }

    TEST("cgs_skip_any: source made only of charset characters gives an empty view");
    {
        const char *src = "abcabc";
        CGS_ZStrView s = cgs_skip_any(src, "cba");
        ASSERT_EQ(cgs_len(s), 0);
        ASSERT_TRUE(cgs_chars(s) == src + 6);
        ASSERT_TRUE(cgs_chars(s)[0] == '\0');
    }

    TEST("cgs_skip_any: empty source");
    {
        CGS_ZStrView s = cgs_skip_any("", " ");
        ASSERT_EQ(cgs_len(s), 0);
    }

    TEST("cgs_skip_any: the null terminator is not part of a string charset");
    {
        /* skipping everything in the charset must stop at the terminator */
        const char *src = "   ";
        CGS_ZStrView s = cgs_skip_any(src, " ");
        ASSERT_EQ(cgs_len(s), 0);
        ASSERT_TRUE(cgs_chars(s) == src + 3);
    }

    TEST("cgs_skip_any: charset given as a StrView only uses its range");
    {
        /* charset view is "ab" out of "abc" — 'c' must not be skipped */
        CGS_ZStrView s = cgs_skip_any("abcab", cgs_strv("abc", 0, 2));
        ASSERT_TRUE(cgs_equal(s, "cab"));
    }

    TEST("cgs_skip_any: charset as DStr and char array");
    {
        CGS_DStr cs = cgs_dstr_init_from("-+");
        char arr[4] = "+-";
        CGS_ZStrView a = cgs_skip_any("-+-5", &cs);
        CGS_ZStrView b = cgs_skip_any("+-+6", arr);
        ASSERT_TRUE(cgs_equal(a, "5"));
        ASSERT_TRUE(cgs_equal(b, "6"));
        cgs_dstr_deinit(&cs);
    }

    TEST("cgs_skip_any: case-sensitive");
    {
        CGS_ZStrView s = cgs_skip_any("aAbB", "ab");
        ASSERT_TRUE(cgs_equal(s, "AbB"));
    }

    TEST("cgs_skip_any: high bytes in the charset");
    {
        CGS_ZStrView s = cgs_skip_any("\x80\xff\x80x", "\xff\x80");
        ASSERT_TRUE(cgs_equal(s, "x"));
    }

    /* ── (2) CGS_StrView source → CGS_StrView ───────────────────────────── */

    TEST("cgs_skip_any: StrView source gives a CGS_StrView");
    {
        ASSERT_TRUE(SKIPANY_IS_STRV(cgs_skip_any(cgs_strv(" a"), " ")));
    }

    TEST("cgs_skip_any: StrView source skips leading charset characters");
    {
        CGS_StrView s = cgs_skip_any(cgs_strv("\t\t  x y"), " \t");
        ASSERT_TRUE(cgs_equal(s, "x y"));
    }

    TEST("cgs_skip_any: StrView does not look past its length");
    {
        const char *src = " \t ab";
        CGS_StrView s = cgs_skip_any(cgs_strv(src, 0, 2), " \t");
        ASSERT_EQ(s.len, 0);
        ASSERT_TRUE(s.chars == src + 2);
    }

    TEST("cgs_skip_any: StrView into the middle keeps its end");
    {
        CGS_StrView s = cgs_skip_any(cgs_strv("xx--ab--yy", 2, 8), "-");
        ASSERT_TRUE(cgs_equal(s, "ab--"));
    }

    /* ── (3) CGS_StrView* walk ──────────────────────────────────────────── */

    TEST("cgs_skip_any: doc example with a StrView walk");
    {
        CGS_StrView walk = cgs_strv("\n\n    hello world");
        cgs_skip_any(&walk, " \n");
        ASSERT_TRUE(cgs_equal(walk, "hello world"));
    }

    TEST("cgs_skip_any: StrView walk made only of charset characters becomes empty");
    {
        const char *src = " \n \n";
        CGS_StrView walk = cgs_strv(src);
        cgs_skip_any(&walk, "\n ");
        ASSERT_EQ(walk.len, 0);
        ASSERT_TRUE(walk.chars == src + 4);
    }

    TEST("cgs_skip_any: StrView walk with empty charset is unchanged");
    {
        const char *src = "  a";
        CGS_StrView walk = cgs_strv(src);
        cgs_skip_any(&walk, "");
        ASSERT_TRUE(walk.chars == src);
        ASSERT_EQ(walk.len, 3);
    }

    TEST("cgs_skip_any: StrView walk does not look past its length");
    {
        const char *src = "    a";
        CGS_StrView walk = cgs_strv(src, 1, 3);
        cgs_skip_any(&walk, " ");
        ASSERT_EQ(walk.len, 0);
        ASSERT_TRUE(walk.chars == src + 3);
    }

    /* ── (4) CGS_ZStrView* walk ─────────────────────────────────────────── */

    TEST("cgs_skip_any: ZStrView walk skips leading charset characters");
    {
        const char *src = "\r\n\r\nbody";
        CGS_ZStrView walk = cgs_zstrv(src);
        cgs_skip_any(&walk, "\r\n");
        ASSERT_TRUE(cgs_equal(walk, "body"));
        ASSERT_TRUE(cgs_chars(walk) == src + 4);
    }

    TEST("cgs_skip_any: ZStrView walk made only of charset characters is empty and null-terminated");
    {
        CGS_ZStrView walk = cgs_zstrv("\t\t");
        cgs_skip_any(&walk, "\t");
        ASSERT_EQ(cgs_len(walk), 0);
        ASSERT_TRUE(cgs_chars(walk)[0] == '\0');
    }

    TEST("cgs_skip_any: ZStrView walk with nothing to skip is unchanged");
    {
        const char *src = "abc";
        CGS_ZStrView walk = cgs_zstrv(src);
        cgs_skip_any(&walk, "xyz");
        ASSERT_TRUE(cgs_chars(walk) == src);
    }

    FOR_EACH_ZSTR("cgs_skip_any: every zstr_t type", "-+a-b",
        CGS_ZStrView r = cgs_skip_any(s, "+-");
        ASSERT_TRUE(strcmp(cgs_chars(r), "a-b") == 0);
        ASSERT_EQ(cgs_len(r), 3);
        ASSERT_TRUE(cgs_chars(r) == cgs_chars(s) + 2));

    FOR_EACH_ANYSTR("cgs_skip_any: every anystr_t type as charset", "+-",
        CGS_StrView walk = cgs_strv("-+a-b");
        CGS_ZStrView zwalk = cgs_zstrv("-+a-b");
        ASSERT_TRUE(cgs_equal(cgs_skip_any("-+a-b", s), "a-b"));
        ASSERT_TRUE(cgs_equal(cgs_skip_any(walk, s), "a-b"));
        cgs_skip_any(&walk, s);
        cgs_skip_any(&zwalk, s);
        ASSERT_TRUE(cgs_equal(walk, "a-b"));
        ASSERT_TRUE(cgs_equal(zwalk, "a-b")));
}
