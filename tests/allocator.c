#include "test_common.h"
#include <threads.h>

// ============================================================================
// cgs_get_default_allocator, cgs_alloc, cgs_dealloc, cgs_realloc,
// cgs_alloc_bytes, cgs_dealloc_bytes, cgs_realloc_bytes
// ============================================================================

typedef struct Big { double d[4]; } Big;

static int get_default_allocator_in_thread(void *out) {
    *(CGS_Allocator **)out = cgs_get_default_allocator();
    return 0;
}

void test_allocator() {
    TEST("cgs_get_default_allocator: is not NULL");
    {
        ASSERT_NOT_NULL(cgs_get_default_allocator());
    }

    TEST("cgs_get_default_allocator: returns the same pointer on every call");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocator *b = cgs_get_default_allocator();
        ASSERT_TRUE(a == b);
    }

    TEST("cgs_get_default_allocator: each thread has its own default allocator");
    {
        CGS_Allocator *here = cgs_get_default_allocator();
        CGS_Allocator *there = NULL;
        thrd_t t;
        ASSERT_TRUE(thrd_create(&t, get_default_allocator_in_thread, &there) == thrd_success);
        ASSERT_TRUE(thrd_join(t, NULL) == thrd_success);
        ASSERT_NOT_NULL(there);
        ASSERT_TRUE(there != here);
    }

    TEST("cgs_get_default_allocator: has all three callbacks");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        ASSERT_NOT_NULL(a->alloc);
        ASSERT_NOT_NULL(a->dealloc);
        ASSERT_NOT_NULL(a->realloc);
    }

    TEST("cgs_alloc: default allocator gives usable memory of sizeof(T) * n bytes");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocation m = cgs_alloc(a, int, 10);
        ASSERT_NOT_NULL(m.ptr);
        ASSERT_TRUE(m.n >= sizeof(int) * 10);
        int *ints = m.ptr;
        for (int i = 0; i < 10; i++) ints[i] = i * i;
        ASSERT_EQ(ints[9], 81);
        cgs_dealloc(a, m.ptr, int, 10);
    }

    TEST("cgs_alloc: default allocator respects alignof(T)");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocation m = cgs_alloc(a, Big, 3);
        ASSERT_NOT_NULL(m.ptr);
        ASSERT_TRUE(m.n >= sizeof(Big) * 3);
        ASSERT_EQ((uintptr_t)m.ptr % alignof(Big), 0);
        cgs_dealloc(a, m.ptr, Big, 3);
    }

    TEST("cgs_alloc: passes sizeof(T) * n and alignof(T) to the callback");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc(&ta.base, Big, 5);
        ASSERT_NOT_NULL(m.ptr);
        ASSERT_TRUE(ta.last_size == sizeof(Big) * 5);
        ASSERT_TRUE(ta.last_alignment == alignof(Big));
        ASSERT_EQ(ta.allocs, 1);
        cgs_dealloc(&ta.base, m.ptr, Big, 5);
    }

    TEST("cgs_alloc: char sized allocation passes alignment 1");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc(&ta.base, char, 7);
        ASSERT_TRUE(ta.last_size == 7);
        ASSERT_TRUE(ta.last_alignment == 1);
        cgs_dealloc(&ta.base, m.ptr, char, 7);
    }

    TEST("cgs_alloc: returns the Allocation the callback returned, including failure");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_Allocation m = cgs_alloc(&ta.base, int, 4);
        ASSERT_NULL(m.ptr);
        ASSERT_TRUE(m.n == 0);
        ASSERT_EQ(ta.failures, 1);
    }

    TEST("cgs_dealloc: passes the pointer and sizeof(T) * n to the callback");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc(&ta.base, Big, 2);
        cgs_dealloc(&ta.base, m.ptr, Big, 2);
        ASSERT_TRUE(ta.last_ptr == m.ptr);
        ASSERT_TRUE(ta.last_size == sizeof(Big) * 2);
        ASSERT_EQ(ta.deallocs, 1);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_realloc: default allocator keeps the contents when growing");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocation m = cgs_alloc(a, int, 4);
        int *ints = m.ptr;
        for (int i = 0; i < 4; i++) ints[i] = 100 + i;
        CGS_Allocation r = cgs_realloc(a, m.ptr, int, 4, 1000);
        ASSERT_NOT_NULL(r.ptr);
        ASSERT_TRUE(r.n >= sizeof(int) * 1000);
        ints = r.ptr;
        ASSERT_EQ(ints[0], 100);
        ASSERT_EQ(ints[3], 103);
        ints[999] = 7;
        cgs_dealloc(a, r.ptr, int, 1000);
    }

    TEST("cgs_realloc: default allocator keeps the contents when shrinking");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocation m = cgs_alloc(a, char, 100);
        memcpy(m.ptr, "abcdef", 6);
        CGS_Allocation r = cgs_realloc(a, m.ptr, char, 100, 3);
        ASSERT_NOT_NULL(r.ptr);
        ASSERT_TRUE(memcmp(r.ptr, "abc", 3) == 0);
        cgs_dealloc(a, r.ptr, char, 3);
    }

    TEST("cgs_realloc: passes old and new byte sizes and alignof(T) to the callback");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc(&ta.base, Big, 2);
        CGS_Allocation r = cgs_realloc(&ta.base, m.ptr, Big, 2, 6);
        ASSERT_NOT_NULL(r.ptr);
        ASSERT_TRUE(ta.last_old_size == sizeof(Big) * 2);
        ASSERT_TRUE(ta.last_size == sizeof(Big) * 6);
        ASSERT_TRUE(ta.last_alignment == alignof(Big));
        ASSERT_EQ(ta.reallocs, 1);
        cgs_dealloc(&ta.base, r.ptr, Big, 6);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_realloc: returns the failed Allocation, old memory stays valid");
    {
        TestAllocator ta = make_test_allocator(1);
        CGS_Allocation m = cgs_alloc(&ta.base, char, 4);
        memcpy(m.ptr, "abc", 4);
        CGS_Allocation r = cgs_realloc(&ta.base, m.ptr, char, 4, 64);
        ASSERT_NULL(r.ptr);
        ASSERT_TRUE(strcmp(m.ptr, "abc") == 0);
        cgs_dealloc(&ta.base, m.ptr, char, 4);
    }

    TEST("cgs_alloc_bytes: passes n and alignof(max_align_t) to the callback");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc_bytes(&ta.base, 33);
        ASSERT_NOT_NULL(m.ptr);
        ASSERT_TRUE(ta.last_size == 33);
        ASSERT_TRUE(ta.last_alignment == alignof(max_align_t));
        cgs_dealloc_bytes(&ta.base, m.ptr, 33);
    }

    TEST("cgs_alloc_bytes: default allocator memory is aligned to max_align_t");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocation m = cgs_alloc_bytes(a, 17);
        ASSERT_NOT_NULL(m.ptr);
        ASSERT_TRUE(m.n >= 17);
        ASSERT_EQ((uintptr_t)m.ptr % alignof(max_align_t), 0);
        memset(m.ptr, 'x', 17);
        cgs_dealloc_bytes(a, m.ptr, 17);
    }

    TEST("cgs_dealloc_bytes: passes the pointer and n to the callback");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc_bytes(&ta.base, 12);
        cgs_dealloc_bytes(&ta.base, m.ptr, 12);
        ASSERT_TRUE(ta.last_ptr == m.ptr);
        ASSERT_TRUE(ta.last_size == 12);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_realloc_bytes: passes old_n, new_n and alignof(max_align_t)");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_Allocation m = cgs_alloc_bytes(&ta.base, 8);
        memcpy(m.ptr, "1234567", 8);
        CGS_Allocation r = cgs_realloc_bytes(&ta.base, m.ptr, 8, 80);
        ASSERT_NOT_NULL(r.ptr);
        ASSERT_TRUE(ta.last_old_size == 8);
        ASSERT_TRUE(ta.last_size == 80);
        ASSERT_TRUE(ta.last_alignment == alignof(max_align_t));
        ASSERT_TRUE(strcmp(r.ptr, "1234567") == 0);
        cgs_dealloc_bytes(&ta.base, r.ptr, 80);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_realloc_bytes: default allocator keeps contents");
    {
        CGS_Allocator *a = cgs_get_default_allocator();
        CGS_Allocation m = cgs_alloc_bytes(a, 4);
        memcpy(m.ptr, "xyz", 4);
        CGS_Allocation r = cgs_realloc_bytes(a, m.ptr, 4, 4096);
        ASSERT_NOT_NULL(r.ptr);
        ASSERT_TRUE(r.n >= 4096);
        ASSERT_TRUE(strcmp(r.ptr, "xyz") == 0);
        cgs_dealloc_bytes(a, r.ptr, 4096);
    }

    TEST("custom allocator: a DStr uses it for all of its memory");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_append(&s, "hello");
        for (int i = 0; i < 100; i++) cgs_append(&s, " world");
        ASSERT_TRUE(ta.allocs + ta.reallocs >= 1);
        ASSERT_TRUE(ta.live_blocks == 1);
        ASSERT_TRUE(cgs_starts_with(&s, "hello world world"));
        ASSERT_EQ(cgs_len(&s), 5 + 6 * 100);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("custom allocator: cgs_dstr_init with a capacity allocates through it");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(64, &ta.base);
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_cap(&s), 64);
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("custom allocator: cgs_dstr_init_from, shrink_to_fit and ensure_cap go through it");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("some text", &ta.base);
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_ensure_cap(&s, 500);
        ASSERT_TRUE(cgs_cap(&s) >= 500);
        cgs_dstr_shrink_to_fit(&s);
        ASSERT_TRUE(cgs_equal(&s, "some text"));
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("custom allocator: two DStrs with different allocators stay separate");
    {
        TestAllocator a = make_test_allocator(-1);
        TestAllocator b = make_test_allocator(-1);
        CGS_DStr sa = cgs_dstr_init_from("aaa", &a.base);
        CGS_DStr sb = cgs_dstr_init_from("bbb", &b.base);
        cgs_append(&sa, &sb);
        ASSERT_TRUE(cgs_equal(&sa, "aaabbb"));
        cgs_dstr_deinit(&sb);
        ASSERT_EQ(b.live_blocks, 0);
        ASSERT_EQ(a.live_blocks, 1);
        cgs_dstr_deinit(&sa);
        ASSERT_EQ(a.live_blocks, 0);
    }

    TEST("custom allocator: cgs_split allocates its array through it");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_StrViewArray arr = cgs_split("a,b,c", ",", &ta.base);
        ASSERT_EQ(arr.len, 3);
        ASSERT_NOT_NULL(arr.strs);
        ASSERT_EQ(ta.live_blocks, 1);
        ASSERT_TRUE(cgs_equal(arr.strs[2], "c"));
        /* the array is released through the allocator it came from */
        cgs_dealloc(&ta.base, arr.strs, CGS_StrView, arr.cap);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_EQ(ta.live_bytes, 0);
    }
}
