#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_replace_first
// ============================================================================

void test_replace_first() {
    TEST("cgs_replace_first: no occurrence");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello");
        CGS_Error err = cgs_replace_first(&dstr, "xyz", "abc");
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_first: empty string target");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        // Replacing the first "" is defined in many libs as an injection at start
        cgs_replace_first(&s, "", "!");
        ASSERT_TRUE(cgs_equal(&s, "!abc"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: match at end of string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("path/to/file");
        cgs_replace_first(&s, "file", "dir");
        ASSERT_TRUE(cgs_equal(&s, "path/to/dir"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: multiple occurrences");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test test test");
        CGS_Error err = cgs_replace_first(&dstr, "test", "word");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "word test test"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_first: at end of string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("abcdef");
        CGS_Error err = cgs_replace_first(&dstr, "def", "xyz");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcxyz"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_first: only first occurrence");;;
    {
        CGS_DStr s = cgs_dstr_init_from("ababab");
        CGS_Error err = cgs_replace_first(&s, "ab", "X");
        ASSERT_TRUE(cgs_equal(&s, "Xabab") && err.ec == CGS_OK);
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: target at the very end");;;
    {
        CGS_DStr s = cgs_dstr_init_from("hello world");
        CGS_Error err = cgs_replace_first(&s, "world", "C");
        ASSERT_TRUE(cgs_equal(&s, "hello C"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: target is the whole string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("match");
        cgs_replace_first(&s, "match", "replaced");
        ASSERT_TRUE(cgs_equal(&s, "replaced"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: error when not found");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_replace_first(&s, "z", "x");
        // Some libs return OK with 0 changes, but CGS_NOT_FOUND is safer for a "First" API
        ASSERT_TRUE(err.ec == CGS_NOT_FOUND);
        cgs_dstr_deinit(&s);
    }
}
