#include "test_common.h"

// ============================================================================
// cgs_prepend
// ============================================================================

void test_prepend() {
    TEST("cgs_prepend: to empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_prepend(&dstr, "first");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "first"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_prepend: multiple times");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("end");
        cgs_prepend(&dstr, "middle");
        cgs_prepend(&dstr, "start");
        ASSERT_TRUE(cgs_equal(&dstr, "startmiddleend"));
        cgs_dstr_deinit(&dstr);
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

    TEST_EMPTY_WRITE("cgs_prepend", cgs_prepend(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_prepend", cgs_prepend(&d, ""));

    FOR_EACH_GROWABLE("cgs_prepend: every mutstr_t type", "world",
        ASSERT_EQ(cgs_prepend(dst, "hello ").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "hello world"));
        ASSERT_EQ(cgs_chars(dst)[11], '\0'));

    FOR_EACH_ANYSTR("cgs_prepend: every anystr_t type as src", "hello",
        char b[16] = "!";
        ASSERT_EQ(cgs_prepend(b, s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "hello!")));

    TEST("cgs_prepend: char pointer has no room past its length");
    {
        char buf[16] = "ab";
        char *p = buf;
        ASSERT_EQ(cgs_prepend(p, "x").ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(buf, "ab") == 0);
    }

    TEST("cgs_prepend: too small inserts what fits and loses no chars of dst");
    {
        GUARDED_STRBUF(sb, mem, 7, "test");
        ASSERT_EQ(cgs_prepend(&sb, "0123456789").ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_len(&sb), 6);
        ASSERT_TRUE(strcmp(mem, "01test") == 0);
        ASSERT_TRUE(guard_ok(mem, 7));
    }

    TEST("cgs_prepend: full dst is unchanged");
    {
        GUARDED_STRBUF(sb, mem, 5, "test");
        ASSERT_EQ(cgs_prepend(&sb, "01").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "test");
        ASSERT_TRUE(guard_ok(mem, 5));
    }

    TEST("cgs_prepend: src overlaps dst");
    {
        char whole[32] = "hello world";
        char start[32] = "hello world";
        char end[32]   = "hello world";
        ASSERT_EQ(cgs_prepend(whole, whole).ec, CGS_OK);
        ASSERT_EQ(cgs_prepend(start, cgs_strv(start, 0, 5)).ec, CGS_OK);
        ASSERT_EQ(cgs_prepend(end, cgs_strv(end, 6)).ec, CGS_OK);
        ASSERT_STR_EQ(whole, "hello worldhello world");
        ASSERT_STR_EQ(start, "hellohello world");
        ASSERT_STR_EQ(end, "worldhello world");
    }

    TEST("cgs_prepend: src overlaps a DStr that has to reallocate");
    {
        CGS_DStr whole = cgs_dstr_init_from("hello world");
        CGS_DStr view  = cgs_dstr_init_from("hello world");
        cgs_dstr_shrink_to_fit(&whole);
        cgs_dstr_shrink_to_fit(&view);
        ASSERT_EQ(cgs_prepend(&whole, &whole).ec, CGS_OK);
        ASSERT_EQ(cgs_prepend(&view, cgs_strv(&view, 6)).ec, CGS_OK);
        ASSERT_STR_EQ(&whole, "hello worldhello world");
        ASSERT_STR_EQ(&view, "worldhello world");
        cgs_dstr_deinit(&whole);
        cgs_dstr_deinit(&view);
    }

    TEST("cgs_prepend: src overlaps dst, too small");
    {
        GUARDED_STRBUF(sb, mem, 8, "abcde");
        ASSERT_EQ(cgs_prepend(&sb, cgs_strv(&sb, 1)).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "bcabcde");
        ASSERT_TRUE(guard_ok(mem, 8));
    }
}
