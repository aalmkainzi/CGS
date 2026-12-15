#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_copy
// ============================================================================

void test_copy() {
    TEST("cgs_copy: empty to empty");;;
    {
        char dst[10] = "";
        char src[] = "";
        CGS_Error err = cgs_copy(dst, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(dst), 0);
    }
    
    TEST("cgs_copy: to buffer exactly sized");;;
    {
        char dst[5];
        char src[] = "test";
        CGS_Error err = cgs_copy(dst, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "test"));
    }
    
    TEST("cgs_copy: to buffer one too small");;;
    {
        char dst[4];
        char src[] = "test";
        CGS_Error err = cgs_copy(dst, src);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_copy: to CGS_StrBuf at capacity");;;
    {
        char backing[5];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 5);
        char src[] = "test";
        CGS_Error err = cgs_copy(&sb, src);
        ASSERT_EQ(err.ec, CGS_OK);
    }
    
    TEST("cgs_copy: overlapping buffers (aliasing)");;;
    {
        char buf[10] = "test";
        // Copying to itself should fail or handle gracefully
        CGS_Error err = cgs_copy(buf, buf);
        // Might return CGS_ALIASING_ERROR
        ASSERT_TRUE(err.ec == CGS_ALIASING_ERROR || err.ec == CGS_OK);
    }
    
    TEST("cgs_copy: to CGS_DStr with insufficient capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(2);
        char src[] = "this is a long string";
        CGS_Error err = cgs_copy(&dstr, src);
        // Should either reallocate or fail
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_DST_TOO_SMALL || err.ec == CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_copy: from CGS_DStr to char array");;;
    {
        CGS_DStr src = cgs_dstr_init_from("source");
        char dst[20];
        CGS_Error err = cgs_copy(dst, &src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "source"));
        cgs_dstr_deinit(&src);
    }
}
