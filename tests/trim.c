#include "test_common.h"

// ============================================================================
// cgs_trim_view, cgs_trim
// ============================================================================

void test_trim() {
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

    TEST("cgs_trim_view: empty string");;;
    {
        char s[] = "";
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(v.len == 0);
    }

    TEST("cgs_trim_view: only mixed whitespace");;;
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

    FOR_EACH_ANYSTR("cgs_trim_view: every anystr_t type", "  a b ",
        CGS_StrView v = cgs_trim_view(s);
        ASSERT_TRUE(cgs_equal(v, "a b"));
        ASSERT_TRUE(v.chars == cgs_strv(s).chars + 2));

    FOR_EACH_MUTSTR("cgs_trim: every mutstr_t type", "  a b ",
        ASSERT_EQ(cgs_trim(dst).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "a b"));
        ASSERT_EQ(cgs_chars(dst)[3], '\0'));

    TEST("cgs_trim_view, cgs_trim: every isspace character");
    {
        char buf[32] = " \t\n\v\f\rx \t\n\v\f\r";
        ASSERT_STR_EQ(cgs_trim_view(buf), "x");
        ASSERT_EQ(cgs_trim(buf).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "x");
    }

    TEST("cgs_trim_view, cgs_trim: high bytes and control characters are not whitespace");
    {
        char buf[32] = "\xa0\x01x\x1f\xff";
        ASSERT_STR_EQ(cgs_trim_view(buf), "\xa0\x01x\x1f\xff");
        ASSERT_EQ(cgs_trim(buf).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "\xa0\x01x\x1f\xff");
    }

    TEST("cgs_trim: returns CGS_OK even if the allocator fails");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("  hi  ", &ta.base);
        CGS_DStr none = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        ASSERT_EQ(cgs_trim(&d).ec, CGS_OK);
        ASSERT_EQ(cgs_trim(&none).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hi");
        ASSERT_EQ(cgs_len(&none), 0);
        cgs_dstr_deinit(&d);
        cgs_dstr_deinit(&none);
    }
}
