#include "test_common.h"

// ============================================================================
// cgs_has_tostr
// ============================================================================

typedef struct Unregistered { int x; } Unregistered;

typedef struct RegisteredHere { int x; } RegisteredHere;

static CGS_Error registered_here_tostr(CGS_Writer *dst, RegisteredHere r, CGS_StrView spec)
{
    (void)spec;
    return cgs_appendf(dst, "R%[]", r.x);
}

#define CGS_ADD_TOSTR RegisteredHere, registered_here_tostr
#include "cgs.h"

void test_has_tostr() {
    TEST("cgs_has_tostr: signed integer types");
    {
        ASSERT_TRUE(cgs_has_tostr(short));
        ASSERT_TRUE(cgs_has_tostr(int));
        ASSERT_TRUE(cgs_has_tostr(long));
        ASSERT_TRUE(cgs_has_tostr(long long));
    }

    TEST("cgs_has_tostr: unsigned integer types");
    {
        ASSERT_TRUE(cgs_has_tostr(unsigned short));
        ASSERT_TRUE(cgs_has_tostr(unsigned int));
        ASSERT_TRUE(cgs_has_tostr(unsigned long));
        ASSERT_TRUE(cgs_has_tostr(unsigned long long));
    }

    TEST("cgs_has_tostr: float and double");
    {
        ASSERT_TRUE(cgs_has_tostr(float));
        ASSERT_TRUE(cgs_has_tostr(double));
    }

    TEST("cgs_has_tostr: C string pointer types");
    {
        ASSERT_TRUE(cgs_has_tostr(char *));
        ASSERT_TRUE(cgs_has_tostr(const char *));
        ASSERT_TRUE(cgs_has_tostr(unsigned char *));
        ASSERT_TRUE(cgs_has_tostr(const unsigned char *));
    }

    TEST("cgs_has_tostr: library string types");
    {
        ASSERT_TRUE(cgs_has_tostr(CGS_StrView));
        ASSERT_TRUE(cgs_has_tostr(CGS_ZStrView));
        ASSERT_TRUE(cgs_has_tostr(CGS_StrBuf));
        ASSERT_TRUE(cgs_has_tostr(CGS_StrBuf *));
        ASSERT_TRUE(cgs_has_tostr(const CGS_StrBuf *));
        ASSERT_TRUE(cgs_has_tostr(CGS_DStr));
        ASSERT_TRUE(cgs_has_tostr(CGS_DStr *));
        ASSERT_TRUE(cgs_has_tostr(const CGS_DStr *));
        ASSERT_TRUE(cgs_has_tostr(CGS_MutStrRef));
    }

    TEST("cgs_has_tostr: user types registered with CGS_ADD_TOSTR");
    {
        ASSERT_TRUE(cgs_has_tostr(Point));
        ASSERT_TRUE(cgs_has_tostr(Tagged));
        ASSERT_TRUE(cgs_has_tostr(Temp));
        ASSERT_TRUE(cgs_has_tostr(RegisteredHere));
    }

    TEST("cgs_has_tostr: formatting wrapper types");
    {
        int arr[] = {1};
        ASSERT_TRUE(cgs_has_tostr(CGS_ArrayFmt));
        ASSERT_TRUE(cgs_has_tostr(typeof(cgs_nfmt(1, 'd'))));
        ASSERT_TRUE(cgs_has_tostr(typeof(cgs_nfmt(1.0, 'e', 3))));
        ASSERT_TRUE(cgs_has_tostr(typeof(cgs_arrfmt(arr, 1))));
        ASSERT_TRUE(cgs_has_tostr(CGS_AlignFmt));
        ASSERT_TRUE(cgs_has_tostr(CGS_RepeatFmt));
    }

    TEST("cgs_has_tostr: unregistered struct");
    {
        ASSERT_FALSE(cgs_has_tostr(Unregistered));
    }

    TEST("cgs_has_tostr: pointers to non-string types");
    {
        ASSERT_FALSE(cgs_has_tostr(int *));
        ASSERT_FALSE(cgs_has_tostr(double *));
        ASSERT_FALSE(cgs_has_tostr(void *));
        ASSERT_FALSE(cgs_has_tostr(Unregistered *));
    }

    TEST("cgs_has_tostr: works with typeof of an expression");
    {
        Point p = {0, 0};
        Unregistered u = {0};
        ASSERT_TRUE(cgs_has_tostr(typeof(p)));
        ASSERT_FALSE(cgs_has_tostr(typeof(u)));
        (void)u;
    }

    TEST("cgs_has_tostr: a registered type actually formats");
    {
        char buf[16];
        RegisteredHere r = {5};
        ASSERT_TRUE(cgs_has_tostr(RegisteredHere));
        cgs_tostr(buf, r);
        ASSERT_TRUE(cgs_equal(buf, "R5"));
    }

    TEST("cgs_has_tostr: char, signed char and unsigned char are integer types");
    {
        ASSERT_TRUE(cgs_has_tostr(char));
        ASSERT_TRUE(cgs_has_tostr(signed char));
        ASSERT_TRUE(cgs_has_tostr(unsigned char));
    }
}
