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

    TEST("cgs_nfmt: through cgs_fmt");
    {
        char buf[64];
        CGS_Error err = cgs_fmt(buf, "%[]|%[]|%[]", cgs_nfmt(255, 'x'), cgs_nfmt(5, 'b'), cgs_nfmt(2.5, 'f', 1));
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
}
