#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_del
// ============================================================================

void test_del() {
    TEST("cgs_del: delete entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 0, 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: delete nothing (from == to)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 2, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "test"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: delete first character");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 0, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "est"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: on empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_del(&dstr, 0, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }

    FOR_EACH_MUTSTR("cgs_del: every mutstr_t type", "hello",
        ASSERT_EQ(cgs_del(dst, 1, 3).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "hlo"));
        ASSERT_EQ(cgs_chars(dst)[3], '\0'));

    FOR_EACH_MUTSTR("cgs_del: every mutstr_t type, errors", "hello",
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_del(dst, 0, 6).ec, CGS_INDEX_OUT_OF_BOUNDS));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_del(dst, 6, 6).ec, CGS_INDEX_OUT_OF_BOUNDS));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_del(dst, 3, 2).ec, CGS_BAD_RANGE)));

    TEST("cgs_del: begin out of bounds, with end out of bounds and in bounds");
    {
        char a[16] = "hello";
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_del(a, 6, 7).ec, CGS_INDEX_OUT_OF_BOUNDS));
        /* both errors apply here, and the doc doesn't say which one wins */
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_del(a, 6, 3));
        ASSERT_TRUE(err.ec == CGS_INDEX_OUT_OF_BOUNDS || err.ec == CGS_BAD_RANGE);
    }

    TEST("cgs_del: up to the end, and an empty range at the end");
    {
        char a[16] = "hello";
        ASSERT_EQ(cgs_del(a, 5, 5).ec, CGS_OK);
        ASSERT_STR_EQ(a, "hello");
        ASSERT_EQ(cgs_del(a, 2, 5).ec, CGS_OK);
        ASSERT_STR_EQ(a, "he");
    }

    TEST("cgs_del: needs no allocation");
    {
        TestAllocator ta = make_test_allocator(1);
        CGS_DStr d = cgs_dstr_init_from("hello", &ta.base);
        ASSERT_EQ(cgs_del(&d, 0, 4).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "o");
        cgs_dstr_deinit(&d);
    }
}
