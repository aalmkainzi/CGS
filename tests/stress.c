#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Stress Tests
// ============================================================================

void test_stress() {
    TEST("cgs_replace: fixed buffer overflow check");;;
    {
        char buf[10] = "apple"; // capacity 10
        // Result would be "appleapple", length 10 + 1 for null = 11.
        // This should return CGS_DST_TOO_SMALL
        auto res = cgs_replace(buf, "apple", "appleapple");
        ASSERT_TRUE(res.err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_replace_range: invalid indices");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        // Start > End
        CGS_Error err1 = cgs_replace_range(&s, 2, 1, "x");
        ASSERT_TRUE(err1.ec == CGS_BAD_RANGE);
        
        // Start out of bounds
        CGS_Error err2 = cgs_replace_range(&s, 5, 6, "x");
        ASSERT_TRUE(err2.ec == CGS_INDEX_OUT_OF_BOUNDS);
        
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: fixed buffer overflow check");;;
    {
        char buf[10] = "apple"; // capacity 10
        // Result would be "appleapple", length 10 + 1 for null = 11.
        // This should return CGS_DST_TOO_SMALL
        auto res = cgs_replace(buf, "apple", "appleapple");
        ASSERT_TRUE(res.err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_replace_range: invalid indices");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        // Start > End
        CGS_Error err1 = cgs_replace_range(&s, 2, 1, "x");
        ASSERT_TRUE(err1.ec == CGS_BAD_RANGE);
        
        // Start out of bounds
        CGS_Error err2 = cgs_replace_range(&s, 5, 6, "x");
        ASSERT_TRUE(err2.ec == CGS_INDEX_OUT_OF_BOUNDS);
        
        cgs_dstr_deinit(&s);
    }
    
    TEST("stress: many allocations and deallocations");;;
    {
        for (int i = 0; i < 100; i++) {
            CGS_DStr dstr = cgs_dstr_init(i * 10);
            for (int j = 0; j < i; j++) {
                cgs_append(&dstr, "x");
            }
            cgs_dstr_deinit(&dstr);
        }
        ASSERT_TRUE(1);
    }
    
    TEST("stress: alternating growth and shrinkage");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        for (int i = 0; i < 50; i++) {
            for (int j = 0; j < 100; j++) {
                cgs_putc(&dstr, 'x');
            }
            char x[101];
            memset(x, 'x', sizeof(x));
            x[sizeof(x) - 1] = 0;
            assert(cgs_equal(dstr, x));
            cgs_clear(&dstr);
        }
        cgs_dstr_deinit(&dstr);
        ASSERT_TRUE(1);
    }
    
    TEST("stress: very deep nesting of operations");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000);
        cgs_append(&dstr, "start");
        for (int i = 0; i < 100; i++) {
            cgs_replace(&dstr, "start", "middle");
            cgs_replace(&dstr, "middle", "end");
            cgs_replace(&dstr, "end", "start");
        }
        ASSERT_TRUE(cgs_equal(&dstr, "start"));
        cgs_dstr_deinit(&dstr);
    }
}
