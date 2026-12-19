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
    
    TEST("cgs_replace_first: target is the whole string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("match");
        cgs_replace_first(&s, "match", "replaced");
        ASSERT_TRUE(cgs_equal(&s, "replaced"));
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

    TEST_EMPTY_WRITE("cgs_replace_first", cgs_replace_first(&d, "", ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_replace_first", cgs_replace_first(&d, "", ""));

    FOR_EACH_GROWABLE("cgs_replace_first: every mutstr_t type, growing", "a-b-c",
        ASSERT_EQ(cgs_replace_first(dst, "-", " + ").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "a + b-c"));
        ASSERT_EQ(cgs_chars(dst)[7], '\0'));

    FOR_EACH_MUTSTR("cgs_replace_first: every mutstr_t type, shrinking and not found", "a--b--c",
        ASSERT_EQ(cgs_replace_first(dst, "--", "+").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "a+b--c"));
        ASSERT_EQ(cgs_replace_first(dst, "x", "y").ec, CGS_NOT_FOUND));

    FOR_EACH_ANYSTR("cgs_replace_first: every anystr_t type as target and as replacement", "ab",
        char t[32] = "-ab-ab";
        char r[32] = "x-x";
        ASSERT_EQ(cgs_replace_first(t, s, "!").ec, CGS_OK);
        ASSERT_EQ(cgs_replace_first(r, "x", s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(t, "-!-ab"));
        ASSERT_TRUE(cgs_equal(r, "ab-x")));

    FOR_EACH_GROWABLE("cgs_replace_first: every mutstr_t type, empty target inserts at the start", "world",
        ASSERT_EQ(cgs_replace_first(dst, "", "hello ").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "hello world")));

    TEST("cgs_replace_first: too small inserts what fits and keeps what follows the occurrence");
    {
        GUARDED_STRBUF(sb, mem, 8, "a.b.c");
        ASSERT_EQ(cgs_replace_first(&sb, ".", "0123456789").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "a012b.c");
        ASSERT_TRUE(guard_ok(mem, 8));
    }

    TEST("cgs_replace_first: empty target, too small");
    {
        GUARDED_STRBUF(sb, mem, 5, "ab");
        ASSERT_EQ(cgs_replace_first(&sb, "", "0123").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "01ab");
        ASSERT_TRUE(guard_ok(mem, 5));
    }

    TEST("cgs_replace_first: grown result that fits exactly");
    {
        GUARDED_STRBUF(sb, mem, 6, "a.b");
        ASSERT_EQ(cgs_replace_first(&sb, ".", "XYZ").ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "aXYZb");
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_replace_first: target overlaps dst");
    {
        char whole[32] = "hello";
        char start[32] = "hello world";
        char end[32]   = "hello world";
        ASSERT_EQ(cgs_replace_first(whole, whole, "new text").ec, CGS_OK);
        ASSERT_EQ(cgs_replace_first(start, cgs_strv(start, 0, 5), "goodbye").ec, CGS_OK);
        ASSERT_EQ(cgs_replace_first(end, cgs_zstrv(end, 6), "x").ec, CGS_OK);
        ASSERT_STR_EQ(whole, "new text");
        ASSERT_STR_EQ(start, "goodbye world");
        ASSERT_STR_EQ(end, "hello x");
    }

    TEST("cgs_replace_first: replacement overlaps dst, before, after and around the occurrence");
    {
        char before[32] = "hello world";
        char after[32]  = "hello world";
        char around[32] = "hello world";
        ASSERT_EQ(cgs_replace_first(before, "world", cgs_strv(before, 0, 2)).ec, CGS_OK);
        ASSERT_EQ(cgs_replace_first(after, "he", cgs_strv(after, 6)).ec, CGS_OK);
        ASSERT_EQ(cgs_replace_first(around, "o", around).ec, CGS_OK);
        ASSERT_STR_EQ(before, "hello he");
        ASSERT_STR_EQ(after, "worldllo world");
        ASSERT_STR_EQ(around, "hellhello world world");
    }

    TEST("cgs_replace_first: target and replacement both overlap dst");
    {
        char buf[32] = "hello world";
        ASSERT_EQ(cgs_replace_first(buf, cgs_strv(buf, 4, 5), cgs_strv(buf, 2, 9)).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "hellllo wor world");
    }

    TEST("cgs_replace_first: target and replacement overlap a DStr that has to reallocate");
    {
        CGS_DStr d = cgs_dstr_init_from("hello world");
        cgs_dstr_shrink_to_fit(&d);
        ASSERT_EQ(cgs_replace_first(&d, cgs_strv(&d, 4, 5), &d).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hellhello world world");
        cgs_dstr_shrink_to_fit(&d);
        ASSERT_EQ(cgs_replace_first(&d, "", cgs_strv(&d, 16)).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "worldhellhello world world");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace_first: replacement overlaps dst, too small");
    {
        GUARDED_STRBUF(sb, mem, 14, "hello world");
        ASSERT_EQ(cgs_replace_first(&sb, "o", &sb).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "hellhel world");
        ASSERT_TRUE(guard_ok(mem, 14));
    }

    TEST("cgs_replace_first: not found leaves dst as it is");
    {
        CGS_DStr d = cgs_dstr_init_from("hello");
        ASSERT_EQ(cgs_replace_first(&d, "Hello", "x").ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_replace_first(&d, "hello!", "x").ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(&d, "hello");
        cgs_dstr_deinit(&d);
    }
}
