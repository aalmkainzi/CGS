#include "test_common.h"

// ============================================================================
// cgs_tostr_len
// ============================================================================

void test_tostr_len() {
    TEST("cgs_tostr_len: scalar types");;;
    {
        // Integers
        ASSERT_EQ(cgs_tostr_len(0), 1);      // "0"
        ASSERT_EQ(cgs_tostr_len(123), 3);    // "123"
        ASSERT_EQ(cgs_tostr_len(-45), 3);    // "-45"
        
        // Floats (default precision 6)
        // 3.140000 -> 8 chars
        ASSERT_EQ(cgs_tostr_len(3.14), (unsigned int) snprintf(0,0,"%g",3.14)); 
        
        // Booleans
        ASSERT_EQ(cgs_tostr_len(true), 4);   // "true"
    }

    TEST("cgs_tostr_p_len: string and pointer types");;;
    {
        int val = 1024;
        ASSERT_EQ(cgs_tostr_p_len(&val), 4); // "1024"
        
        CGS_StrView sv = cgs_strv("hello world");
        ASSERT_EQ(cgs_tostr_p_len(&sv), 11);
        
        CGS_DStr ds = cgs_dstr_init_from("test");
        ASSERT_EQ(cgs_tostr_p_len(&ds), 4);
        cgs_dstr_deinit(&ds);
    }

    TEST("cgs_tostr_len: formatters (cgs_nfmt/arrfmt)");;;
    {
        // cgs_nfmt(255, 'X') -> "FF"
        ASSERT_EQ(cgs_tostr_len(cgs_nfmt(255, 'X')), 2);
        
        int arr[] = {1, 2, 3};
        
        ASSERT_EQ(cgs_tostr_len(cgs_arrfmt(arr, 3)), strlen("{1, 2, 3}"));
    }

    TEST("cgs_tostr_len: large values");;;
    {
        // 18446744073709551615 is 20 digits
        unsigned long long ull = 18446744073709551615ULL;
        ASSERT_EQ(cgs_tostr_len(ull), 20);
    }

    TEST("cgs_tostr_len: string types");
    {
        char mem[16] = "hello";
        char *p = mem;
        const char *cp = "hello";
        unsigned char umem[16] = "hello";
        unsigned char *up = umem;
        const unsigned char *cup = umem;
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        const CGS_StrBuf *csb = &sb;
        CGS_DStr d = cgs_dstr_init_from("hello");
        const CGS_DStr *cd = &d;
        ASSERT_EQ(cgs_tostr_len("hello"), 5);
        ASSERT_EQ(cgs_tostr_len(""), 0);
        ASSERT_EQ(cgs_tostr_len(p), 5);
        ASSERT_EQ(cgs_tostr_len(cp), 5);
        ASSERT_EQ(cgs_tostr_len(up), 5);
        ASSERT_EQ(cgs_tostr_len(cup), 5);
        ASSERT_EQ(cgs_tostr_len(cgs_strv(mem, 1, 3)), 2);
        ASSERT_EQ(cgs_tostr_len(cgs_zstrv(mem, 2)), 3);
        ASSERT_EQ(cgs_tostr_len(sb), 5);
        ASSERT_EQ(cgs_tostr_len(&sb), 5);
        ASSERT_EQ(cgs_tostr_len(csb), 5);
        ASSERT_EQ(cgs_tostr_len(d), 5);
        ASSERT_EQ(cgs_tostr_len(&d), 5);
        ASSERT_EQ(cgs_tostr_len(cd), 5);
        ASSERT_EQ(cgs_tostr_len(cgs_mutstr_ref(mem)), 5);
        cgs_dstr_deinit(&d);
    }

    FOR_EACH_ANYSTR("cgs_tostr_len: every anystr_t type", "hello",
        ASSERT_EQ(cgs_tostr_len(s), 5));

    TEST("cgs_tostr_len: char and unsigned char are one character long");
    {
        ASSERT_EQ(cgs_tostr_len((char)'a'), 1);
        ASSERT_EQ(cgs_tostr_len((unsigned char)'Z'), 1);
        ASSERT_EQ(cgs_tostr_len((signed char)-100), 4); // "-100"
    }

    TEST("cgs_tostr_len: user types");
    {
        Point p = {10, -2};
        Tagged t = {7};
        ASSERT_EQ(cgs_tostr_len(p), 8);
        ASSERT_EQ(cgs_tostr_len(t), 4);
    }

    TEST("cgs_tostr_len: is the length cgs_tostr writes");
    {
        char buf[64];
        cgs_tostr(buf, -0.125);
        ASSERT_EQ(cgs_tostr_len(-0.125), cgs_len(buf));
        cgs_tostr(buf, 2.5f);
        ASSERT_EQ(cgs_tostr_len(2.5f), cgs_len(buf));
        cgs_tostr(buf, LLONG_MIN);
        ASSERT_EQ(cgs_tostr_len(LLONG_MIN), cgs_len(buf));
    }

    TEST("cgs_tostr_len: does not write to stdout");
    {
        char out[16];
        int saved = capture_stdout_begin();
        unsigned int n = cgs_tostr_len("hello");
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(n, 5);
        ASSERT_EQ(out[0], '\0');
    }
}
