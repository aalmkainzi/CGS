#include "test_common.h"

// ============================================================================
// cgs_advance
// ============================================================================

#define ADV_IS_STRV(x) _Generic((x), CGS_StrView: 1, default: 0)

void test_advance() {
    /* ── (1) CGS_StrView* ───────────────────────────────────────────────── */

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

    TEST("cgs_advance: doc example with the skipped section");
    {
        CGS_StrView walk = cgs_strv("key=value");
        CGS_StrView key = cgs_advance(&walk, 3);
        ASSERT_TRUE(cgs_equal(key, "key"));
        ASSERT_TRUE(cgs_equal(walk, "=value"));
    }

    TEST("cgs_advance: StrView walk returns a CGS_StrView");
    {
        CGS_StrView s = cgs_strv("abc");
        ASSERT_TRUE(ADV_IS_STRV(cgs_advance(&s, 1)));
    }

    TEST("cgs_advance: StrView walk returns the skipped section of the source");
    {
        const char *src = "abcdef";
        CGS_StrView s = cgs_strv(src);
        CGS_StrView skipped = cgs_advance(&s, 2);
        ASSERT_TRUE(skipped.chars == src);
        ASSERT_EQ(skipped.len, 2);
        ASSERT_TRUE(s.chars == src + 2);
        ASSERT_EQ(s.len, 4);
    }

    TEST("cgs_advance: StrView walk by 0 returns an empty section");
    {
        CGS_StrView s = cgs_strv("abc");
        CGS_StrView skipped = cgs_advance(&s, 0);
        ASSERT_EQ(skipped.len, 0);
        ASSERT_TRUE(cgs_equal(s, "abc"));
    }

    TEST("cgs_advance: StrView walk by its length returns the whole old view");
    {
        const char *src = "abc";
        CGS_StrView s = cgs_strv(src);
        CGS_StrView skipped = cgs_advance(&s, 3);
        ASSERT_TRUE(skipped.chars == src);
        ASSERT_EQ(skipped.len, 3);
        ASSERT_EQ(s.len, 0);
    }

    TEST("cgs_advance: empty StrView by 0");
    {
        CGS_StrView s = cgs_strv("");
        CGS_StrView skipped = cgs_advance(&s, 0);
        ASSERT_EQ(skipped.len, 0);
        ASSERT_EQ(s.len, 0);
    }

    TEST("cgs_advance: StrView walk into a sub-range returns a section of it");
    {
        const char *src = "0123456789";
        CGS_StrView s = cgs_strv(src, 2, 6);
        CGS_StrView skipped = cgs_advance(&s, 3);
        ASSERT_TRUE(skipped.chars == src + 2);
        ASSERT_TRUE(cgs_equal(skipped, "234"));
        ASSERT_TRUE(cgs_equal(s, "5"));
    }

    TEST("cgs_advance: consecutive StrView advances return adjacent sections");
    {
        const char *src = "abcdef";
        CGS_StrView s = cgs_strv(src);
        CGS_StrView a = cgs_advance(&s, 1);
        CGS_StrView b = cgs_advance(&s, 2);
        CGS_StrView c = cgs_advance(&s, 3);
        ASSERT_TRUE(cgs_equal(a, "a"));
        ASSERT_TRUE(cgs_equal(b, "bc"));
        ASSERT_TRUE(cgs_equal(c, "def"));
        ASSERT_TRUE(b.chars == src + 1);
        ASSERT_TRUE(c.chars == src + 3);
        ASSERT_EQ(s.len, 0);
    }

    TEST("cgs_advance: StrView walk does not modify the characters");
    {
        char arr[8] = "abc";
        CGS_StrView s = cgs_strv(arr);
        cgs_advance(&s, 2);
        ASSERT_TRUE(strcmp(arr, "abc") == 0);
    }

    /* ── (2) CGS_ZStrView* ──────────────────────────────────────────────── */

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

    TEST("cgs_advance: ZStrView walk returns a CGS_StrView");
    {
        CGS_ZStrView z = cgs_zstrv("abc");
        ASSERT_TRUE(ADV_IS_STRV(cgs_advance(&z, 1)));
    }

    TEST("cgs_advance: ZStrView walk returns the skipped section of the source");
    {
        const char *src = "key=value";
        CGS_ZStrView z = cgs_zstrv(src);
        CGS_StrView skipped = cgs_advance(&z, 3);
        ASSERT_TRUE(skipped.chars == src);
        ASSERT_EQ(skipped.len, 3);
        ASSERT_TRUE(cgs_equal(skipped, "key"));
        ASSERT_TRUE(cgs_chars(z) == src + 3);
        ASSERT_TRUE(cgs_equal(z, "=value"));
    }

    TEST("cgs_advance: ZStrView walk by 0 returns an empty section");
    {
        CGS_ZStrView z = cgs_zstrv("abc");
        CGS_StrView skipped = cgs_advance(&z, 0);
        ASSERT_EQ(skipped.len, 0);
        ASSERT_TRUE(cgs_equal(z, "abc"));
    }

    TEST("cgs_advance: ZStrView walk by its length returns the whole old view");
    {
        const char *src = "abc";
        CGS_ZStrView z = cgs_zstrv(src);
        CGS_StrView skipped = cgs_advance(&z, 3);
        ASSERT_TRUE(skipped.chars == src);
        ASSERT_EQ(skipped.len, 3);
        ASSERT_EQ(cgs_len(z), 0);
    }

    TEST("cgs_advance: empty ZStrView by 0");
    {
        CGS_ZStrView z = cgs_zstrv("");
        CGS_StrView skipped = cgs_advance(&z, 0);
        ASSERT_EQ(skipped.len, 0);
        ASSERT_EQ(cgs_len(z), 0);
        ASSERT_TRUE(cgs_chars(z)[0] == '\0');
    }

    TEST("cgs_advance: consecutive ZStrView advances return adjacent sections");
    {
        const char *src = "abcdef";
        CGS_ZStrView z = cgs_zstrv(src);
        CGS_StrView a = cgs_advance(&z, 1);
        CGS_StrView b = cgs_advance(&z, 2);
        ASSERT_TRUE(cgs_equal(a, "a"));
        ASSERT_TRUE(cgs_equal(b, "bc"));
        ASSERT_TRUE(b.chars == src + 1);
        ASSERT_TRUE(cgs_equal(z, "def"));
    }

    TEST("cgs_advance: ZStrView walk does not modify the characters");
    {
        char arr[8] = "abc";
        CGS_ZStrView z = cgs_zstrv(arr);
        cgs_advance(&z, 2);
        ASSERT_TRUE(strcmp(arr, "abc") == 0);
    }

    FOR_EACH_ZSTR("cgs_advance: ZStrView of every zstr_t type", "hello",
        CGS_ZStrView z = cgs_zstrv(s);
        CGS_StrView skipped = cgs_advance(&z, 2);
        ASSERT_TRUE(cgs_equal(skipped, "he"));
        ASSERT_TRUE(skipped.chars == cgs_chars(s));
        ASSERT_TRUE(strcmp(cgs_chars(z), "llo") == 0);
        ASSERT_EQ(cgs_len(z), 3);
        ASSERT_TRUE(cgs_chars(z) == cgs_chars(s) + 2));
}
