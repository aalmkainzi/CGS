#include "test_common.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

typedef struct Broken { int x; } Broken;

static CGS_Error broken_tostr(CGS_Writer *dst, [[maybe_unused]] Broken b, [[maybe_unused]] CGS_StrView spec)
{
    cgs_append(dst, "part");
    return (CGS_Error){CGS_BAD_RANGE};
}

#define CGS_ADD_TOSTR Broken, broken_tostr
#include "cgs.h"

#define CHECK_TOSTR(value, printf_spec) \
do { \
    char got[64] = "old"; \
    char want[64]; \
    snprintf(want, sizeof want, printf_spec, value); \
    ASSERT_EQ(cgs_tostr(got, value).ec, CGS_OK); \
    ASSERT_TRUE(strcmp(got, want) == 0); \
} while(0)

void test_tostr() {
    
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
    
    TEST("cgs_tostr: float (positive)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(30);
        float val = 123.456f;
        CGS_Error err = cgs_tostr(&dstr, val);
        ASSERT_EQ(err.ec, CGS_OK);
        char expected_float[30];
        sprintf(expected_float, "%g", val);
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
        sprintf(expected_float, "%g", val);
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
        sprintf(expected_float, "%g", val);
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
        sprintf(expected_double, "%g", val);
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
        sprintf(expected_double, "%g", val);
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
    
    TEST("cgs_tostr: double uses %g formatting, around where it switches to an exponent");
    {
        CHECK_TOSTR(0.0001, "%g");
        CHECK_TOSTR(0.00001, "%g");
        CHECK_TOSTR(-0.00001234, "%g");
        CHECK_TOSTR(100000.0, "%g");
        CHECK_TOSTR(999999.0, "%g");
        CHECK_TOSTR(999999.5, "%g");
        CHECK_TOSTR(1000000.0, "%g");
        CHECK_TOSTR(-1234567.0, "%g");
    }

    TEST("cgs_tostr: float uses %g formatting, around where it switches to an exponent");
    {
        CHECK_TOSTR(0.0001f, "%g");
        CHECK_TOSTR(0.00001f, "%g");
        CHECK_TOSTR(100000.0f, "%g");
        CHECK_TOSTR(1000000.0f, "%g");
        CHECK_TOSTR(-1234567.0f, "%g");
    }

    TEST("cgs_tostr: limits of float and double");
    {
        CHECK_TOSTR(FLT_MAX, "%g");
        CHECK_TOSTR(-FLT_MAX, "%g");
        CHECK_TOSTR(FLT_MIN, "%g");
        CHECK_TOSTR(DBL_MAX, "%g");
        CHECK_TOSTR(-DBL_MAX, "%g");
        CHECK_TOSTR(DBL_MIN, "%g");
    }

    TEST("cgs_tostr: negative zero, infinity and NaN");
    {
        CHECK_TOSTR(-0.0, "%g");
        CHECK_TOSTR(-0.0f, "%g");
        CHECK_TOSTR((float)INFINITY, "%g");
        CHECK_TOSTR((float)-INFINITY, "%g");
        CHECK_TOSTR((double)INFINITY, "%g");
        CHECK_TOSTR((double)-INFINITY, "%g");
        CHECK_TOSTR((float)NAN, "%g");
        CHECK_TOSTR((double)NAN, "%g");
    }

    TEST("cgs_tostr: bool is written as true or false");
    {
        char buf[16] = "old contents";
        bool yes = true;
        bool no  = false;
        ASSERT_EQ(cgs_tostr(buf, yes).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "true");
        ASSERT_EQ(cgs_tostr(buf, no).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "false");
        ASSERT_EQ(cgs_tostr(buf, (bool)42).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "true");
    }

    TEST_EMPTY_WRITE("cgs_tostr", cgs_tostr(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_tostr", cgs_tostr(&d, ""));

    FOR_EACH_GROWABLE("cgs_tostr: every mutstr_t type, clears dst", "old",
        ASSERT_EQ(cgs_tostr(dst, -123456).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "-123456"));
        ASSERT_EQ(cgs_chars(dst)[7], '\0'));

    FOR_EACH_ANYSTR("cgs_tostr: every anystr_t type", "hello",
        char b[16] = "old contents";
        ASSERT_EQ(cgs_tostr(b, s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "hello")));

    TEST("cgs_tostr: limits of every integer type");
    {
        CHECK_TOSTR((short)SHRT_MIN, "%hd");
        CHECK_TOSTR((short)SHRT_MAX, "%hd");
        CHECK_TOSTR((unsigned short)USHRT_MAX, "%hu");
        CHECK_TOSTR(INT_MIN, "%d");
        CHECK_TOSTR(UINT_MAX, "%u");
        CHECK_TOSTR(LONG_MIN, "%ld");
        CHECK_TOSTR(LONG_MAX, "%ld");
        CHECK_TOSTR(ULONG_MAX, "%lu");
        CHECK_TOSTR(LLONG_MIN, "%lld");
        CHECK_TOSTR(ULLONG_MAX, "%llu");
    }

    TEST("cgs_tostr: char and unsigned char are written as characters");
    {
        char          buf[16] = "old";
        char          c = 'a';
        unsigned char u = 'Z';
        ASSERT_EQ(cgs_tostr(buf, c).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "a");
        ASSERT_EQ(cgs_tostr(buf, u).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "Z");
        ASSERT_EQ(cgs_tostr(buf, (char)'7').ec, CGS_OK);
        ASSERT_STR_EQ(buf, "7");
    }

    TEST("cgs_tostr: signed char and a character constant (an int) are written as decimals");
    {
        char buf[16] = "old";
        ASSERT_EQ(cgs_tostr(buf, (signed char)-5).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "-5");
        ASSERT_EQ(cgs_tostr(buf, (signed char)65).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "65");
        ASSERT_EQ(cgs_tostr(buf, 'a').ec, CGS_OK);
        ASSERT_STR_EQ(buf, "97");
    }

    TEST("cgs_tostr: user type with a registered tostr");
    {
        char buf[16] = "old contents";
        Point p = {3, -4};
        ASSERT_EQ(cgs_tostr(buf, p).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "(3, -4)");
    }

    TEST("cgs_tostr: returns the error of the tostr, dst was cleared first");
    {
        char buf[16] = "old contents";
        Broken b = {0};
        ASSERT_EQ(cgs_tostr(buf, b).ec, CGS_BAD_RANGE);
        ASSERT_STR_EQ(buf, "part");
    }

    TEST("cgs_tostr: too small fills dst to its capacity");
    {
        GUARDED_STRBUF(sb, mem, 5, "old");
        cgs_tostr(&sb, "hello world");
        ASSERT_STR_EQ(&sb, "hell");
        ASSERT_TRUE(guard_ok(mem, 5));
    }

    TEST("cgs_tostr: char pointers have a capacity of their length + 1");
    {
        char          buf[16]  = "hello";
        unsigned char ubuf[16] = "hello";
        char          *p  = buf;
        unsigned char *up = ubuf;
        ASSERT_EQ(cgs_tostr(p, 12345).ec, CGS_OK);
        cgs_tostr(up, "longer text");
        ASSERT_STR_EQ(buf, "12345");
        ASSERT_STR_EQ(ubuf, "longe");
    }
}
