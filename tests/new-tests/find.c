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
    
    TEST("cgs_find: match at start and end");;;
    {
        char hay[] = "bracket";
        auto start = cgs_find(hay, "b");
        auto end = cgs_find(hay, "t");
        
        ASSERT_TRUE(start.err.ec == CGS_OK);
        ASSERT_EQ(start.val, 0);
        ASSERT_TRUE(end.err.ec == CGS_OK);
        ASSERT_EQ(end.val, 6);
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
    
    /* --- cgs_trim_view --- */
    
    TEST("cgs_trim_view: no whitespace");;;
    {
        char s[] = "hello";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[0]);
    }
    
    TEST("cgs_trim_view: leading spaces");;;
    {
        char s[] = "   hello";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[3]);
    }
    
    TEST("cgs_trim_view: trailing spaces");;;
    {
        char s[] = "hello   ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[0]);
    }
    
    TEST("cgs_trim_view: leading and trailing spaces");;;
    {
        char s[] = "  hello  ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[2]);
    }
    
    TEST("cgs_trim_view: interior whitespace is preserved");;;
    {
        char s[] = "  hello world  ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 11 && v.chars == &s[2]);
    }
    
    TEST("cgs_trim_view: only spaces");;;
    {
        char s[] = "     ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 0);
    }
    
    TEST("cgs_trim_view: empty string");;;
    {
        char s[] = "";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 0);
    }
    
    TEST("cgs_trim_view: empty string");;;
    {
        char s[] = " \t\n";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 0);
    }
    
    TEST("cgs_trim_view: single non-whitespace character");;;
    {
        char s[] = "x";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 1 && v.chars == &s[0]);
    }
    
    TEST("cgs_trim_view: single space");;;
    {
        char s[] = " ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 0 && v.chars == s + 1);
    }
    
    TEST("cgs_trim_view: leading tab");;;
    {
        char s[] = "\thello";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[1]);
    }
    
    TEST("cgs_trim_view: trailing newline");;;
    {
        char s[] = "hello\n";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[0]);
    }
    
    TEST("cgs_trim_view: mixed whitespace characters on both sides");;;
    {
        char s[] = " \t\n hello \r\n";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 5 && v.chars == &s[4]);
    }
    
    TEST("cgs_trim_view: accepts CGS_StrView");;;
    {
        CGS_StrView src = cgs_strv("  hi  ");
        CGS_StrView v = cgs_trim_view(src);
        ASSERT_TRUE(v.len == 2);
    }
    
    TEST("cgs_trim_view: accepts CGS_DStr");;;
    {
        CGS_DStr d = cgs_dstr_init_from("  hi  ");
        CGS_StrView v = cgs_trim_view(d);
        ASSERT_TRUE(v.len == 2);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_trim_view: result points into original buffer, not a copy");;;
    {
        char s[] = "  abc  ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.chars == &s[2]);
    }
    
    TEST("cgs_trim_view: only spaces");;;
    {
        char s[] = "   ";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 0 && v.chars == s + 3);
    }
    
    /* --- cgs_trim --- */
    
    TEST("cgs_trim: no whitespace");;;
    {
        char s[64] = "hello";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: leading spaces");;;
    {
        char s[64] = "   hello";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello") == 0);
        ASSERT_TRUE(cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: trailing spaces");;;
    {
        char s[64] = "hello   ";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: leading and trailing spaces");;;
    {
        char s[64] = "  hello  ";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(s, "hello"));
        ASSERT_TRUE( cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: all whitespace");;;
    {
        // A string of 4 spaces. Length is 4.
        // Buffer is exactly large enough for 4 chars + null (5 bytes).
        char s[5] = "    "; 
        
        // Logic execution:
        // 1. begin will become 4 (it hits the end of the string).
        // 2. end will stay 4 (the loop 'end > begin' will never execute).
        // 3. len = 4 - 4 = 0.
        // 4. memmove(s, s + 4, 4);  <-- BUG HERE
        
        // This memmove will try to read 4 bytes starting from index 4.
        // Index 4 is '\0', but indices 5, 6, and 7 are OUTSIDE the array 's[5]'.
        
        CGS_Error e = cgs_trim(s);
        
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(s, ""));
        ASSERT_TRUE(cgs_len(s) == 0);
    }
    
    TEST("cgs_trim: interior whitespace is preserved");;;
    {
        char s[64] = "  hello world  ";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello world") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: only spaces");;;
    {
        char s[64] = "     ";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: empty string");;;
    {
        char s[64] = "";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: single non-whitespace character");;;
    {
        char s[64] = "x";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "x") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: single space");;;
    {
        char s[64] = " ";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: leading tab");;;
    {
        char s[64] = "\thello";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: trailing newline");;;
    {
        char s[64] = "hello\n";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: mixed whitespace on both sides");;;
    {
        char s[64] = " \t\n hello \r\n";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(s, "hello") == 0 && cgs_chars(s) == p);
    }
    
    TEST("cgs_trim: CGS_DStr*");;;
    {
        CGS_DStr d = cgs_dstr_init_from("  hello  ");
        char *p = cgs_chars(d);
        CGS_Error e = cgs_trim(&d);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(d, "hello") && cgs_chars(d) == p);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_trim: CGS_StrBuf*");;;
    {
        char buf[64] = "  hello  ";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, sizeof(buf));
        char *p = cgs_chars(sb);
        CGS_Error e = cgs_trim(&sb);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(sb, "hello") && cgs_chars(sb) == p);
    }
    
    TEST("cgs_trim: CGS_MutStrRef");;;
    {
        char buf[64] = "  hello  ";
        CGS_MutStrRef ref = cgs_mutstr_ref(buf);
        char *p = buf;
        CGS_Error e = cgs_trim(ref);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(strcmp(buf, "hello") == 0 && buf == p);
    }
    
    TEST("cgs_trim: length decreases correctly after trim");;;
    {
        char s[64] = "  hi  ";
        char *p = s;
        CGS_Error e = cgs_trim(s);
        ASSERT_TRUE(e.ec == CGS_OK);
        ASSERT_TRUE(cgs_len(s) == 2 && cgs_chars(s) == p);
    }
}
