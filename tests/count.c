#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_count
// ============================================================================

void test_count() {
    TEST("cgs_count: basic count");;;
    {
        unsigned int n = cgs_count("banana", "a");
        ASSERT_TRUE(n == 3);
    }
    
    TEST("cgs_count: non-overlapping logic");;;
    {
        // "aa" appears in "aaaaa" at:
        // [aa] [aa] a  <- Non-overlapping (2)
        //  a [aa] [aa] <- Non-overlapping alternative
        // Standard behavior is to consume the first match and move on.
        unsigned int n = cgs_count("aaaaa", "aa");
        ASSERT_TRUE(n == 2);
    }
    
    TEST("cgs_count: no matches");;;
    {
        unsigned int n = cgs_count("abc", "z");
        ASSERT_TRUE(n == 0);
    }
    
    TEST("cgs_count: empty needle (Interstitial Gaps)");;;
    {
        // "abc" has gaps: ^ a ^ b ^ c ^ 
        // Index:        0 1 1 2 2 3 3
        // Most modern libs (Python, Go, etc.) count len + 1
        unsigned int n = cgs_count("abc", "");
        ASSERT_TRUE(n == 4);
    }
    
    TEST("cgs_count: empty haystack");;;
    {
        // "" contains one ""
        ASSERT_TRUE(cgs_count("", "") == 1);
        // "" contains zero "a"
        ASSERT_TRUE(cgs_count("", "a") == 0);
    }
    
    TEST("cgs_count: needle is haystack");;;
    {
        ASSERT_TRUE(cgs_count("test", "test") == 1);
    }
    
    TEST("cgs_count: needle overlaps but is not identical");;;
    {
        // count "ababa" in "abababa"
        // [ababa] ba -> 1 match
        unsigned int n = cgs_count("abababa", "ababa");
        ASSERT_TRUE(n == 1);
    }
    
    TEST("cgs_count: needle longer than haystack");;;
    {
        char hay[] = "ab";
        char needle[] = "abcdef";
        ASSERT_EQ(cgs_count(hay, needle), 0);
    }
    
    TEST("cgs_count: many occurrences");;;
    {
        char hay[] = "a a a a a a a a a a";
        char needle[] = "a";
        ASSERT_EQ(cgs_count(hay, needle), 10);
    }

    FOR_EACH_ANYSTR("cgs_count: every anystr_t type as hay", "a--b-c",
        ASSERT_EQ(cgs_count(s, "-"), 3);
        ASSERT_EQ(cgs_count(s, "--"), 1);
        ASSERT_EQ(cgs_count(s, '-'), 3);
        ASSERT_EQ(cgs_count(s, ""), 7));

    FOR_EACH_ANYSTR("cgs_count: every anystr_t type as needle", "ab",
        ASSERT_EQ(cgs_count("abcabab", s), 3));

    TEST("cgs_count: doc examples");
    {
        ASSERT_EQ(cgs_count("aaaa", "aa"), 2);
        ASSERT_EQ(cgs_count("a,b,c", ','), 2);
    }

    TEST("cgs_count: char needle");
    {
        char c = 'l';
        ASSERT_EQ(cgs_count("hello world", c), 3);
        ASSERT_EQ(cgs_count("aaaa", 'a'), 4);
        ASSERT_EQ(cgs_count("hello", 'x'), 0);
        ASSERT_EQ(cgs_count("hello", 'L'), 0);
        ASSERT_EQ(cgs_count("", 'x'), 0);
        ASSERT_EQ(cgs_count("\xff" "a\xff", '\xff'), 2);
    }

    TEST("cgs_count: does not look past the end of a view");
    {
        CGS_StrView v = cgs_strv("a,b,c,d", 0, 4);
        ASSERT_EQ(cgs_count(v, ","), 2);
        ASSERT_EQ(cgs_count(v, ','), 2);
        ASSERT_EQ(cgs_count(v, ",c"), 0);
        ASSERT_EQ(cgs_count(v, ""), 5);
    }

}
