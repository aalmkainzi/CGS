#include "test_common.h"

// ============================================================================
// cgs_dup
// ============================================================================

void test_dup() {
    TEST("cgs_dup: from a string literal");
    {
        CGS_DStr s = cgs_dup("hello");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_TRUE(cgs_equal(&s, "hello"));
        ASSERT_EQ(cgs_len(&s), 5);
        ASSERT_EQ(cgs_cap(&s), 6);
        ASSERT_TRUE(s.chars[5] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from an empty string has non-NULL chars");
    {
        CGS_DStr s = cgs_dup("");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from a char array");
    {
        char arr[32] = "array";
        CGS_DStr s = cgs_dup(arr);
        ASSERT_TRUE(cgs_equal(&s, "array"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from an unsigned char array");
    {
        unsigned char arr[32] = "uarray";
        CGS_DStr s = cgs_dup(arr);
        ASSERT_TRUE(cgs_equal(&s, "uarray"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from a char pointer");
    {
        char arr[] = "pointer";
        char *p = arr;
        CGS_DStr s = cgs_dup(p);
        ASSERT_TRUE(cgs_equal(&s, "pointer"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from a const unsigned char pointer");
    {
        const unsigned char *p = (const unsigned char *)"ucp";
        CGS_DStr s = cgs_dup(p);
        ASSERT_TRUE(cgs_equal(&s, "ucp"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from a StrView into the middle of a string");
    {
        CGS_DStr s = cgs_dup(cgs_strv("hello world", 3, 8));
        ASSERT_TRUE(cgs_equal(&s, "lo wo"));
        ASSERT_EQ(cgs_len(&s), 5);
        ASSERT_TRUE(s.chars[5] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from an empty StrView");
    {
        CGS_DStr s = cgs_dup(cgs_strv("abc", 2, 2));
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from a ZStrView");
    {
        CGS_DStr s = cgs_dup(cgs_zstrv("hello world", 6));
        ASSERT_TRUE(cgs_equal(&s, "world"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: from a StrBuf and a StrBuf pointer");
    {
        char mem[16] = "strbuf";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr a = cgs_dup(sb);
        CGS_DStr b = cgs_dup(&sb);
        ASSERT_TRUE(cgs_equal(&a, "strbuf"));
        ASSERT_TRUE(cgs_equal(&b, "strbuf"));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
    }

    TEST("cgs_dup: from a DStr and a DStr pointer");
    {
        CGS_DStr src = cgs_dstr_init_from("dstr");
        CGS_DStr a = cgs_dup(src);
        CGS_DStr b = cgs_dup(&src);
        ASSERT_TRUE(cgs_equal(&a, "dstr"));
        ASSERT_TRUE(cgs_equal(&b, "dstr"));
        ASSERT_TRUE(a.chars != src.chars);
        ASSERT_TRUE(b.chars != src.chars);
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
        cgs_dstr_deinit(&src);
    }

    TEST("cgs_dup: from a CGS_MutStrRef");
    {
        char mem[16] = "ref";
        CGS_DStr s = cgs_dup(cgs_mutstr_ref(mem));
        ASSERT_TRUE(cgs_equal(&s, "ref"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: result is independent of the source");
    {
        char mem[16] = "original";
        CGS_DStr s = cgs_dup(mem);
        mem[0] = 'X';
        ASSERT_TRUE(cgs_equal(&s, "original"));
        cgs_append(&s, "!");
        ASSERT_TRUE(cgs_equal(mem, "Xriginal"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: high bytes are copied as they are");
    {
        CGS_DStr s = cgs_dup("\x01\x7f\x80\xff");
        ASSERT_EQ(cgs_len(&s), 4);
        ASSERT_TRUE(cgs_equal(&s, "\x01\x7f\x80\xff"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: same result as cgs_dstr_init_from");
    {
        CGS_DStr a = cgs_dup("same");
        CGS_DStr b = cgs_dstr_init_from("same");
        ASSERT_TRUE(cgs_equal(&a, &b));
        ASSERT_EQ(cgs_len(&a), cgs_len(&b));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
    }

    TEST("cgs_dup: large source");
    {
        static char big[5001];
        memset(big, 'z', 5000);
        big[5000] = '\0';
        CGS_DStr s = cgs_dup(big);
        ASSERT_EQ(cgs_len(&s), 5000);
        ASSERT_TRUE(cgs_equal(&s, big));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_dup: custom allocator is used and released");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dup("custom", &ta.base);
        ASSERT_TRUE(cgs_equal(&s, "custom"));
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_append(&s, " and grown well beyond the original capacity");
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_dup: failed allocation gives NULL chars and length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_dup("hello", &ta.base);
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        cgs_dstr_deinit(&s);
    }
}
