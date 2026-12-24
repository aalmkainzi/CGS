#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_replace_range
// ============================================================================

/* Replaces every range of "abcdefg" with every view into it, and counts the wrong
 * results. A `cap` of 0 uses a DStr that has no room to grow. */
static int count_wrong_aliased_replace_range(unsigned int cap)
{
    const char text[] = "abcdefg";
    const unsigned int len = sizeof(text) - 1;
    int wrong = 0;

    for (unsigned int b = 0; b <= len; b++)
    for (unsigned int e = b; e <= len; e++)
    for (unsigned int rb = 0; rb <= len; rb++)
    for (unsigned int re = rb; re <= len; re++)
    {
        unsigned int take = re - rb;
        unsigned int room = cap == 0 ? take : cap - 1 - (len - (e - b));
        int expected_ec = take > room ? CGS_DST_TOO_SMALL : CGS_OK;
        if (take > room)
            take = room;

        char expected[32];
        snprintf(expected, sizeof expected, "%.*s%.*s%s",
                 (int)b, text, (int)take, text + rb, text + e);

        if (cap == 0)
        {
            CGS_DStr d = cgs_dstr_init_from(text);
            cgs_dstr_shrink_to_fit(&d);
            CGS_Error err = cgs_replace_range(&d, b, e, cgs_strv(&d, rb, re));
            wrong += err.ec != expected_ec || !cgs_equal(&d, expected);
            cgs_dstr_deinit(&d);
        }
        else
        {
            GUARDED_STRBUF(sb, mem, cap, "abcdefg");
            CGS_Error err = cgs_replace_range(&sb, b, e, cgs_strv(&sb, rb, re));
            wrong += err.ec != expected_ec || !cgs_equal(&sb, expected) || !guard_ok(mem, cap);
        }
    }
    return wrong;
}

void test_replace_range() {
    TEST("cgs_replace_range: remove last character");;;
    {
        CGS_DStr s = cgs_dstr_init_from("Hello!");
        // Range is [5, 6) -> the '!'
        cgs_replace_range(&s, 5, 6, ""); 
        ASSERT_TRUE(cgs_equal(&s, "Hello"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: replace inside string with much longer string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("a[ ]c");
        // Replace "[ ]" (index 1 to 4) with "long string"
        cgs_replace_range(&s, 1, 4, "is a very long string");
        ASSERT_TRUE(cgs_equal(&s, "ais a very long stringc"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: replace entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 0, 4, "replaced");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "replaced"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: invalid range");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_replace_range(&dstr, 3, 1, "x"));
        ASSERT_EQ(err.ec, CGS_BAD_RANGE);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: out of bounds");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_replace_range(&dstr, 0, 100, "x"));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: zero-length range (insertion)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 2, 2, "XX");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "teXXst"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: with empty replacement (deletion)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("testing");
        CGS_Error err = cgs_replace_range(&dstr, 2, 5, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "teng"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: at string boundaries");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 0, 0, "start");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "starttest"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: replace middle (same size)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("ABCDE");
        // Replace "BCD" (indices 1, 2, 3) with "123"
        CGS_Error err = cgs_replace_range(&s, 1, 4, "123");
        ASSERT_TRUE(cgs_equal(&s, "A123E"));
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

    TEST_EMPTY_WRITE("cgs_replace_range", cgs_replace_range(&d, 0, 0, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_replace_range", cgs_replace_range(&d, 0, 0, ""));

    FOR_EACH_GROWABLE("cgs_replace_range: every mutstr_t type, growing", "hello world",
        ASSERT_EQ(cgs_replace_range(dst, 0, 5, "goodbye").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "goodbye world"));
        ASSERT_EQ(cgs_chars(dst)[13], '\0'));

    FOR_EACH_MUTSTR("cgs_replace_range: every mutstr_t type, shrinking and errors", "hello",
        ASSERT_EQ(cgs_replace_range(dst, 1, 4, "-").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "h-o"));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace_range(dst, 0, 4, "x").ec, CGS_INDEX_OUT_OF_BOUNDS));
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace_range(dst, 2, 1, "x").ec, CGS_BAD_RANGE)));

    FOR_EACH_ANYSTR("cgs_replace_range: every anystr_t type as replacement", "ab",
        char b[16] = "x--x";
        ASSERT_EQ(cgs_replace_range(b, 1, 3, s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "xabx")));

    TEST("cgs_replace_range: begin out of bounds, with end out of bounds and in bounds");
    {
        char a[16] = "hello";
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_replace_range(a, 6, 6, "x").ec, CGS_INDEX_OUT_OF_BOUNDS));
        /* both errors apply here, and the doc doesn't say which one wins */
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_replace_range(a, 6, 2, "x"));
        ASSERT_TRUE(err.ec == CGS_INDEX_OUT_OF_BOUNDS || err.ec == CGS_BAD_RANGE);
    }

    TEST("cgs_replace_range: empty range at the end appends");
    {
        char a[16] = "hello";
        ASSERT_EQ(cgs_replace_range(a, 5, 5, "!").ec, CGS_OK);
        ASSERT_STR_EQ(a, "hello!");
    }

    TEST("cgs_replace_range: too small inserts what fits and keeps what follows the range");
    {
        GUARDED_STRBUF(sb, mem, 8, "ab-cd");
        ASSERT_EQ(cgs_replace_range(&sb, 2, 3, "0123456789").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "ab012cd");
        ASSERT_TRUE(guard_ok(mem, 8));
    }

    TEST("cgs_replace_range: grown result that fits exactly");
    {
        GUARDED_STRBUF(sb, mem, 8, "ab-cd");
        ASSERT_EQ(cgs_replace_range(&sb, 2, 3, "012").ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "ab012cd");
        ASSERT_TRUE(guard_ok(mem, 8));
    }

    TEST("cgs_replace_range: replacement is the whole of dst");
    {
        char a[32] = "hello world";
        ASSERT_EQ(cgs_replace_range(a, 5, 6, a).ec, CGS_OK);
        ASSERT_STR_EQ(a, "hellohello worldworld");
    }

    TEST("cgs_replace_range: replacement is any view into a fixed-capacity dst with room");
    {
        ASSERT_EQ(count_wrong_aliased_replace_range(32), 0);
    }

    TEST("cgs_replace_range: replacement is any view into a fixed-capacity dst that is too small");
    {
        ASSERT_EQ(count_wrong_aliased_replace_range(8), 0);
        ASSERT_EQ(count_wrong_aliased_replace_range(10), 0);
    }

    TEST("cgs_replace_range: replacement is any view into a DStr that has to reallocate");
    {
        ASSERT_EQ(count_wrong_aliased_replace_range(0), 0);
    }
}
