#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_equal
// ============================================================================

void test_equal() {
    TEST("cgs_equal: both empty");;;
    {
        char a[] = "";
        char b[] = "";
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_equal: one empty, one not");;;
    {
        char a[] = "";
        char b[] = "test";
        ASSERT_FALSE(cgs_equal(a, b));
        ASSERT_FALSE(cgs_equal(b, a));
    }
    
    TEST("cgs_equal: same pointer");;;
    {
        char a[] = "test";
        ASSERT_TRUE(cgs_equal(a, a));
    }
    
    TEST("cgs_equal: different types with same content");;;
    {
        char cstr[] = "hello";
        CGS_DStr dstr = cgs_dstr_init_from(cstr);
        ASSERT_TRUE(cgs_equal(cstr, &dstr));
        ASSERT_TRUE(cgs_equal(&dstr, cstr));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_equal: strings differing only in last char");;;
    {
        char a[] = "test1";
        char b[] = "test2";
        ASSERT_FALSE(cgs_equal(a, b));
    }
    
    TEST("cgs_equal: strings with embedded nulls");;;
    {
        char a[5] = {'a', 'b', '\0', 'c', 'd'};
        char b[5] = {'a', 'b', '\0', 'x', 'y'};
        // Should be equal up to first null
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_equal: very long identical strings");;;
    {
        CGS_DStr a = cgs_dstr_init(5000);
        CGS_DStr b = cgs_dstr_init(5000);
        for (int i = 0; i < 4999; i++) {
            cgs_putc(&a, 'x');
            cgs_putc(&b, 'x');
        }
        ASSERT_TRUE(cgs_equal(&a, &b));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
    }
}
