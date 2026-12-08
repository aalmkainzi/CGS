#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_join
// ============================================================================

void test_join() {
    
    TEST("cgs_join: empty array");;;
    {
        CGS_StrViewArray arr = {NULL, 0, 0};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        ASSERT_TRUE(dst.len == 0); // Should be empty string
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: single element");;;
    {
        char s1[] = "lonely";
        CGS_StrView views[] = { cgs_strv(s1, 0, 6) };
        CGS_StrViewArray arr = {views, 1, 1};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        // Should NOT have a trailing delimiter: "lonely", not "lonely,"
        ASSERT_TRUE(cgs_equal(&dst, "lonely"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: elements are empty strings");;;
    {
        char empty[] = "";
        CGS_StrView views[] = { cgs_strv(empty, 0, 0), cgs_strv(empty, 0, 0) };
        CGS_StrViewArray arr = {views, 2, 2};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        // Should result in exactly the delimiter: ","
        ASSERT_TRUE(cgs_equal(&dst, ","));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: empty delimiter");;;
    {
        char s1[] = "a", s2[] = "b";
        CGS_StrView views[] = { cgs_strv(s1, 0, 1), cgs_strv(s2, 0, 1) };
        CGS_StrViewArray arr = {views, 2, 2};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, "");
        // Should just concatenate: "ab"
        ASSERT_TRUE(cgs_equal(&dst, "ab"));
        cgs_dstr_deinit(&dst);
    }
    
    // old
    TEST("cgs_join: empty array");;;
    {
        CGS_StrViewArray arr = {NULL, 0, 0};
        CGS_DStr dst = cgs_dstr_init(10);
        CGS_Error err = cgs_join(&dst, arr, ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dst), 0);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: single element");;;
    {
        char s1[] = "only";
        CGS_StrView views[] = {cgs_strv(s1, 0, 4)};
        CGS_StrViewArray arr = {views, 1, 1};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        ASSERT_TRUE(cgs_equal(&dst, "only"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: empty delimiter");;;
    {
        char s1[] = "a", s2[] = "b", s3[] = "c";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 1),
            cgs_strv(s2, 0, 1),
            cgs_strv(s3, 0, 1)
        };
        CGS_StrViewArray arr = {views, 3, 3};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, "");
        ASSERT_TRUE(cgs_equal(&dst, "abc"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: multi-char delimiter");;;
    {
        char s1[] = "a", s2[] = "b";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 1),
            cgs_strv(s2, 0, 1)
        };
        CGS_StrViewArray arr = {views, 2, 2};
        CGS_DStr dst = cgs_dstr_init(20);
        cgs_join(&dst, arr, "::");
        ASSERT_TRUE(cgs_equal(&dst, "a::b"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: with empty strings");;;
    {
        char s1[] = "", s2[] = "mid", s3[] = "";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 0),
            cgs_strv(s2, 0, 3),
            cgs_strv(s3, 0, 0)
        };
        CGS_StrViewArray arr = {views, 3, 3};
        CGS_DStr dst = cgs_dstr_init(20);
        cgs_join(&dst, arr, ",");
        ASSERT_TRUE(cgs_equal(&dst, ",mid,"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: buffer too small");;;
    {
        char s1[] = "long", s2[] = "strings";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 4),
            cgs_strv(s2, 0, 7)
        };
        CGS_StrViewArray arr = {views, 2, 2};
        char backing[5];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 5);
        cgs_clear(&sb); // Initialize to empty
        CGS_Error err = cgs_join(&sb, arr, ",");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
}
