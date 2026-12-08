#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_starts_with / cgs_ends_with
// ============================================================================

void test_starts_with_ends_with() {
    TEST("cgs_starts_with: empty prefix");;;
    {
        char hay[] = "test";
        char prefix[] = "";
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: prefix equals string");;;
    {
        char hay[] = "exact";
        char prefix[] = "exact";
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: prefix longer than string");;;
    {
        char hay[] = "ab";
        char prefix[] = "abcdef";
        ASSERT_FALSE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_starts_with: both empty");;;
    {
        char hay[] = "";
        char prefix[] = "";
        ASSERT_TRUE(cgs_starts_with(hay, prefix));
    }
    
    TEST("cgs_ends_with: empty suffix");;;
    {
        char hay[] = "test";
        char suffix[] = "";
        ASSERT_TRUE(cgs_ends_with(hay, suffix));
    }
    
    TEST("cgs_ends_with: suffix equals string");;;
    {
        char hay[] = "exact";
        char suffix[] = "exact";
        ASSERT_TRUE(cgs_ends_with(hay, suffix));
    }
    
    TEST("cgs_ends_with: suffix longer than string");;;
    {
        char hay[] = "ab";
        char suffix[] = "zabcdef";
        ASSERT_FALSE(cgs_ends_with(hay, suffix));
    }
    
    TEST("cgs_ends_with: single character suffix");;;
    {
        char hay[] = "test";
        char suffix[] = "t";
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
}
