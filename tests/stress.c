#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Stress Tests
// ============================================================================

void test_stress() {
    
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
