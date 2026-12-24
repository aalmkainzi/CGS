#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for CGS_DStr functions
// ============================================================================

void test_dstr() {
    TEST("cgs_dstr_init: very large capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000000);
        ASSERT_TRUE(dstr.chars == NULL || cgs_cap(&dstr) == 1000000);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_shrink_to_fit: already minimal");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_cap(&dstr), 5);
        ASSERT_STR_EQ(&dstr, "test");
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_init: capacity 0 gives capacity 1, holding just the null terminator");
    {
        CGS_DStr dstr = cgs_dstr_init(0);
        ASSERT_NOT_NULL(dstr.chars);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_EQ(cgs_cap(&dstr), 1);
        ASSERT_TRUE(dstr.chars && dstr.chars[0] == '\0');
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_init: nonzero capacity is exactly that, null terminator included");
    {
        CGS_DStr dstr = cgs_dstr_init(16);
        ASSERT_NOT_NULL(dstr.chars);
        ASSERT_EQ(cgs_cap(&dstr), 16);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_TRUE(dstr.chars && dstr.chars[0] == '\0');
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_ensure_cap: on a DStr from cgs_dstr_init()");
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

    TEST("cgs_dstr_shrink_to_fit: length 0 with capacity");
    {
        CGS_DStr dstr = cgs_dstr_init(64);
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_EQ(cgs_cap(&dstr), 1);
        ASSERT_TRUE(dstr.chars && dstr.chars[0] == '\0');
        cgs_append(&dstr, "usable after shrinking");
        ASSERT_TRUE(cgs_equal(&dstr, "usable after shrinking"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_dstr_shrink_to_fit: on a DStr from cgs_dstr_init() keeps capacity 1");
    {
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        ASSERT_EQ(cgs_cap(&dstr), 1);
        ASSERT_TRUE(dstr.chars && dstr.chars[0] == '\0');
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

    TEST("cgs_dstr_deinit: releases the memory of a DStr from cgs_dstr_init(0)");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr dstr = cgs_dstr_init(0, &ta.base);
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&dstr);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_dstr_init: capacity 0, failed allocation gives NULL chars, length and capacity 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        ASSERT_TRUE(ta.failures >= 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_init: default arguments give capacity 1 and an empty string");
    {
        CGS_DStr s = cgs_dstr_init();
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_EQ(cgs_cap(&s), 1);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dstr_init: failed allocation gives NULL chars, length and capacity 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(32, &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        ASSERT_TRUE(ta.failures >= 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_init_from: failed allocation gives NULL chars, length and capacity 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init_from("hello", &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_init_from: failed allocation of an empty src gives NULL chars");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init_from("", &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dstr_init_from: empty src on success has non-NULL, null-terminated chars");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("", &ta.base);
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_init_from: empty StrView src on success has non-NULL chars");
    {
        CGS_DStr s = cgs_dstr_init_from(cgs_strv("abc", 1, 1));
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dstr_ensure_cap: failed growth returns CGS_ALLOC_ERROR, contents kept");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("keep me", &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_dstr_ensure_cap(&s, 10000);
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ASSERT_TRUE(cgs_equal(&s, "keep me"));
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_ensure_cap: no growth needed succeeds while allocator fails");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(100, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_dstr_ensure_cap(&s, 50);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(ta.failures, 0);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dstr_shrink_to_fit: failed reallocation returns CGS_ALLOC_ERROR, contents kept");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("abc", &ta.base);
        cgs_dstr_ensure_cap(&s, 1000);
        ta.fail_after = 0;
        CGS_Error err = cgs_dstr_shrink_to_fit(&s);
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ASSERT_TRUE(cgs_equal(&s, "abc"));
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("recovery: DStr is usable after an allocation failure once the allocator recovers");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("ab", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error e1 = cgs_append(&s, "0123456789012345678901234567890123456789");
        ta.fail_after = -1;
        CGS_Error e2 = cgs_copy(&s, "recovered");
        CGS_Error e3 = cgs_append(&s, " and grown well past its old capacity");
        ASSERT_EQ(e1.ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "recovered and grown well past its old capacity"));
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_EQ(ta.live_bytes, 0);
    }

    TEST("recovery: failing after one allocation, growth fails but first data is kept");
    {
        TestAllocator ta = make_test_allocator(1);
        CGS_DStr s = cgs_dstr_init_from("first", &ta.base);
        ASSERT_TRUE(cgs_equal(&s, "first"));
        cgs_dstr_shrink_to_fit(&s); /* may fail: allocator is now exhausted */
        ASSERT_TRUE(cgs_equal(&s, "first"));
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    FOR_EACH_ANYSTR("cgs_dstr_init_from: every anystr_t type", "hello",
        CGS_DStr d = cgs_dstr_init_from(s);
        ASSERT_TRUE(cgs_equal(&d, "hello"));
        ASSERT_TRUE(d.chars != cgs_strv(s).chars);
        ASSERT_EQ(cgs_chars(&d)[5], '\0');
        cgs_dstr_deinit(&d));

    TEST("cgs_dstr_shrink_to_fit: contents are unchanged, capacity is their length + 1");
    {
        CGS_DStr d = cgs_dstr_init_from("hello world");
        cgs_dstr_ensure_cap(&d, 500);
        cgs_del(&d, 5, 11);
        ASSERT_EQ(cgs_dstr_shrink_to_fit(&d).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello");
        ASSERT_EQ(cgs_cap(&d), 6);
        ASSERT_EQ(cgs_chars(&d)[5], '\0');
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_dstr_ensure_cap: does nothing if the capacity is already large enough");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("hello", &ta.base);
        unsigned int cap = d.cap;
        char *chars = d.chars;
        int calls = ta.allocs + ta.reallocs;
        ASSERT_EQ(cgs_dstr_ensure_cap(&d, 0).ec, CGS_OK);
        ASSERT_EQ(cgs_dstr_ensure_cap(&d, cap).ec, CGS_OK);
        ASSERT_EQ(d.cap, cap);
        ASSERT_TRUE(d.chars == chars);
        ASSERT_EQ(ta.allocs + ta.reallocs, calls);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_dstr_init_from: capacity is the length of src + 1");
    {
        CGS_DStr a = cgs_dstr_init_from("hello");
        CGS_DStr b = cgs_dstr_init_from("");
        CGS_DStr c = cgs_dstr_init_from(cgs_strv("abcdef", 1, 4));
        ASSERT_EQ(cgs_cap(&a), 6);
        ASSERT_EQ(cgs_cap(&b), 1);
        ASSERT_EQ(cgs_cap(&c), 4);
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
        cgs_dstr_deinit(&c);
    }

    TEST("CGS_DStr: only reallocated when a write needs more capacity");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(16, &ta.base);
        char *chars = d.chars;
        // temporary allocations aren't documented either way, so only the string's own
        // memory is checked: same pointer, same capacity, no reallocation
        int reallocs = ta.reallocs;
        ASSERT_EQ(cgs_append(&d, "0123456789").ec, CGS_OK);
        ASSERT_EQ(cgs_append(&d, "abcde").ec, CGS_OK);
        ASSERT_EQ(cgs_replace(&d, "0", "").err.ec, CGS_OK);
        ASSERT_EQ(cgs_insert(&d, "0", 0).ec, CGS_OK);
        ASSERT_EQ(cgs_copy(&d, "short").ec, CGS_OK);
        ASSERT_EQ(cgs_clear(&d).ec, CGS_OK);
        ASSERT_EQ(cgs_sprintf(&d, "%[]%[]", "0123456", 89012345).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "012345689012345");
        ASSERT_TRUE(d.chars == chars);
        ASSERT_EQ(cgs_cap(&d), 16);
        ASSERT_EQ(ta.reallocs, reallocs);
        ASSERT_EQ(cgs_append(&d, "x").ec, CGS_OK);
        ASSERT_TRUE(cgs_cap(&d) >= 17);
        ASSERT_STR_EQ(&d, "012345689012345x");
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("CGS_DStr: modifications that leave a DStr whose creation failed empty succeed and leave it empty");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        ASSERT_NULL(d.chars);
        ta.fail_after = -1;
        /* each may or may not allocate a null terminator */
#define EMPTY_OR_NULL() ASSERT_TRUE(d.len == 0 && (d.chars == NULL || d.chars[0] == '\0'))
        ASSERT_EQ(cgs_clear(&d).ec, CGS_OK);
        EMPTY_OR_NULL();
        ASSERT_EQ(cgs_del(&d, 0, 0).ec, CGS_OK);
        EMPTY_OR_NULL();
        ASSERT_EQ(cgs_trim(&d).ec, CGS_OK);
        EMPTY_OR_NULL();
        ASSERT_EQ(cgs_tolower(&d).ec, CGS_OK);
        EMPTY_OR_NULL();
        ASSERT_EQ(cgs_toupper(&d).ec, CGS_OK);
        EMPTY_OR_NULL();
#undef EMPTY_OR_NULL
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("CGS_DStr: a successful write makes a DStr whose creation failed usable");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr a = cgs_dstr_init(16, &ta.base);
        CGS_DStr b = cgs_dstr_init_from("old", &ta.base);
        CGS_DStr c = cgs_dup("old", &ta.base);
        CGS_DStr e = cgs_asprintf(&ta.base, "old");
        ASSERT_TRUE(!a.chars && !b.chars && !c.chars && !e.chars);
        ta.fail_after = -1;
        ASSERT_EQ(cgs_append(&a, "now it works").ec, CGS_OK);
        ASSERT_EQ(cgs_copy(&b, "copied").ec, CGS_OK);
        ASSERT_EQ(cgs_putc(&c, 'c').ec, CGS_OK);
        ASSERT_EQ(cgs_sprintf(&e, "%[]", 42).ec, CGS_OK);
        ASSERT_STR_EQ(&a, "now it works");
        ASSERT_STR_EQ(&b, "copied");
        ASSERT_STR_EQ(&c, "c");
        ASSERT_STR_EQ(&e, "42");
        ASSERT_EQ(cgs_append(&a, " and keeps working").ec, CGS_OK);
        ASSERT_STR_EQ(&a, "now it works and keeps working");
        ASSERT_TRUE(cgs_cap(&a) > cgs_len(&a));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
        cgs_dstr_deinit(&c);
        cgs_dstr_deinit(&e);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("CGS_DStr: a write to a DStr whose creation failed returns CGS_ALLOC_ERROR if allocation fails again");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr d = cgs_dstr_init_from("old", &ta.base);
        ASSERT_EQ(cgs_append(&d, "x").ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_putc(&d, 'x').ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_sprintf(&d, "%[]", 1).ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        ASSERT_EQ(cgs_append(&d, "ok").ec, CGS_OK);
        ASSERT_STR_EQ(&d, "ok");
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }
}
