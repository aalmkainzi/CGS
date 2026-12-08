#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_tostr() {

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
    
    TEST("cgs_tostr: integer boundary values (INT_MAX)");;;
    {
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_tostr(&dstr, INT_MAX);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_int_max[32]; // Max 2^31-1 is 10 digits, plus sign and null. 32 is safe.
        sprintf(expected_int_max, "%d", INT_MAX);
        ASSERT_TRUE(cgs_equal(&dstr, expected_int_max));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: integer boundary values (INT_MIN)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        CGS_Error err = cgs_tostr(&dstr, INT_MIN);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_int_min[32]; // Max -2^31 is 10 digits, plus sign and null. 32 is safe.
        sprintf(expected_int_min, "%d", INT_MIN);
        ASSERT_TRUE(cgs_equal(&dstr, expected_int_min));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: zero");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_tostr(&dstr, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "0"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: positive integer");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_tostr(&dstr, 12345);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "12345"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: negative integer");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_tostr(&dstr, -6789);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "-6789"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: long long boundary values (LLONG_MAX)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        CGS_Error err = cgs_tostr(&dstr, LLONG_MAX);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_llong_max[64]; // Long long can be up to 19 digits + sign. 64 is very safe.
        sprintf(expected_llong_max, "%lld", LLONG_MAX);
        ASSERT_TRUE(cgs_equal(&dstr, expected_llong_max));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: unsigned int (UINT_MAX)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        CGS_Error err = cgs_tostr(&dstr, UINT_MAX);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_uint_max[32];
        sprintf(expected_uint_max, "%u", UINT_MAX);
        ASSERT_TRUE(cgs_equal(&dstr, expected_uint_max));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: unsigned long long (ULLONG_MAX)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        CGS_Error err = cgs_tostr(&dstr, ULLONG_MAX);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_ullong_max[64];
        sprintf(expected_ullong_max, "%llu", ULLONG_MAX);
        ASSERT_TRUE(cgs_equal(&dstr, expected_ullong_max));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: float (positive)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        float val = 123.456f;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_float[30];
        sprintf(expected_float, "%.6g", val); // Use appropriate precision for floats
        ASSERT_TRUE(cgs_equal(&dstr, expected_float));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: float (negative)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        float val = -987.65f;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_float[30];
        sprintf(expected_float, "%.6g", val);
        ASSERT_TRUE(cgs_equal(&dstr, expected_float));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: float zero");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        float val = 0.0f;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_float[30];
        sprintf(expected_float, "%.6g", val);
        ASSERT_TRUE(cgs_equal(&dstr, expected_float));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: double (positive)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        double val = 12345.67890123;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_double[50];
        sprintf(expected_double, "%g", val); // Use appropriate precision for doubles
        ASSERT_TRUE(cgs_equal(&dstr, expected_double));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: double (negative)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        double val = -98765.43210987;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_double[50];
        sprintf(expected_double, "%g", val);
        ASSERT_TRUE(cgs_equal(&dstr, expected_double));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: double zero");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        double val = 0.0;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_double[30];
        sprintf(expected_double, "%.12g", val);
        ASSERT_TRUE(cgs_equal(&dstr, expected_double));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tostr: buffer too small for integer");;;
    {
        char backing[3]; // Can hold "12" + null terminator
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 3);
        cgs_clear(&sb);
        CGS_Error err = cgs_tostr(&sb, 123456); // Requires more than 2 characters + null
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_tostr: buffer too small for double");;;
    {
        char backing[5]; // Can hold "0.0" + null. Try to fit something bigger.
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 5);
        cgs_clear(&sb);
        CGS_Error err = cgs_tostr(&sb, 123.456);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    // You could add tests for:
    // - Scientific notation for very large/small floats/doubles if your cgs_tostr supports it.
    // - Special float values: INFINITY, -INFINITY, NaN (if cgs_tostr handles them gracefully).
    
    TEST("cgs_print: multiple arguments (concatenation)");;;
    {
        CGS_StrBuf sb = {0};
        cgs_tostr_many(&sb, 123, " ", "test", " ", cgs_nfmt(456.78f, 'f', 2), "!", -99);
        ASSERT_TRUE(cgs_equal(sb, ""));
    }
    
    TEST("cgs_print: multiple arguments (concatenation)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        cgs_tostr_many(&dstr, 123, " ", "test", " ", cgs_nfmt(456.78f, 'f', 2), "!", -99);
        ASSERT_TRUE(cgs_equal(&dstr, "123 test 456.78!-99"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_print: multiple arguments, buffer too small");;;
    {
        char backing[10];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 10);
        cgs_clear(&sb);
        cgs_tostr_many(&sb, 1, " ", "long_string_here");
        ASSERT_TRUE(cgs_equal(sb, "1 long_st"));
    }
    
    TEST("cgs_nfmt: various format characters");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        // Test hex, octal, etc.
        cgs_tostr(&dstr, cgs_nfmt(255, 'x'));
        ASSERT_TRUE(cgs_equal(dstr, "ff"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_nfmt: integer decimal (signed/unsigned)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        cgs_tostr_many(&dstr, cgs_nfmt(0, 'd'), " ", cgs_nfmt(-123, 'd'), " ", cgs_nfmt(2147483647, 'd'));
        ASSERT_TRUE(cgs_equal(&dstr, "0 -123 2147483647"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: integer hexadecimal (x/X)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(20);
        cgs_tostr(&dstr, cgs_nfmt(255, 'x'));
        ASSERT_TRUE(cgs_equal(&dstr, "ff"));
        
        cgs_clear(&dstr);
        cgs_tostr(&dstr, cgs_nfmt(4095, 'X'));
        ASSERT_TRUE(cgs_equal(&dstr, "FFF"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_nfmt: integer octal and binary");;;
    {
        CGS_DStr dstr = cgs_dstr_init(20);
        cgs_tostr_many(&dstr, cgs_nfmt(8, 'o'), " ", cgs_nfmt(5, 'b'));
        // 8 in octal is 10, 5 in binary is 101
        ASSERT_TRUE(cgs_equal(&dstr, "10 101"));
        cgs_dstr_deinit(&dstr);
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
    
    TEST("cgs_nfmt: integer limits and zero");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        long long max_val = 9223372036854775807LL;
        cgs_tostr_many(&dstr, cgs_nfmt(0, 'x'), " ", cgs_nfmt(max_val, 'd'));
        ASSERT_TRUE(cgs_equal(&dstr, "0 9223372036854775807"));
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
    
    TEST("cgs_tostr_many: complex mixed types");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        int hex_val = 0xDEAD;
        float pi = 3.14159f;
        cgs_tostr_many(&dstr, "Hex: ", cgs_nfmt(hex_val, 'X'), ", Pi: ", cgs_nfmt(pi, 'g', 3), ", Bin: ", cgs_nfmt(7, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "Hex: DEAD, Pi: 3.14, Bin: 111"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_nfmt (binary): basic and zero");;;
    {
        CGS_DStr dstr = cgs_dstr_init(20);
        // Zero is a common edge case
        cgs_tostr(&dstr, cgs_nfmt(0, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "0"));
        
        cgs_clear(&dstr);
        // Small powers of 2
        cgs_tostr_many(&dstr, cgs_nfmt(1, 'b'), ",", cgs_nfmt(2, 'b'), ",", cgs_nfmt(4, 'b'), ",", cgs_nfmt(8, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "1,10,100,1000"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_nfmt (octal): basic and zero");;;
    {
        CGS_DStr dstr = cgs_dstr_init(20);
        cgs_tostr(&dstr, cgs_nfmt(0, 'o'));
        ASSERT_TRUE(cgs_equal(&dstr, "0"));
        
        cgs_clear(&dstr);
        // Standard octal transitions
        cgs_tostr_many(&dstr, cgs_nfmt(7, 'o'), ",", cgs_nfmt(8, 'o'), ",", cgs_nfmt(16, 'o'));
        ASSERT_TRUE(cgs_equal(&dstr, "7,10,20"));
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
