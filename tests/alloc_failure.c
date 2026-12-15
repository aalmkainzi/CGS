#include "test_common.h"

// ============================================================================
// Documented NULL / CGS_ALLOC_ERROR rules, exercised with an allocator that
// can be made to fail.
// ============================================================================

void test_alloc_failure() {
    /* ── construction ───────────────────────────────────────────────────── */

    TEST("cgs_dstr_init: capacity 0 allocates nothing, chars is NULL");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_EQ(cgs_cap(&s), 0);
        ASSERT_EQ(ta.failures, 0);
        ASSERT_EQ(ta.allocs + ta.reallocs, 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dstr_init: default arguments, chars is NULL");
    {
        CGS_DStr s = cgs_dstr_init();
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_EQ(cgs_cap(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dstr_init: failed allocation gives NULL chars and length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(32, &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(ta.failures >= 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_init_from: failed allocation gives NULL chars and length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init_from("hello", &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_dstr_init_from: failed allocation of an empty src gives NULL chars");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init_from("", &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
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

    TEST("cgs_dup: failed allocation gives NULL chars and length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dup("hello", &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: failed first allocation holds nothing: NULL chars, length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_asprintf(&ta.base, "hello world");
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: empty result allocates nothing and has NULL chars");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_asprintf(&ta.base, "");
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_EQ(ta.failures, 0);
        ASSERT_EQ(ta.allocs + ta.reallocs, 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_split: failed allocation gives a NULL array of length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_StrViewArray arr = cgs_split("a,b,c", ",", &ta.base);
        ASSERT_NULL(arr.strs);
        ASSERT_EQ(arr.len, 0);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    /* ── growth failures on an existing DStr ─────────────────────────── */

    TEST("cgs_append: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("abc", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_append(&s, "a long string that cannot fit in the current capacity");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_append: DStr with capacity 0 that cannot allocate returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_Error err = cgs_append(&s, "x");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_append: DStr that does not need to grow succeeds while allocator fails");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(64, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_append(&s, "fits");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "fits"));
        ASSERT_EQ(ta.failures, 0);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_Error err = cgs_appendln(&s, "line");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_putc: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_Error err = cgs_putc(&s, 'x');
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_copy: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("ab", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_copy(&s, "a string much longer than two characters");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_insert: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("ab", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_insert(&s, "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX", 1);
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_prepend: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("ab", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_prepend(&s, "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace: CGS_ALLOC_ERROR leaves dst unchanged");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("a-b-c-d", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Result(unsigned) r = cgs_replace(&s, "-", "<a long separator>");
        ASSERT_EQ(r.err.ec, CGS_ALLOC_ERROR);
        ASSERT_TRUE(cgs_equal(&s, "a-b-c-d"));
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_replace: shrinking replacement needs no allocation");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("a--b--c", &ta.base);
        ta.fail_after = 0;
        CGS_Result(unsigned) r = cgs_replace(&s, "--", "-");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
        ASSERT_TRUE(cgs_equal(&s, "a-b-c"));
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace_first: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("a-b", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_replace_first(&s, "-", "<a long separator>");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace_range: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("abc", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_replace_range(&s, 1, 2, "a much longer replacement");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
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

    TEST("cgs_fmt: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_Error err = cgs_fmt(&s, "plain text");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendf: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_Error err = cgs_appendf(&s, "plain text");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fread_line: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        FILE *f = tmpfile();
        fputs("a line of text\n", f);
        rewind(f);
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_Error err = cgs_fread_line(&s, f);
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
        fclose(f);
    }

    TEST("cgs_mutstr_ref: ref to a DStr reports CGS_ALLOC_ERROR like the DStr itself");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        CGS_MutStrRef ref = cgs_mutstr_ref(&s);
        CGS_Error err = cgs_append(ref, "x");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    /* ── recovery ───────────────────────────────────────────────────────── */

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

    TEST("recovery: DStr from failed cgs_dstr_init can be appended to later");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dstr_init(16, &ta.base);
        ta.fail_after = -1;
        CGS_Error err = cgs_append(&s, "now it works");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "now it works"));
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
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
}
