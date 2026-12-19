#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for CGS_StrBuf
// ============================================================================

void test_strbuf() {
    TEST("CGS_StrBuf: from empty array");;;
    {
        char buf[1] = {'\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, 1);
        ASSERT_EQ(cgs_len(&sb), 0);
        ASSERT_EQ(cgs_cap(&sb), 1);
    }
    
    TEST("CGS_StrBuf: from cstr with capacity exactly length + 1");;;
    {
        char buf[5] = {'t', 'e', 's', 't', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, 5);
        ASSERT_EQ(cgs_cap(&sb), 5);
        ASSERT_EQ(cgs_len(&sb), 4);
    }
    
    TEST("cgs_strbuf_init_from_cstr: array overload uses its size and keeps the contents");
    {
        char          mem[16]  = "hello";
        unsigned char umem[20] = "hello";
        CGS_StrBuf sb  = cgs_strbuf_init_from_cstr(mem);
        CGS_StrBuf usb = cgs_strbuf_init_from_cstr(umem);
        ASSERT_TRUE(sb.chars == mem && sb.len == 5 && sb.cap == 16);
        ASSERT_TRUE((void *)usb.chars == (void *)umem && usb.len == 5 && usb.cap == 20);
        ASSERT_STR_EQ(sb, "hello");
        ASSERT_STR_EQ(usb, "hello");
    }

    TEST("cgs_strbuf_init_from_cstr: pointer and capacity overload");
    {
        char          mem[16]  = "hello";
        unsigned char umem[16] = "hello";
        char          *p  = mem;
        unsigned char *up = umem;
        CGS_StrBuf sb  = cgs_strbuf_init_from_cstr(p, 10);
        CGS_StrBuf usb = cgs_strbuf_init_from_cstr(up, 10);
        ASSERT_TRUE(sb.chars == mem && sb.len == 5 && sb.cap == 10);
        ASSERT_TRUE((void *)usb.chars == (void *)umem && usb.len == 5 && usb.cap == 10);
    }

    TEST("cgs_strbuf_init_from_cstr: pointer overload uses the length + 1 as the capacity");
    {
        char          mem[16]  = "hello";
        unsigned char umem[16] = "hello";
        char          *p  = mem;
        unsigned char *up = umem;
        CGS_StrBuf sb  = cgs_strbuf_init_from_cstr(p);
        CGS_StrBuf usb = cgs_strbuf_init_from_cstr(up);
        ASSERT_TRUE(sb.chars == mem && sb.len == 5 && sb.cap == 6);
        ASSERT_TRUE((void *)usb.chars == (void *)umem && usb.len == 5 && usb.cap == 6);
        ASSERT_EQ(cgs_putc(&sb, 'x').ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(sb, "hello");
    }

    TEST("cgs_strbuf_init_from_buf: both overloads empty the buffer");
    {
        char          mem[8]   = "xxxxxxx";
        unsigned char umem[8]  = "xxxxxxx";
        char          mem2[8]  = "xxxxxxx";
        unsigned char umem2[8] = "xxxxxxx";
        char          *p  = mem2;
        unsigned char *up = umem2;
        CGS_StrBuf a = cgs_strbuf_init_from_buf(mem);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(umem);
        CGS_StrBuf c = cgs_strbuf_init_from_buf(p, 4);
        CGS_StrBuf d = cgs_strbuf_init_from_buf(up, 4);
        ASSERT_TRUE(a.chars == mem && a.len == 0 && a.cap == 8);
        ASSERT_TRUE((void *)b.chars == (void *)umem && b.len == 0 && b.cap == 8);
        ASSERT_TRUE(c.chars == mem2 && c.len == 0 && c.cap == 4);
        ASSERT_TRUE((void *)d.chars == (void *)umem2 && d.len == 0 && d.cap == 4);
        ASSERT_TRUE(mem[0] == '\0' && umem[0] == '\0' && mem2[0] == '\0' && umem2[0] == '\0');
    }

    TEST("cgs_strbuf_init_from_buf: uninitialized memory, capacity 1");
    {
        char mem[1];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        ASSERT_EQ(cgs_len(&sb), 0);
        ASSERT_EQ(cgs_append(&sb, "x").ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(mem[0], '\0');
    }
}
