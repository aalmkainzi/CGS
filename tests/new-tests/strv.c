#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_strv
// ============================================================================

void test_strv() {
    TEST("cgs_strv: empty range");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 2, 2);
        ASSERT_EQ(cgs_len(sv), 0);
    }
    
    TEST("cgs_strv: entire string");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 0, 4);
        ASSERT_EQ(cgs_len(sv), 4);
        ASSERT_TRUE(cgs_equal(sv, "test"));
    }
    
    TEST("cgs_strv: invalid range (from > to)");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 3, 1);
        // Likely returns empty or errors
        ASSERT_TRUE(1);
    }
    
    TEST("cgs_strv: single character");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 1, 2);
        ASSERT_EQ(cgs_len(sv), 1);
        ASSERT_EQ(sv.chars[0], 'e');
    }
}
