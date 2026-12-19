#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_split
// ============================================================================

void test_split() {
    
    TEST("cgs_split: empty string");;;
    {
        char str[] = "";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Should return array with 0 or 1 empty element
        ASSERT_TRUE(arr.len == 1 && arr.strs[0].chars == str && arr.strs[0].len == 0);
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }
    
    TEST("cgs_split: empty delimiter (Explode behavior)");;;
    {
        char str[] = "abc";
        CGS_StrViewArray arr = cgs_split(str, "");
        // Explode: "abc" -> ["a", "b", "c"]
        ASSERT_TRUE(arr.len == 3);
        ASSERT_TRUE(arr.strs[0].len == 1 && arr.strs[0].chars[0] == 'a');
        ASSERT_TRUE(arr.strs[2].len == 1 && arr.strs[2].chars[0] == 'c');
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }
    
    TEST("cgs_split: string is exactly the delimiter");;;
    {
        char str[] = "::";
        CGS_StrViewArray arr = cgs_split(str, "::");
        // Result: ["", ""]
        ASSERT_TRUE(arr.len == 2);
        ASSERT_TRUE(arr.strs[0].len == 0 && arr.strs[1].len == 0);
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }    
    TEST("cgs_split: many splits");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000);
        for (int i = 0; i < 100; i++) {
            cgs_append(&dstr, "x,");
        }
        CGS_StrViewArray arr = cgs_split(&dstr, ",");
        ASSERT_EQ(arr.len, 101); // 100 "x" and 1 trailing empty
        cgs_dstr_deinit(&dstr);
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }

    TEST("cgs_split: failed allocation gives a NULL array of length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_StrViewArray arr = cgs_split("a,b,c", ",", &ta.base);
        ASSERT_NULL(arr.strs);
        ASSERT_EQ(arr.len, 0);
        ASSERT_EQ(arr.cap, 0);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_split: releasing the array with cgs_dealloc frees all it allocated");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_StrViewArray arr = cgs_split("a,b,c,d,e", ",", &ta.base);
        ASSERT_EQ(arr.len, 5);
        ASSERT_TRUE(arr.cap >= arr.len);
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dealloc(&ta.base, arr.strs, CGS_StrView, arr.cap);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_EQ(ta.live_bytes, 0);
    }

    TEST("cgs_split: releasing the array leaves src untouched");
    {
        char src[] = "a,b";
        CGS_StrViewArray arr = cgs_split(src, ",");
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
        ASSERT_TRUE(strcmp(src, "a,b") == 0);
    }

    FOR_EACH_ANYSTR("cgs_split: every anystr_t type as src, views into src", "a,bc,",
        const char *begin = cgs_strv(s).chars;
        CGS_StrViewArray arr = cgs_split(s, ",");
        ASSERT_EQ(arr.len, 3);
        if (arr.len == 3)
        {
            ASSERT_TRUE(arr.strs[0].chars == begin && arr.strs[0].len == 1);
            ASSERT_TRUE(arr.strs[1].chars == begin + 2 && arr.strs[1].len == 2);
            ASSERT_EQ(arr.strs[2].len, 0);
        }
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap));

    FOR_EACH_ANYSTR("cgs_split: every anystr_t type as delim", "::",
        CGS_StrViewArray arr = cgs_split("a::b:c", s);
        ASSERT_EQ(arr.len, 2);
        if (arr.len == 2)
        {
            ASSERT_TRUE(cgs_equal(arr.strs[0], "a"));
            ASSERT_TRUE(cgs_equal(arr.strs[1], "b:c"));
        }
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap));

    TEST("cgs_split: empty substrings are kept at the start, in the middle and at the end");
    {
        const char *expected[] = {"", "a", "", "b", ""};
        CGS_StrViewArray arr = cgs_split(",a,,b,", ",");
        ASSERT_EQ(arr.len, 5);
        for (unsigned int i = 0; i < arr.len && i < 5; i++)
            ASSERT_TRUE(cgs_equal(arr.strs[i], expected[i]));
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }

    TEST("cgs_split: a delim that is not found gives the whole of src");
    {
        CGS_StrViewArray arr = cgs_split("a,b", ";");
        ASSERT_EQ(arr.len, 1);
        ASSERT_TRUE(arr.len == 1 && cgs_equal(arr.strs[0], "a,b"));
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }

    TEST("cgs_split: occurrences are non-overlapping, scanning left to right");
    {
        const char *srcs[]  = {"aaa", "aaaa", "aaaaa", "abab", "xababx"};
        const char *delims[] = {"aa", "aa", "aa", "aba", "aba"};
        const char *expected[][4] = {
            {"", "a"}, {"", "", ""}, {"", "", "a"}, {"", "b"}, {"x", "bx"},
        };
        const unsigned int counts[] = {2, 3, 3, 2, 2};
        for (unsigned int c = 0; c < 5; c++)
        {
            CGS_StrViewArray arr = cgs_split(srcs[c], delims[c]);
            ASSERT_EQ(arr.len, counts[c]);
            for (unsigned int i = 0; i < arr.len && i < counts[c]; i++)
                ASSERT_TRUE(cgs_equal(arr.strs[i], expected[c][i]));
            cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
        }
    }

    TEST("cgs_split: does not look past the end of a view");
    {
        CGS_StrViewArray arr = cgs_split(cgs_strv("a,b,c", 0, 3), ",");
        ASSERT_EQ(arr.len, 2);
        ASSERT_TRUE(arr.len == 2 && cgs_equal(arr.strs[1], "b"));
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }

    TEST("cgs_split: the array is allocated by the default allocator");
    {
        CGS_StrViewArray arr = cgs_split("a,b", ",");
        ASSERT_NOT_NULL(arr.strs);
        ASSERT_EQ(arr.len, 2);
        cgs_dealloc(cgs_get_default_allocator(), arr.strs, CGS_StrView, arr.cap);
    }
}
