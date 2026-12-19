#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_equal
// ============================================================================

void test_equal() {
    TEST("cgs_equal: both empty");;;
    {
        char a[] = "";
        char b[] = "";
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_equal: one empty, one not");;;
    {
        char a[] = "";
        char b[] = "test";
        ASSERT_FALSE(cgs_equal(a, b));
        ASSERT_FALSE(cgs_equal(b, a));
    }
    
    TEST("cgs_equal: strings differing only in last char");;;
    {
        char a[] = "test1";
        char b[] = "test2";
        ASSERT_FALSE(cgs_equal(a, b));
    }
    
    TEST("cgs_equal: strings with embedded nulls");;;
    {
        char a[5] = {'a', 'b', '\0', 'c', 'd'};
        char b[5] = {'a', 'b', '\0', 'x', 'y'};
        // Should be equal up to first null
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_equal: very long identical strings");;;
    {
        CGS_DStr a = cgs_dstr_init(5000);
        CGS_DStr b = cgs_dstr_init(5000);
        for (int i = 0; i < 4999; i++) {
            cgs_putc(&a, 'x');
            cgs_putc(&b, 'x');
        }
        ASSERT_TRUE(cgs_equal(&a, &b));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
    }

    FOR_EACH_ANYSTR("cgs_equal: every anystr_t type on either side", "hello",
        ASSERT_TRUE(cgs_equal(s, "hello"));
        ASSERT_TRUE(cgs_equal("hello", s));
        ASSERT_TRUE(cgs_equal(s, s));
        ASSERT_FALSE(cgs_equal(s, "hellO"));
        ASSERT_FALSE(cgs_equal("hello!", s)));

    TEST("cgs_equal: one is a prefix of the other");
    {
        ASSERT_FALSE(cgs_equal("hello", "hello world"));
        ASSERT_FALSE(cgs_equal("hello world", "hello"));
    }

    TEST("cgs_equal: differing only in the first char");
    {
        ASSERT_FALSE(cgs_equal("hello", "jello"));
    }

    TEST("cgs_equal: case-sensitive");
    {
        ASSERT_FALSE(cgs_equal("hello", "Hello"));
    }

    TEST("cgs_equal: high bytes");
    {
        unsigned char u[] = {0xff, 0x80, 0};
        ASSERT_TRUE(cgs_equal(u, "\xff\x80"));
        ASSERT_FALSE(cgs_equal(u, "\xff\x81"));
    }

    TEST("cgs_equal: views are compared up to their length, past null bytes");
    {
        char a[] = {'a', '\0', 'b'};
        char b[] = {'a', '\0', 'b'};
        char c[] = {'a', '\0', 'c'};
        CGS_StrView va = {.chars = a, .len = 3};
        CGS_StrView vb = {.chars = b, .len = 3};
        CGS_StrView vc = {.chars = c, .len = 3};
        ASSERT_TRUE(cgs_equal(va, vb));
        ASSERT_FALSE(cgs_equal(va, vc));
        ASSERT_FALSE(cgs_equal(va, "a"));
    }

    TEST("cgs_equal: a DStr from cgs_dstr_init() equals an empty string");
    {
        CGS_DStr d = cgs_dstr_init();
        ASSERT_TRUE(cgs_equal(d, ""));
        ASSERT_TRUE(cgs_equal("", &d));
        ASSERT_TRUE(cgs_equal(d, d));
        ASSERT_FALSE(cgs_equal(d, "x"));
        cgs_dstr_deinit(&d);
    }
}
