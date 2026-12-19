#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for cgs_strv
// ============================================================================

void test_strv() {
    TEST("cgs_strv: empty range");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 2, 2);
        ASSERT_EQ(cgs_len(sv), 0);
    }
    
    TEST("cgs_strv: single character");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 1, 2);
        ASSERT_EQ(cgs_len(sv), 1);
        ASSERT_EQ(sv.chars[0], 'e');
    }

    FOR_EACH_ANYSTR("cgs_strv: every anystr_t type, all three overloads", "hello",
        CGS_StrView whole = cgs_strv(s);
        CGS_StrView from  = cgs_strv(s, 2);
        CGS_StrView range = cgs_strv(s, 1, 3);
        ASSERT_TRUE(cgs_equal(whole, "hello"));
        ASSERT_TRUE(cgs_equal(from, "llo"));
        ASSERT_TRUE(cgs_equal(range, "el"));
        ASSERT_TRUE(from.chars == whole.chars + 2);
        ASSERT_TRUE(range.chars == whole.chars + 1));

    FOR_EACH_ZSTR("cgs_strv: every zstr_t type, the view points into src", "hello",
        ASSERT_TRUE(cgs_strv(s).chars == cgs_chars(s)));

    TEST("cgs_strv: begin and end at the limits");
    {
        char buf[] = "test";
        ASSERT_STR_EQ(cgs_strv(buf, 0), "test");
        ASSERT_EQ(cgs_len(cgs_strv(buf, 4)), 0);
        ASSERT_TRUE(cgs_strv(buf, 4).chars == buf + 4);
        ASSERT_EQ(cgs_len(cgs_strv(buf, 0, 0)), 0);
        ASSERT_EQ(cgs_len(cgs_strv(buf, 4, 4)), 0);
    }

    TEST("cgs_strv: empty src");
    {
        ASSERT_EQ(cgs_len(cgs_strv("")), 0);
        ASSERT_EQ(cgs_len(cgs_strv("", 0)), 0);
        ASSERT_EQ(cgs_len(cgs_strv("", 0, 0)), 0);
    }

    TEST("cgs_strv: changes to src are seen through the view");
    {
        char buf[] = "test";
        CGS_StrView v = cgs_strv(buf, 1, 3);
        buf[1] = 'x';
        ASSERT_STR_EQ(v, "xs");
    }
}
