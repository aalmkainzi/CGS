#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for CGS_DStr functions
// ============================================================================

void test_dstr() {
    TEST("cgs_dstr_init: zero capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(0);
        ASSERT_EQ(cgs_len(&dstr), 0);
        // Should still be usable
        CGS_Error err = cgs_append(&dstr, "test");
        ASSERT_TRUE(err.ec == CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_init: very large capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000000);
        ASSERT_TRUE(cgs_cap(&dstr) >= 1000000 || cgs_cap(&dstr) == 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_init_from: empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_shrink_to_fit: already minimal");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_cap(&dstr) >= cgs_len(&dstr));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_shrink_to_fit: after deletions");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000);
        cgs_append(&dstr, "small");
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_ensure_cap: already sufficient");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 50);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_ensure_cap: needs growth");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 100);
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_ALLOC_ERROR);
        if (err.ec == CGS_OK) {
            ASSERT_TRUE(cgs_cap(&dstr) >= 100);
        }
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_ensure_cap: zero requested");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_find: null checks");;;
    {
        CGS_DStr dstr = cgs_dstr_init();
        ASSERT_TRUE(dstr.chars == NULL);
        auto r = cgs_find(dstr, "");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
        ASSERT_TRUE(cgs_find(dstr, "something").err.ec == CGS_NOT_FOUND);
        ASSERT_TRUE(cgs_equal(dstr, ""));
        ASSERT_TRUE(cgs_starts_with(dstr, ""));
        ASSERT_TRUE(cgs_ends_with(dstr, ""));
        
        ASSERT_FALSE(cgs_starts_with(dstr, "something"));
        
        CGS_StrBuf sb = {0};
        CGS_Error err = cgs_copy(&sb, "hello");
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
}
