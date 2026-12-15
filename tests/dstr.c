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

    TEST("cgs_dstr_init: capacity 0 has NULL chars, length 0 and capacity 0");
    {
        CGS_DStr dstr = cgs_dstr_init(0);
        ASSERT_NULL(dstr.chars);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_EQ(cgs_cap(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_init: nonzero capacity gives at least that much room, null-terminated");
    {
        CGS_DStr dstr = cgs_dstr_init(16);
        ASSERT_NOT_NULL(dstr.chars);
        ASSERT_TRUE(cgs_cap(&dstr) >= 16);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_TRUE(dstr.chars && dstr.chars[0] == '\0');
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_init_from: copies src and is null-terminated");
    {
        CGS_DStr dstr = cgs_dstr_init_from(cgs_strv("abcdef", 1, 4));
        ASSERT_TRUE(cgs_equal(&dstr, "bcd"));
        ASSERT_EQ(cgs_len(&dstr), 3);
        ASSERT_TRUE(dstr.chars[3] == '\0');
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_ensure_cap: on a capacity 0 DStr makes chars non-NULL and null-terminated");
    {
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 8);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_NOT_NULL(dstr.chars);
        ASSERT_TRUE(cgs_cap(&dstr) >= 8);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_TRUE(dstr.chars && dstr.chars[0] == '\0');
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_ensure_cap: grows to at least cap and keeps contents");
    {
        CGS_DStr dstr = cgs_dstr_init_from("keep");
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 1000);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_cap(&dstr) >= 1000);
        ASSERT_TRUE(cgs_equal(&dstr, "keep"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_ensure_cap: already large enough does not shrink");
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        unsigned int before = cgs_cap(&dstr);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 10);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_cap(&dstr), before);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_shrink_to_fit: capacity becomes the minimum for the contents");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        cgs_dstr_ensure_cap(&dstr, 500);
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_cap(&dstr), 4);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_shrink_to_fit: length 0 with capacity");
    {
        CGS_DStr dstr = cgs_dstr_init(64);
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_TRUE(cgs_cap(&dstr) <= 1);
        cgs_append(&dstr, "usable after shrinking");
        ASSERT_TRUE(cgs_equal(&dstr, "usable after shrinking"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_shrink_to_fit: on a capacity 0 DStr");
    {
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_deinit: releases all memory through the allocator");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr dstr = cgs_dstr_init_from("abc", &ta.base);
        cgs_append(&dstr, " and a good deal more text to force a reallocation");
        cgs_dstr_deinit(&dstr);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_dstr_deinit: on a capacity 0 DStr frees nothing");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr dstr = cgs_dstr_init(0, &ta.base);
        cgs_dstr_deinit(&dstr);
        ASSERT_EQ(ta.deallocs, 0);
    }
}
