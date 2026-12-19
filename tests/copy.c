#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_copy
// ============================================================================

void test_copy() {
    TEST("cgs_copy: to buffer exactly sized");;;
    {
        char dst[5];
        char src[] = "test";
        CGS_Error err = cgs_copy(dst, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "test"));
    }
    
    TEST("cgs_copy: overlapping buffers (aliasing)");;;
    {
        char buf[10] = "test";
        CGS_Error err = cgs_copy(buf, buf);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "test"));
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

    TEST_EMPTY_WRITE("cgs_copy", cgs_copy(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_copy", cgs_copy(&d, ""));

    FOR_EACH_GROWABLE("cgs_copy: every mutstr_t type, longer src", "old",
        CGS_Error err = cgs_copy(dst, "new contents");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "new contents"));
        ASSERT_EQ(cgs_chars(dst)[12], '\0'));

    FOR_EACH_MUTSTR("cgs_copy: every mutstr_t type, shorter src", "old contents",
        CGS_Error err = cgs_copy(dst, "new");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "new"));
        ASSERT_EQ(cgs_chars(dst)[3], '\0'));

    FOR_EACH_MUTSTR("cgs_copy: every mutstr_t type, empty src", "old contents",
        CGS_Error err = cgs_copy(dst, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(dst), 0);
        ASSERT_EQ(cgs_chars(dst)[0], '\0'));

    FOR_EACH_ANYSTR("cgs_copy: every anystr_t type as src", "hello",
        char b[16] = "old";
        CGS_Error err = cgs_copy(b, s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "hello")));

    TEST("cgs_copy: too small fills dst to its capacity and stays null-terminated");
    {
        GUARDED_STRBUF(sb, mem, 6, "ab");
        CGS_Error err = cgs_copy(&sb, "0123456789");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_len(&sb), 5);
        ASSERT_TRUE(strcmp(mem, "01234") == 0);
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_copy: char pointer, capacity is its length + 1");
    {
        char mem[16] = "abc";
        char *p = mem;
        CGS_Error err = cgs_copy(p, "hello");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "hel") == 0);
    }

    TEST("cgs_copy: src is a view into dst");
    {
        char full[16] = "hello world";
        char suffix[16] = "hello world";
        char middle[16] = "hello world";
        ASSERT_EQ(cgs_copy(full, cgs_strv(full, 0, 5)).ec, CGS_OK);
        ASSERT_EQ(cgs_copy(suffix, cgs_strv(suffix, 2)).ec, CGS_OK);
        ASSERT_EQ(cgs_copy(middle, cgs_strv(middle, 3, 8)).ec, CGS_OK);
        ASSERT_STR_EQ(full, "hello");
        ASSERT_STR_EQ(suffix, "llo world");
        ASSERT_STR_EQ(middle, "lo wo");
    }

    TEST("cgs_copy: src is the DStr itself");
    {
        CGS_DStr d = cgs_dstr_init_from("hello world");
        ASSERT_EQ(cgs_copy(&d, &d).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello world");
        ASSERT_EQ(cgs_copy(&d, d).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello world");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_copy: src is a view into the DStr");
    {
        CGS_DStr d = cgs_dstr_init_from("hello world");
        ASSERT_EQ(cgs_copy(&d, cgs_strv(&d, 2)).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "llo world");
        ASSERT_EQ(cgs_len(&d), 9);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_copy: src is the StrBuf itself and a view into it");
    {
        char mem[16] = "hello world";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        ASSERT_EQ(cgs_copy(&sb, &sb).ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "hello world");
        ASSERT_EQ(cgs_copy(&sb, cgs_strv(&sb, 1, 9)).ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "ello wor");
        ASSERT_EQ(cgs_len(&sb), 8);
    }
}
