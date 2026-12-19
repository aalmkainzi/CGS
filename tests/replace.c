#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_replace
// ============================================================================

void test_replace() {
    TEST("cgs_replace: target not found");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello world");
        auto res = cgs_replace(&dstr, "xyz", "abc");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_EQ(res.val, 0);
        ASSERT_TRUE(cgs_equal(&dstr, "hello world"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: empty target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        auto res = cgs_replace(&dstr, "", "x");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_EQ(res.val, 5);
        ASSERT_TRUE(cgs_equal(&dstr, "xtxexsxtx"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replace with empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello world");
        auto res = cgs_replace(&dstr, "o", "");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hell wrld"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replacement longer than target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hi hi hi");
        auto res = cgs_replace(&dstr, "hi", "hello");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hello hello hello"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replacement shorter than target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello hello");
        auto res = cgs_replace(&dstr, "hello", "hi");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hi hi"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: target equals entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("exact");
        auto res = cgs_replace(&dstr, "exact", "replaced");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "replaced"));
        ASSERT_EQ(res.val, 1);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: on CGS_StrBuf with insufficient space");;;
    {
        char backing[10] = "hi hi"; // "hello hi"
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        auto res = cgs_replace(&sb, "hi", "hello");
        // println("hi hi", " became :: ", sb);
        ASSERT_EQ(res.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(res.val, 2); // the second one is only partly replaced
        ASSERT_TRUE(cgs_equal(&sb, "hello hel"));
    }
    
    TEST("cgs_replace: many occurrences");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        for (int i = 0; i < 50; i++) {
            cgs_append(&dstr, "x ");
        }
        auto res = cgs_replace(&dstr, "x", "y");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_EQ(res.val, 50);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_replace: standard multiple replacement");;;
    {
        CGS_DStr s = cgs_dstr_init_from("banana");
        auto res = cgs_replace(&s, "a", "o");
        // Result: "bonono", count: 3
        ASSERT_TRUE(res.val == 3 && cgs_equal(&s, "bonono"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace: replacement contains target (No infinite loop)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("a");
        // Replacing "a" with "aa" should only happen once per original match
        auto res = cgs_replace(&s, "a", "aa");
        ASSERT_TRUE(res.val == 1 && cgs_equal(&s, "aa"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace: non-overlapping counts");;;
    {
        CGS_DStr s = cgs_dstr_init_from("aaaaa"); 
        auto res = cgs_replace(&s, "aa", "b");
        // Result must be "bba", count must be 2
        ASSERT_TRUE(res.val == 2);
        ASSERT_TRUE(cgs_equal(&s, "bba"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace: target longer than source");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        auto res = cgs_replace(&s, "abcd", "x");
        ASSERT_TRUE(res.val == 0 && cgs_equal(&s, "abc"));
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

    TEST_EMPTY_WRITE("cgs_replace", cgs_replace(&d, "", "").err);
    TEST_EMPTY_WRITE_TO_FAILED("cgs_replace", cgs_replace(&d, "", "").err);

    FOR_EACH_GROWABLE("cgs_replace: every mutstr_t type, growing", "a-b-c",
        CGS_Result(unsigned) r = cgs_replace(dst, "-", " + ");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
        ASSERT_TRUE(cgs_equal(dst, "a + b + c"));
        ASSERT_EQ(cgs_chars(dst)[9], '\0'));

    FOR_EACH_MUTSTR("cgs_replace: every mutstr_t type, same size and shrinking", "a-b-c",
        CGS_Result(unsigned) same = cgs_replace(dst, "-", "+");
        ASSERT_TRUE(same.err.ec == CGS_OK && same.val == 2);
        ASSERT_TRUE(cgs_equal(dst, "a+b+c"));
        CGS_Result(unsigned) shrink = cgs_replace(dst, "+", "");
        ASSERT_TRUE(shrink.err.ec == CGS_OK && shrink.val == 2);
        ASSERT_TRUE(cgs_equal(dst, "abc")));

    FOR_EACH_ANYSTR("cgs_replace: every anystr_t type as target and as replacement", "ab",
        char t[32] = "ab-ab";
        char r[32] = "x-x";
        ASSERT_EQ(cgs_replace(t, s, "!").val, 2);
        ASSERT_EQ(cgs_replace(r, "x", s).val, 2);
        ASSERT_TRUE(cgs_equal(t, "!-!"));
        ASSERT_TRUE(cgs_equal(r, "ab-ab")));

    TEST("cgs_replace: target overlapping dst returns CGS_ALIASING_ERROR");
    {
        char arr[32] = "a-b-a";
        char mem[32] = "a-b-a";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("a-b-a");
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);

        ASSERT_EQ(cgs_replace(arr, arr, "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(arr, cgs_strv(arr, 0, 1), "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(arr, cgs_zstrv(arr, 4), "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&sb, &sb, "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&sb, cgs_strv(&sb, 1, 2), "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&d, &d, "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&d, d, "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&d, cgs_strv(&d, 1, 2), "x").err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(ref, cgs_strv(&d, 1, 2), "x").err.ec, CGS_ALIASING_ERROR);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace: replacement overlapping dst returns CGS_ALIASING_ERROR");
    {
        char arr[32] = "a-b-a";
        char mem[32] = "a-b-a";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("a-b-a");
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);

        ASSERT_EQ(cgs_replace(arr, "-", arr).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(arr, "-", cgs_strv(arr, 2, 3)).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(arr, "-", cgs_zstrv(arr, 4)).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&sb, "-", &sb).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&sb, "-", cgs_strv(&sb, 2, 3)).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&d, "-", &d).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&d, "-", d).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(&d, "-", cgs_strv(&d, 2, 3)).err.ec, CGS_ALIASING_ERROR);
        ASSERT_EQ(cgs_replace(ref, "-", cgs_strv(&d, 2, 3)).err.ec, CGS_ALIASING_ERROR);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace: arguments in the same array, but outside of dst, do not overlap");
    {
        char mem[32] = "ab......-x-";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem + 8, 16);
        CGS_Result(unsigned) r = cgs_replace(&sb, "x", cgs_strv(mem, 0, 2));
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 1);
        ASSERT_STR_EQ(&sb, "-ab-");
    }

    TEST("cgs_replace: target and replacement may be the same string");
    {
        char arr[32] = "a-b-a";
        char x[] = "-";
        CGS_Result(unsigned) r = cgs_replace(arr, x, x);
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
        ASSERT_STR_EQ(arr, "a-b-a");
    }

    TEST("cgs_replace: grown result that fits exactly");
    {
        GUARDED_STRBUF(sb, mem, 8, "a.b.c");
        CGS_Result(unsigned) r = cgs_replace(&sb, ".", "XY");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
        ASSERT_STR_EQ(&sb, "aXYbXYc");
        ASSERT_TRUE(guard_ok(mem, 8));
    }

    TEST("cgs_replace: too small, the first occurrence is partly replaced");
    {
        GUARDED_STRBUF(sb, mem, 5, "a.b");
        CGS_Result(unsigned) r = cgs_replace(&sb, ".", "XYZ");
        ASSERT_EQ(r.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(r.val, 1);
        ASSERT_STR_EQ(&sb, "aXYb");
        ASSERT_TRUE(guard_ok(mem, 5));
    }

    TEST("cgs_replace: too small, occurrences after the partly replaced one are left as they are");
    {
        GUARDED_STRBUF(sb, mem, 11, "a.b.c.d");
        CGS_Result(unsigned) r = cgs_replace(&sb, ".", "XYZ");
        ASSERT_EQ(r.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(r.val, 2);
        ASSERT_STR_EQ(&sb, "aXYZbXYc.d");
        ASSERT_EQ(mem[10], '\0');
        ASSERT_TRUE(guard_ok(mem, 11));
    }

    TEST("cgs_replace: empty target counts every index, in a fixed-capacity dst");
    {
        GUARDED_STRBUF(sb, mem, 6, "ab");
        CGS_Result(unsigned) r = cgs_replace(&sb, "", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
        ASSERT_STR_EQ(&sb, "-a-b-");
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_replace: empty target, too small");
    {
        GUARDED_STRBUF(sb, mem, 6, "ab");
        CGS_Result(unsigned) r = cgs_replace(&sb, "", "xy");
        ASSERT_EQ(r.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(r.val, 2);
        ASSERT_STR_EQ(&sb, "xyaxb");
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_replace: empty target in an empty dst");
    {
        char buf[8] = "";
        CGS_DStr d = cgs_dstr_init();
        CGS_Result(unsigned) r = cgs_replace(buf, "", "x");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 1);
        ASSERT_STR_EQ(buf, "x");
        r = cgs_replace(&d, "", "x");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 1);
        ASSERT_STR_EQ(&d, "x");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace: an occurrence formed by a replacement is not replaced");
    {
        char a[16] = "aabb";
        char b[16] = "aab";
        ASSERT_EQ(cgs_replace(a, "ab", "").val, 1);
        ASSERT_EQ(cgs_replace(b, "ab", "b").val, 1);
        ASSERT_STR_EQ(a, "ab");
        ASSERT_STR_EQ(b, "ab");
    }

    TEST("cgs_replace: target not found in a full fixed-capacity dst");
    {
        GUARDED_STRBUF(sb, mem, 4, "abc");
        CGS_Result(unsigned) r = cgs_replace(&sb, "x", "longer");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 0);
        ASSERT_STR_EQ(&sb, "abc");
        ASSERT_TRUE(guard_ok(mem, 4));
    }
}
