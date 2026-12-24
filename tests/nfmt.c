#include "test_common.h"

// ============================================================================
// cgs_nfmt
// Expected strings follow the C printf conversions of the same letter
// ('b' is binary digits, like the other unprefixed integer conversions).
// ============================================================================

#define NFMT_EQ(obj, expected)                     \
do {                                               \
    char nf_buf_[128];                             \
    CGS_Error nf_err_ = cgs_tostr(nf_buf_, obj);   \
    ASSERT_EQ(nf_err_.ec, CGS_OK);                 \
    ASSERT_TRUE(cgs_equal(nf_buf_, expected));     \
    if (!cgs_equal(nf_buf_, expected))             \
        fprintf(stderr, "    got \"%s\", expected \"%s\"\n", nf_buf_, expected); \
} while (0)

void test_nfmt() {
    /* ── integers: 'd' ──────────────────────────────────────────────────── */

    TEST("cgs_nfmt: 'd' zero, positive and negative");
    {
        NFMT_EQ(cgs_nfmt(0, 'd'), "0");
        NFMT_EQ(cgs_nfmt(255, 'd'), "255");
        NFMT_EQ(cgs_nfmt(-42, 'd'), "-42");
    }

    TEST("cgs_nfmt: 'd' int limits");
    {
        NFMT_EQ(cgs_nfmt(INT_MAX, 'd'), "2147483647");
        NFMT_EQ(cgs_nfmt(INT_MIN, 'd'), "-2147483648");
    }

    TEST("cgs_nfmt: 'd' unsigned and long long limits");
    {
        NFMT_EQ(cgs_nfmt(UINT_MAX, 'd'), "4294967295");
        NFMT_EQ(cgs_nfmt(LLONG_MAX, 'd'), "9223372036854775807");
        NFMT_EQ(cgs_nfmt(LLONG_MIN, 'd'), "-9223372036854775808");
        NFMT_EQ(cgs_nfmt(ULLONG_MAX, 'd'), "18446744073709551615");
    }

    TEST("cgs_nfmt: 'd' short");
    {
        short s = -5;
        NFMT_EQ(cgs_nfmt(s, 'd'), "-5");
    }

    /* ── integers: 'x' / 'X' ────────────────────────────────────────────── */

    TEST("cgs_nfmt: 'x' lowercase hex");
    {
        NFMT_EQ(cgs_nfmt(255, 'x'), "ff");
        NFMT_EQ(cgs_nfmt(0, 'x'), "0");
        NFMT_EQ(cgs_nfmt(0xdeadbeefu, 'x'), "deadbeef");
        NFMT_EQ(cgs_nfmt(1LL << 40, 'x'), "10000000000");
    }

    TEST("cgs_nfmt: 'X' uppercase hex");
    {
        NFMT_EQ(cgs_nfmt(255, 'X'), "FF");
        NFMT_EQ(cgs_nfmt(0xabcdefu, 'X'), "ABCDEF");
        NFMT_EQ(cgs_nfmt(ULLONG_MAX, 'X'), "FFFFFFFFFFFFFFFF");
    }

    /* ── integers: 'o' ──────────────────────────────────────────────────── */

    TEST("cgs_nfmt: 'o' octal");
    {
        NFMT_EQ(cgs_nfmt(8, 'o'), "10");
        NFMT_EQ(cgs_nfmt(0, 'o'), "0");
        NFMT_EQ(cgs_nfmt(511, 'o'), "777");
    }

    /* ── integers: 'b' ──────────────────────────────────────────────────── */

    TEST("cgs_nfmt: 'b' binary");
    {
        NFMT_EQ(cgs_nfmt(0, 'b'), "0");
        NFMT_EQ(cgs_nfmt(1, 'b'), "1");
        NFMT_EQ(cgs_nfmt(5, 'b'), "101");
        NFMT_EQ(cgs_nfmt(255, 'b'), "11111111");
        NFMT_EQ(cgs_nfmt(1024u, 'b'), "10000000000");
    }

    TEST("cgs_nfmt: 'b' all bits of an unsigned int");
    {
        NFMT_EQ(cgs_nfmt(UINT_MAX, 'b'), "11111111111111111111111111111111");
    }

    /* ── floating point with precision ──────────────────────────────────── */

    TEST("cgs_nfmt: 'f' with precision");
    {
        NFMT_EQ(cgs_nfmt(3.14159, 'f', 2), "3.14");
        NFMT_EQ(cgs_nfmt(-1.5, 'f', 1), "-1.5");
        NFMT_EQ(cgs_nfmt(0.0, 'f', 3), "0.000");
        NFMT_EQ(cgs_nfmt(1.0 / 3.0, 'f', 10), "0.3333333333");
    }

    TEST("cgs_nfmt: 'f' with precision 0 rounds to an integer");
    {
        NFMT_EQ(cgs_nfmt(3.7, 'f', 0), "4");
        NFMT_EQ(cgs_nfmt(-3.7, 'f', 0), "-4");
    }

    TEST("cgs_nfmt: 'F' with precision");
    {
        NFMT_EQ(cgs_nfmt(2.25, 'F', 2), "2.25");
    }

    TEST("cgs_nfmt: float (not double) with precision");
    {
        float f = 0.5f;
        NFMT_EQ(cgs_nfmt(f, 'f', 2), "0.50");
    }

    TEST("cgs_nfmt: 'e' and 'E' with precision");
    {
        NFMT_EQ(cgs_nfmt(12345.678, 'e', 2), "1.23e+04");
        NFMT_EQ(cgs_nfmt(12345.678, 'E', 2), "1.23E+04");
        NFMT_EQ(cgs_nfmt(0.00012, 'e', 1), "1.2e-04");
    }

    TEST("cgs_nfmt: 'g' and 'G' with precision");
    {
        NFMT_EQ(cgs_nfmt(0.0001, 'g', 3), "0.0001");
        NFMT_EQ(cgs_nfmt(123456789.0, 'g', 3), "1.23e+08");
        NFMT_EQ(cgs_nfmt(123456789.0, 'G', 3), "1.23E+08");
        NFMT_EQ(cgs_nfmt(100.0, 'g', 6), "100");
    }

    TEST("cgs_nfmt: 'a' and 'A' produce hexadecimal floating point");
    {
        char lower[64], upper[64];
        cgs_tostr(lower, cgs_nfmt(1.5, 'a', 1));
        cgs_tostr(upper, cgs_nfmt(1.5, 'A', 1));
        ASSERT_TRUE(cgs_starts_with(lower, "0x"));
        ASSERT_TRUE(cgs_find(lower, 'p').err.ec == CGS_OK);
        ASSERT_TRUE(cgs_starts_with(upper, "0X"));
        ASSERT_TRUE(cgs_find(upper, 'P').err.ec == CGS_OK);
    }

    /* ── floating point without precision ───────────────────────────────── */

    TEST("cgs_nfmt: 'f' without precision keeps the value");
    {
        char buf[64];
        CGS_Error err = cgs_tostr(buf, cgs_nfmt(1.5, 'f'));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_starts_with(buf, "1.5"));
    }

    TEST("cgs_nfmt: 'e' without precision uses an exponent");
    {
        char buf[64];
        cgs_tostr(buf, cgs_nfmt(1500.0, 'e'));
        ASSERT_TRUE(cgs_starts_with(buf, "1.5"));
        ASSERT_TRUE(cgs_find(buf, "e+03").err.ec == CGS_OK);
    }

    TEST("cgs_nfmt: 'E' without precision uses an uppercase exponent");
    {
        char buf[64];
        cgs_tostr(buf, cgs_nfmt(1500.0, 'E'));
        ASSERT_TRUE(cgs_find(buf, "E+03").err.ec == CGS_OK);
    }

    /* ── through other APIs ─────────────────────────────────────────────── */

    TEST("cgs_nfmt: through cgs_sprintf");
    {
        char buf[64];
        CGS_Error err = cgs_sprintf(buf, "%[]|%[]|%[]", cgs_nfmt(255, 'x'), cgs_nfmt(5, 'b'), cgs_nfmt(2.5, 'f', 1));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "ff|101|2.5"));
    }

    TEST("cgs_nfmt: through cgs_appendf to a DStr");
    {
        CGS_DStr s = cgs_dstr_init_from("v=");
        cgs_appendf(&s, "%[]", cgs_nfmt(-10, 'd'));
        ASSERT_TRUE(cgs_equal(&s, "v=-10"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_nfmt: cgs_tostr_len measures the output");
    {
        ASSERT_EQ(cgs_tostr_len(cgs_nfmt(255, 'x')), 2);
        ASSERT_EQ(cgs_tostr_len(cgs_nfmt(255, 'b')), 8);
        ASSERT_EQ(cgs_tostr_len(cgs_nfmt(3.14159, 'f', 3)), 5);
    }

    TEST("cgs_nfmt: into a fixed buffer too small fills it to capacity");
    {
        char buf[4];
        cgs_tostr(buf, cgs_nfmt(255, 'b'));
        ASSERT_TRUE(cgs_equal(buf, "111"));
    }

    TEST("cgs_nfmt: has a registered tostr");
    {
        ASSERT_TRUE(cgs_has_tostr(typeof(cgs_nfmt(1, 'x'))));
        ASSERT_TRUE(cgs_has_tostr(typeof(cgs_nfmt(1.0, 'f', 2))));
    }

    TEST("cgs_nfmt: unsigned int counter writer");
    {
        unsigned int n = 0;
        cgs_append_tostr(&n, cgs_nfmt(4096, 'o'));
        ASSERT_EQ(n, 5); /* 4096 is 10000 in octal */
    }

    TEST("cgs_nfmt: floating point fixed-point (f/F)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        // Test precision and rounding
        cgs_tostr_many(&dstr, cgs_nfmt(3.14159f, 'f', 2), " ", cgs_nfmt(-0.555f, 'f', 1));
        ASSERT_TRUE(cgs_equal(&dstr, "3.14 -0.6"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: scientific notation (e/E)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        cgs_tostr_many(&dstr, cgs_nfmt(1000.0, 'e', 2));
        ASSERT_TRUE(cgs_equal(&dstr, "1.00e+03"));
        
        cgs_clear(&dstr);
        cgs_tostr_many(&dstr, cgs_nfmt(0.001, 'E', 1));
        ASSERT_TRUE(cgs_equal(&dstr, "1.0E-03"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: general format (g/G)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        // 'g' chooses between fixed and scientific based on magnitude
        cgs_tostr_many(&dstr, cgs_nfmt(123.456, 'g', 4));
        ASSERT_TRUE(cgs_equal(&dstr, "123.5")); // 4 significant digits
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: hex-float (a/A)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        cgs_tostr(&dstr, cgs_nfmt(1.0, 'a'));
        // Usually 0x1.0p+0 or similar depending on implementation
        ASSERT_TRUE(cgs_equal(&dstr, "0x1p+0")); 
        
        cgs_clear(&dstr);
        cgs_tostr(&dstr, cgs_nfmt(15.5, 'A'));
        ASSERT_TRUE(cgs_equal(&dstr, "0X1.FP+3"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: high precision and rounding");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        // Test very small float with high precision
        double val = 0.0000123456;
        cgs_tostr_many(&dstr, cgs_nfmt(val, 'f', 8));
        ASSERT_TRUE(cgs_equal(&dstr, "0.00001235"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: unsigned integer limits (binary)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(128);
        
        // uint8_t max (255)
        unsigned char u8_max = 255;
        cgs_tostr(&dstr, cgs_nfmt(u8_max, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "11111111"));
        
        cgs_clear(&dstr);
        // uint64_t max (18,446,744,073,709,551,615)
        unsigned long long u64_max = 0xFFFFFFFFFFFFFFFFULL;
        cgs_tostr(&dstr, cgs_nfmt(u64_max, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "1111111111111111111111111111111111111111111111111111111111111111"));
        
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: unsigned integer limits (octal)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(64);
        
        // uint16_t max (65535)
        unsigned short u16_max = 65535;
        cgs_tostr(&dstr, cgs_nfmt(u16_max, 'o'));
        ASSERT_TRUE(cgs_equal(&dstr, "177777"));
        
        cgs_clear(&dstr);
        // uint32_t max (4294967295)
        unsigned int u32_max = 4294967295U;
        cgs_tostr(&dstr, cgs_nfmt(u32_max, 'o'));
        ASSERT_TRUE(cgs_equal(&dstr, "37777777777"));
        
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: signed negative integers (binary/octal)");;;
    {
        // Note: Standard C behavior for %o and %x is to treat the bits as unsigned.
        // These tests assume your library follows that convention.
        CGS_DStr dstr = cgs_dstr_init(128);
        
        // int8_t -1 (Two's complement: 11111111)
        signed char s8_neg = -1;
        cgs_tostr(&dstr, cgs_nfmt(s8_neg, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "11111111"));
        
        cgs_clear(&dstr);
        // int16_t -1 in octal (Two's complement: 177777)
        short s16_neg = -1;
        cgs_tostr(&dstr, cgs_nfmt(s16_neg, 'o'));
        ASSERT_TRUE(cgs_equal(&dstr, "177777"));
        
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: signed integer limits (decimal vs others)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(128);
        
        // 64-bit Signed Minimum: -9,223,372,036,854,775,808
        long long s64_min = -9223372036854775807LL - 1LL;
        
        // Decimal should show the minus sign
        cgs_tostr(&dstr, cgs_nfmt(s64_min, 'd'));
        ASSERT_TRUE(cgs_equal(&dstr, "-9223372036854775808"));
        
        cgs_clear(&dstr);
        // Binary for signed min (usually 1 followed by 63 zeros)
        cgs_tostr(&dstr, cgs_nfmt(s64_min, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "1000000000000000000000000000000000000000000000000000000000000000"));
        
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: type genericity check");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        
        unsigned char  v1 = 10;
        unsigned short v2 = 20;
        unsigned int   v3 = 30;
        
        // Testing that the macro/generic correctly handles different sizes in one call
        cgs_tostr_many(&dstr, cgs_nfmt(v1, 'b'), " ", cgs_nfmt(v2, 'o'), " ", cgs_nfmt(v3, 'x'));
        // 10=1010(b), 20=24(o), 30=1e(x)
        ASSERT_TRUE(cgs_equal(&dstr, "1010 24 1e"));
        
        cgs_dstr_deinit(&dstr);
    }
}
