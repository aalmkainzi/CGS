#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_append() {
    TEST("cgs_append: empty to empty");;;
    {
        CGS_DStr dst = cgs_dstr_init(10);
        char src[] = "";
        CGS_Error err = cgs_append(&dst, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dst), 0);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_append: to itself (aliasing)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_append(&dstr, &dstr);
        // Should detect aliasing or handle it
        ASSERT_TRUE(err.ec == CGS_ALIASING_ERROR || err.ec == CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_append: to CGS_StrBuf causing overflow");;;
    {
        char backing[10] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        char src[] = "world!";
        CGS_Error err = cgs_append(&sb, src);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_append: exactly fitting capacity");;;
    {
        char backing[11] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 11);
        char src[] = "world";
        CGS_Error err = cgs_append(&sb, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "helloworld"));
    }
    
    TEST("cgs_append: multiple appends growing CGS_DStr");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1);
        for (int i = 0; i < 100; i++) {
            CGS_Error err = cgs_append(&dstr, "x");
            ASSERT_EQ(err.ec, CGS_OK);
        }
        ASSERT_EQ(cgs_len(&dstr), 100);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_append: very long string");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        CGS_DStr long_str = cgs_dstr_init(5000);
        for (int i = 0; i < 4999; i++) {
            cgs_putc(&long_str, 'a');
        }
        CGS_Error err = cgs_append(&dstr, &long_str);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 4999);
        cgs_dstr_deinit(&dstr);
        cgs_dstr_deinit(&long_str);
    }
}
