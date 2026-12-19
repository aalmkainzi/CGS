#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_find
// ============================================================================

void test_find() {
    // unit tests for a C string library
    TEST("cgs_find: basic match");;;
    {
        char hay[] = "hello world";
        auto r = cgs_find(hay, "world");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_find: needle at very start");;;
    {
        char hay[] = "abcdefghij";
        auto r = cgs_find(hay, "abc");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_find: needle at very end");;;
    {
        char hay[] = "abcdefghij";
        auto r = cgs_find(hay, "hij");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_find: needle equals haystack");;;
    {
        char hay[] = "same";
        auto r = cgs_find(hay, "same");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_find: returns first of several occurrences");;;
    {
        char hay[] = "abcabc";
        auto r = cgs_find(hay, "bc");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_find: overlapping pattern");;;
    {
        char hay[] = "aaaa";
        auto r = cgs_find(hay, "aa");
        // Should find first occurrence
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_find: pattern that almost matches");;;
    {
        char hay[] = "abcabcabd";
        auto r = cgs_find(hay, "abcabd");
        // False start at 0, real match at 3
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_find: empty needle");;;
    {
        char hay[] = "abc";
        auto r = cgs_find(hay, "");
        // Empty needle matches at the start
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_find: empty needle in empty haystack");;;
    {
        char hay[] = "";
        char needle[] = "";
        auto r = cgs_find(hay, needle);
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_find: not found");;;
    {
        auto r = cgs_find("apple", "orange");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND);
    }
    
    TEST("cgs_find: non-empty needle in empty haystack");;;
    {
        char hay[] = "";
        auto r = cgs_find(hay, "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND);
    }
    
    TEST("cgs_find: needle longer than haystack");;;
    {
        auto r1 = cgs_find("short", "much longer needle");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND);
        
        // Haystack is a prefix of the needle
        char hay[] = "ab";
        char needle[] = "abcdef";
        auto r2 = cgs_find(hay, needle);
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND);
    }
    
    TEST("cgs_find: partial match runs off end of haystack");;;
    {
        char hay[] = "hello wor";
        auto r = cgs_find(hay, "world");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND);
    }

    TEST("cgs_find: null checks");;;
    {
        CGS_DStr dstr = cgs_dstr_init();
        ASSERT_TRUE(dstr.chars != NULL);
        auto r = cgs_find(dstr, "");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
        ASSERT_TRUE(cgs_find(dstr, "something").err.ec == CGS_NOT_FOUND);
        ASSERT_TRUE(cgs_equal(dstr, ""));
        ASSERT_TRUE(cgs_starts_with(dstr, ""));
        ASSERT_TRUE(cgs_ends_with(dstr, ""));
        
        ASSERT_FALSE(cgs_starts_with(dstr, "something"));
        
        CGS_StrBuf sb = {0};
        CGS_Error err = cgs_copy(&sb, "hello");
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
        cgs_dstr_deinit(&dstr);
    }

    FOR_EACH_ANYSTR("cgs_find: every anystr_t type as hay", "a-b-c",
        CGS_Result(unsigned) str = cgs_find(s, "b-");
        CGS_Result(unsigned) chr = cgs_find(s, '-');
        CGS_Result(unsigned) none = cgs_find(s, "x");
        ASSERT_TRUE(str.err.ec == CGS_OK && str.val == 2);
        ASSERT_TRUE(chr.err.ec == CGS_OK && chr.val == 1);
        ASSERT_EQ(none.err.ec, CGS_NOT_FOUND));

    FOR_EACH_ANYSTR("cgs_find: every anystr_t type as needle", "lo",
        CGS_Result(unsigned) r = cgs_find("hello", s);
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3));

    TEST("cgs_find: char needle, first of several occurrences");
    {
        CGS_Result(unsigned) r = cgs_find("a,b,c", ',');
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 1);
    }

    TEST("cgs_find: char needle at the start and at the end");
    {
        CGS_Result(unsigned) start = cgs_find("hello", 'h');
        CGS_Result(unsigned) end   = cgs_find("hello", 'o');
        ASSERT_TRUE(start.err.ec == CGS_OK && start.val == 0);
        ASSERT_TRUE(end.err.ec == CGS_OK && end.val == 4);
    }

    TEST("cgs_find: char needle not found");
    {
        ASSERT_EQ(cgs_find("hello", 'x').err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_find("hello", 'H').err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_find("", 'x').err.ec, CGS_NOT_FOUND);
    }

    TEST("cgs_find: char needle from a variable, and a high byte");
    {
        char c = '\xff';
        CGS_Result(unsigned) r = cgs_find("ab\xff", c);
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
    }

    TEST("cgs_find: needle past the end of a view is not found");
    {
        CGS_StrView v = cgs_strv("hello world", 0, 7);
        ASSERT_EQ(cgs_find(v, "world").err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_find(v, 'd').err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_find(v, 'w').err.ec, CGS_OK);
    }

    TEST("cgs_find: index is relative to the start of a view");
    {
        CGS_Result(unsigned) r = cgs_find(cgs_strv("hello world", 6), "r");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
    }
}
