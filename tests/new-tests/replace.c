#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_replace
// ============================================================================

void test_replace() {
    TEST("cgs_replace: target not found");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello world");
        auto res = cgs_replace(&dstr, "xyz", "abc");
        ASSERT_EQ(res.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(res.val, 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: empty target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        auto res = cgs_replace(&dstr, "", "x");
        // Replacing empty string is likely an error or no-op
        ASSERT_TRUE(res.err.ec == CGS_OK || res.err.ec == CGS_NOT_FOUND);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replace with empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello world");
        auto res = cgs_replace(&dstr, "o", "");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hell wrld"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replacement longer than target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hi hi hi");
        auto res = cgs_replace(&dstr, "hi", "hello");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hello hello hello"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replacement shorter than target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello hello");
        auto res = cgs_replace(&dstr, "hello", "hi");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hi hi"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: overlapping matches");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("aaa");
        auto res = cgs_replace(&dstr, "aa", "b");
        // Should replace non-overlapping: "aaa" -> "ba" (1 replacement)
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(res.val == 1);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: target equals entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("exact");
        auto res = cgs_replace(&dstr, "exact", "replaced");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "replaced"));
        ASSERT_EQ(res.val, 1);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: on CGS_StrBuf with insufficient space");;;
    {
        char backing[10] = "hi hi"; // "hello hi"
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        auto res = cgs_replace(&sb, "hi", "hello");
        // println("hi hi", " became :: ", sb);
        ASSERT_EQ(res.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(res.val, 1);
    }
    
    TEST("cgs_replace: many occurrences");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        for (int i = 0; i < 50; i++) {
            cgs_append(&dstr, "x ");
        }
        auto res = cgs_replace(&dstr, "x", "y");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_EQ(res.val, 50);
        cgs_dstr_deinit(&dstr);
    }
}
