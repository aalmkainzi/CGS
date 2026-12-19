#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_starts_with / cgs_ends_with
// ============================================================================

void test_starts_with_ends_with() {
    TEST("cgs_starts_with: prefix equals string");;;
    {
        char hay[] = "exact";
        char prefix[] = "exact";
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: both empty");;;
    {
        char hay[] = "";
        char prefix[] = "";
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_ends_with: suffix equals string");;;
    {
        char hay[] = "exact";
        char suffix[] = "exact";
        ASSERT_TRUE(cgs_ends_with(hay, suffix));
    }
    
    TEST("cgs_starts_with: case sensitive");;;
    {
        char hay[] = "Test";
        char prefix[] = "test";
        ASSERT_FALSE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: NULL hay");;;
    {
        CGS_StrView hay = {0};
        CGS_StrView prefix = cgs_strv("hello");
        ASSERT_FALSE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: NULL needle");;;
    {
        CGS_StrView hay = cgs_strv("hello");
        CGS_StrView prefix = {0};
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: NULL both");;;
    {
        CGS_StrView hay = {0};
        CGS_StrView prefix = {0};
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }

    FOR_EACH_ANYSTR("cgs_starts_with: every anystr_t type as src", "hello",
        ASSERT_TRUE(cgs_starts_with(s, "he"));
        ASSERT_TRUE(cgs_starts_with(s, ""));
        ASSERT_FALSE(cgs_starts_with(s, "el"));
        ASSERT_FALSE(cgs_starts_with(s, "hello!"));
        ASSERT_TRUE(cgs_starts_with(s, 'h'));
        ASSERT_FALSE(cgs_starts_with(s, 'o')));

    FOR_EACH_ANYSTR("cgs_ends_with: every anystr_t type as src", "hello",
        ASSERT_TRUE(cgs_ends_with(s, "lo"));
        ASSERT_TRUE(cgs_ends_with(s, ""));
        ASSERT_FALSE(cgs_ends_with(s, "ll"));
        ASSERT_FALSE(cgs_ends_with(s, "!hello"));
        ASSERT_TRUE(cgs_ends_with(s, 'o'));
        ASSERT_FALSE(cgs_ends_with(s, 'h')));

    FOR_EACH_ANYSTR("cgs_starts_with, cgs_ends_with: every anystr_t type as the second argument", "ab",
        ASSERT_TRUE(cgs_starts_with("ab--", s));
        ASSERT_FALSE(cgs_starts_with("--ab", s));
        ASSERT_TRUE(cgs_ends_with("--ab", s));
        ASSERT_FALSE(cgs_ends_with("ab--", s)));

    TEST("cgs_starts_with, cgs_ends_with: char overload");
    {
        char c = 'x';
        ASSERT_TRUE(cgs_starts_with("x", c));
        ASSERT_TRUE(cgs_ends_with("x", c));
        ASSERT_FALSE(cgs_starts_with("X", c));
        ASSERT_FALSE(cgs_ends_with("X", c));
        ASSERT_FALSE(cgs_starts_with("", c));
        ASSERT_FALSE(cgs_ends_with("", c));
        ASSERT_TRUE(cgs_starts_with("\xff-", '\xff'));
        ASSERT_TRUE(cgs_ends_with("-\xff", '\xff'));
    }

    TEST("cgs_ends_with: case sensitive");
    {
        ASSERT_FALSE(cgs_ends_with("hello", "LO"));
    }

    TEST("cgs_ends_with: uses the end of a view");
    {
        CGS_StrView v = cgs_strv("hello world", 0, 5);
        ASSERT_TRUE(cgs_ends_with(v, "lo"));
        ASSERT_TRUE(cgs_ends_with(v, 'o'));
        ASSERT_FALSE(cgs_ends_with(v, "world"));
        ASSERT_FALSE(cgs_ends_with(v, 'd'));
    }
}
