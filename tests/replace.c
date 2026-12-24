#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_replace
// ============================================================================

/* `before` after cgs_replace(dst, "-", "--") replaced only its first n dashes
 * (doc.md: replaced occurrences stay replaced, the rest are left as they are) */
static CGS_DStr first_n_dashes_doubled(const char *s, unsigned int n)
{
    CGS_DStr want = cgs_dstr_init();
    for (size_t i = 0; s[i] != '\0'; i++)
    {
        cgs_putc(&want, s[i]);
        if (s[i] == '-' && n > 0)
        {
            cgs_putc(&want, '-');
            n--;
        }
    }
    return want;
}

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
    
    TEST("cgs_replace: doc example, DStr");
    {
        CGS_DStr s = cgs_dstr_init_from("a-b-c");
        CGS_Result(unsigned) r = cgs_replace(&s, "-", ", ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
        ASSERT_TRUE(cgs_equal(&s, "a, b, c"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_replace: doc example, too small char array keeps the text after the truncated replacement");
    {
        char buf[7] = "a-b-c";
        CGS_Result(unsigned) r = cgs_replace(buf, "-", "::");
        ASSERT_EQ(r.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(r.val, 2);
        ASSERT_TRUE(cgs_equal(buf, "a::b:c"));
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

    TEST("cgs_replace: CGS_ALLOC_ERROR keeps the replacements made before it; .val counts them");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("a-b-c-d", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Result(unsigned) r = cgs_replace(&s, "-", "<a long separator>");
        ASSERT_EQ(r.err.ec, CGS_ALLOC_ERROR);
        /* the first r.val occurrences replaced, the rest left as they are */
        static const char *const want[] = {
            "a-b-c-d",
            "a<a long separator>b-c-d",
            "a<a long separator>b<a long separator>c-d",
            "a<a long separator>b<a long separator>c<a long separator>d",
        };
        ASSERT_TRUE(r.val <= 3);
        if (r.val <= 3)
            ASSERT_TRUE(cgs_equal(&s, want[r.val]));
        ASSERT_EQ(cgs_chars(&s)[cgs_len(&s)], '\0'); /* a DStr is always null-terminated */
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    /* After CGS_ALLOC_ERROR, a DStr still holds exactly the first .val replacements and is
     * still null-terminated (doc.md: "always null-terminated"). cgs_equal doesn't look
     * past the last character, so the terminator is checked on its own. */
    TEST("cgs_replace: first allocation fails: DStr stays null-terminated, keeps .val replacements");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("a-b-c-d-e-f-g-h", &ta.base);
        ta.fail_after = 0;
        CGS_Result(unsigned) r = cgs_replace(&d, "-", "--");
        ASSERT_EQ(r.err.ec, CGS_ALLOC_ERROR);
        CGS_DStr want = first_n_dashes_doubled("a-b-c-d-e-f-g-h", r.val);
        ASSERT_TRUE(cgs_equal(&d, &want));
        ASSERT_EQ(cgs_chars(&d)[cgs_len(&d)], '\0');
        ASSERT_EQ(strlen(cgs_chars(&d)), cgs_len(&d));
        cgs_dstr_deinit(&want);
        ta.fail_after = -1;
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    /* cgs_dstr_init_from gives a capacity of exactly length + 1, and cgs_del can't grow it,
     * so deleting a filler leaves a known amount of room (cgs_dstr_ensure_cap may give more). */
    TEST("cgs_replace: allocation fails with room for 2 of 7 replacements: DStr stays null-terminated, keeps .val replacements");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("a-b-c-d-e-f-g-hxx", &ta.base); /* capacity 18 */
        cgs_del(&d, 15, 17); /* "a-b-c-d-e-f-g-h": 15 chars, room for 2 replacements; all 7 need 22 */
        ta.fail_after = 0;
        volatile CGS_Result(unsigned) r = cgs_replace(&d, "-", "--");
        ASSERT_EQ(r.err.ec, CGS_ALLOC_ERROR);
        ASSERT_TRUE(r.val < 7);
        CGS_DStr want = first_n_dashes_doubled("a-b-c-d-e-f-g-h", r.val);
        ASSERT_TRUE(cgs_equal(&d, &want));
        ASSERT_EQ(cgs_chars(&d)[cgs_len(&d)], '\0');
        ASSERT_EQ(strlen(cgs_chars(&d)), cgs_len(&d));
        cgs_dstr_deinit(&want);
        ta.fail_after = -1;
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_replace: allocation fails with room for 9 of 14 replacements: DStr stays null-terminated, keeps .val replacements");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("a--b--c--d--e--f--g--hxxxxxxxxx", &ta.base); /* capacity 32 */
        cgs_del(&d, 22, 31); /* "a--b--c--d--e--f--g--h": 22 chars, room for 9 of 14; all need 36 */
        ta.fail_after = 0;
        CGS_Result(unsigned) r = cgs_replace(&d, "-", "--");
        ASSERT_EQ(r.err.ec, CGS_ALLOC_ERROR);
        ASSERT_TRUE(r.val < 14);
        CGS_DStr want = first_n_dashes_doubled("a--b--c--d--e--f--g--h", r.val);
        ASSERT_TRUE(cgs_equal(&d, &want));
        ASSERT_EQ(cgs_chars(&d)[cgs_len(&d)], '\0');
        ASSERT_EQ(strlen(cgs_chars(&d)), cgs_len(&d));
        cgs_dstr_deinit(&want);
        ta.fail_after = -1;
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    /* In the two tests above each replacement adds 1 char, so a partial replace fills the
     * buffer exactly and its last byte is the '\0' cgs_dstr_init_from wrote there: the
     * terminator check passes even if cgs_replace never writes one. Here each replacement
     * adds 2, so with 3 chars of room one fits and the byte after it is not the old '\0'. */
    TEST("cgs_replace: allocation fails with room for 1 of 3 replacements and a byte to spare: DStr stays null-terminated");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("a-b-c-dxxx", &ta.base); /* capacity 11 */
        cgs_del(&d, 7, 10); /* "a-b-c-d": 7 chars, room for 3 more; each replacement adds 2, all 3 need 6 */
        ta.fail_after = 0;
        CGS_Result(unsigned) r = cgs_replace(&d, "-", "---");
        ASSERT_EQ(r.err.ec, CGS_ALLOC_ERROR);
        static const char *const want[] = {"a-b-c-d", "a---b-c-d", "a---b---c-d"};
        ASSERT_TRUE(r.val <= 2);
        if (r.val <= 2)
            ASSERT_TRUE(cgs_equal(&d, want[r.val]));
        ASSERT_EQ(cgs_chars(&d)[cgs_len(&d)], '\0');
        ASSERT_EQ(strlen(cgs_chars(&d)), cgs_len(&d));
        ta.fail_after = -1;
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    /* Allocation k fails after the DStr has grown in earlier rounds, so some occurrences
     * can be replaced before the failure. Each documented property is its own check, so
     * the failing test name gives k and the failing line gives the property. */
    for (int k = 0; k <= 12; k++)
    {
        static char name[96];
        snprintf(name, sizeof name, "cgs_replace: allocation %d fails on a grown DStr: replacements before it are kept", k);
        TEST(name);

        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("a-b-c-d-e-f-g-h", &ta.base);
        CGS_DStr before = cgs_dstr_init(); /* default allocator, never made to fail */
        unsigned int dashes = 7;
        ta.fail_after = k;
        for (int round = 0; round < 10; round++)
        {
            ASSERT_EQ(cgs_count(&d, '-'), dashes);
            cgs_copy(&before, &d);
            unsigned int replaced = 0; /* by a call that failed */
            CGS_Result(unsigned) r = cgs_replace(&d, "-", "--");
            if (r.err.ec == CGS_ALLOC_ERROR)
            {
                /* A: on CGS_ALLOC_ERROR exactly the first .val occurrences are replaced */
                ASSERT_TRUE(r.val <= dashes);
                CGS_DStr want = first_n_dashes_doubled(cgs_chars(&before), r.val);
                ASSERT_TRUE(cgs_equal(&d, &want));
                /* A2: still null-terminated (cgs_equal doesn't look past the last char) */
                ASSERT_EQ(cgs_chars(&d)[cgs_len(&d)], '\0');
                cgs_dstr_deinit(&want);
                replaced = r.val;
                ta.fail_after = -1;
                r = cgs_replace(&d, "-", "--");
            }
            /* B: once allocations succeed again, every dash left is replaced too */
            ASSERT_EQ(r.err.ec, CGS_OK);
            ASSERT_EQ(r.val, dashes + replaced);
            dashes = 2 * (dashes + replaced);
        }
        /* C: the dashes add up */
        ASSERT_EQ(cgs_count(&d, '-'), dashes);
        ta.fail_after = -1;
        cgs_dstr_deinit(&d);
        cgs_dstr_deinit(&before);
        /* D: nothing leaked */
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

    TEST("cgs_replace: target overlapping dst fails a cgs_assert and returns CGS_ALIASING_ERROR");
    {
        char arr[32] = "a-b-a";
        char mem[32] = "a-b-a";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("a-b-a");
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);

        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(arr, arr, "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(arr, cgs_strv(arr, 0, 1), "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(arr, cgs_zstrv(arr, 4), "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&sb, &sb, "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&sb, cgs_strv(&sb, 1, 2), "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&d, &d, "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&d, d, "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&d, cgs_strv(&d, 1, 2), "x").err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(ref, cgs_strv(&d, 1, 2), "x").err.ec, CGS_ALIASING_ERROR));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace: replacement overlapping dst fails a cgs_assert and returns CGS_ALIASING_ERROR");
    {
        char arr[32] = "a-b-a";
        char mem[32] = "a-b-a";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("a-b-a");
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);

        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(arr, "-", arr).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(arr, "-", cgs_strv(arr, 2, 3)).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(arr, "-", cgs_zstrv(arr, 4)).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&sb, "-", &sb).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&sb, "-", cgs_strv(&sb, 2, 3)).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&d, "-", &d).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&d, "-", d).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(&d, "-", cgs_strv(&d, 2, 3)).err.ec, CGS_ALIASING_ERROR));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace(ref, "-", cgs_strv(&d, 2, 3)).err.ec, CGS_ALIASING_ERROR));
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
