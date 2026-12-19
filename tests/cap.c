#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_cap
// ============================================================================

void test_cap() {
    TEST("cgs_cap: raw char array");;;
    {
        char buf[100];
        unsigned int cap = cgs_cap(buf);
        ASSERT_TRUE(cap == 100);
    }
    
    TEST("cgs_cap: char pointers give their length + 1");
    {
        char           buf[32]  = "hello";
        unsigned char  ubuf[32] = "hello";
        char          *p  = buf;
        unsigned char *up = ubuf;
        ASSERT_EQ(cgs_cap(p), 6);
        ASSERT_EQ(cgs_cap(up), 6);
        ASSERT_EQ(cgs_cap((const char *)buf), 6);
        ASSERT_EQ(cgs_cap((const unsigned char *)ubuf), 6);
    }

    TEST("cgs_cap: empty char pointer");
    {
        const char *p = "";
        ASSERT_EQ(cgs_cap(p), 1);
    }

    TEST("cgs_cap: ZStrView gives its length + 1");
    {
        char buf[32] = "hello world";
        ASSERT_EQ(cgs_cap(cgs_zstrv(buf)), 12);
        ASSERT_EQ(cgs_cap(cgs_zstrv(buf, 6)), 6);
        ASSERT_EQ(cgs_cap(cgs_zstrv(buf, 11)), 1);
    }

    TEST("cgs_cap: unsigned char array gives its size");
    {
        unsigned char buf[20] = "hello";
        ASSERT_EQ(cgs_cap(buf), 20);
    }

    TEST("cgs_cap: StrBuf value and pointers give its cap member");
    {
        char mem[32] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 12);
        const CGS_StrBuf *csb = &sb;
        ASSERT_EQ(sb.cap, 12);
        ASSERT_EQ(cgs_cap(sb), 12);
        ASSERT_EQ(cgs_cap(&sb), 12);
        ASSERT_EQ(cgs_cap(csb), 12);
    }

    TEST("cgs_cap: DStr value and pointers give its cap member");
    {
        CGS_DStr d = cgs_dstr_init(40);
        const CGS_DStr *cd = &d;
        ASSERT_EQ(cgs_cap(d), 40);
        ASSERT_EQ(cgs_cap(d), d.cap);
        ASSERT_EQ(cgs_cap(&d), d.cap);
        ASSERT_EQ(cgs_cap(cd), d.cap);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_cap: DStr from cgs_dstr_init() has capacity 1");
    {
        CGS_DStr d = cgs_dstr_init();
        ASSERT_EQ(cgs_cap(&d), 1);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_cap: MutStrRef gives the capacity of what it refers to");
    {
        char mem[32] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 12);
        CGS_DStr d = cgs_dstr_init_from("hello");
        ASSERT_EQ(cgs_cap(cgs_mutstr_ref(mem)), 32);
        ASSERT_EQ(cgs_cap(cgs_mutstr_ref(mem, 9)), 9);
        ASSERT_EQ(cgs_cap(cgs_mutstr_ref(&sb)), 12);
        ASSERT_EQ(cgs_cap(cgs_mutstr_ref(&d)), d.cap);
        cgs_dstr_deinit(&d);
    }
}
