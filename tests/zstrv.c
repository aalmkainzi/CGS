#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_zstrv()
{
    /* ════════════════════════════════════════════════════════════
     * Construction
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: from a string literal, default begin=0");
    {
        CGS_ZStrView z = cgs_zstrv("hello");
        ASSERT_TRUE(cgs_len(z) == 5);
        ASSERT_TRUE(cgs_equal(z, "hello"));
    }
    
    TEST("cgs_zstrv: explicit begin=0 matches the default");
    {
        CGS_ZStrView a = cgs_zstrv("hello");
        CGS_ZStrView b = cgs_zstrv("hello", 0);
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_zstrv: begin offset yields a suffix");
    {
        CGS_ZStrView z = cgs_zstrv("hello, world", 7);
        ASSERT_TRUE(cgs_equal(z, "world"));
        ASSERT_TRUE(cgs_len(z) == 5);
    }
    
    TEST("cgs_zstrv: begin == len yields an empty view");
    {
        CGS_ZStrView z = cgs_zstrv("abc", 3);
        ASSERT_TRUE(cgs_len(z) == 0);
        ASSERT_TRUE(cgs_equal(z, ""));
    }
    
    TEST("cgs_zstrv: from an empty string");
    {
        CGS_ZStrView z = cgs_zstrv("");
        ASSERT_TRUE(cgs_len(z) == 0);
        ASSERT_TRUE(cgs_equal(z, ""));
    }
    
    /* ════════════════════════════════════════════════════════════
     * Null termination guarantee
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: empty view is null terminated");
    {
        CGS_ZStrView z = cgs_zstrv("abc", 3);
        ASSERT_TRUE(cgs_chars(z)[0] == '\0');
    }
    
    /* ════════════════════════════════════════════════════════════
     * Aliasing / independence
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: view reflects later mutation of the source buffer");
    {
        char arr[] = "hello, world";
        CGS_ZStrView z = cgs_zstrv(arr, 7);
        ASSERT_TRUE(cgs_equal(z, "world"));
        arr[7] = 'W';
        ASSERT_TRUE(cgs_equal(z, "World"));
    }

    FOR_EACH_ZSTR("cgs_zstrv: every zstr_t type, both overloads", "hello",
        CGS_ZStrView whole = cgs_zstrv(s);
        CGS_ZStrView from  = cgs_zstrv(s, 2);
        ASSERT_TRUE(strcmp(cgs_chars(whole), "hello") == 0);
        ASSERT_TRUE(strcmp(cgs_chars(from), "llo") == 0);
        ASSERT_EQ(cgs_len(from), 3);
        ASSERT_TRUE(cgs_chars(whole) == cgs_chars(s));
        ASSERT_TRUE(cgs_chars(from) == cgs_chars(s) + 2));
}
