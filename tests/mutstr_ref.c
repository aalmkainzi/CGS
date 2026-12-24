#include "test_common.h"

// ============================================================================
// cgs_mutstr_ref
// ============================================================================

void test_mutstr_ref() {
    /* ── (1) reference to a mutstr_t ────────────────────────────────────── */

    TEST("cgs_mutstr_ref: ref to a char array reads like the array");
    {
        char arr[16] = "hello";
        CGS_MutStrRef ref = cgs_mutstr_ref(arr);
        ASSERT_EQ(cgs_len(ref), 5);
        ASSERT_EQ(cgs_cap(ref), 16);
        ASSERT_TRUE(cgs_equal(ref, "hello"));
    }

    TEST("cgs_mutstr_ref: append through a char array ref changes the array");
    {
        char arr[16] = "ab";
        CGS_MutStrRef ref = cgs_mutstr_ref(arr);
        CGS_Error err = cgs_append(ref, "cd");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(strcmp(arr, "abcd") == 0);
    }

    TEST("cgs_mutstr_ref: char array ref uses sizeof as capacity");
    {
        char arr[6] = "ab";
        CGS_MutStrRef ref = cgs_mutstr_ref(arr);
        CGS_Error err = cgs_append(ref, "cdefgh");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(arr, "abcde") == 0);
    }

    TEST("cgs_mutstr_ref: ref to an unsigned char array");
    {
        unsigned char arr[8] = "u";
        CGS_MutStrRef ref = cgs_mutstr_ref(arr);
        cgs_append(ref, "v");
        ASSERT_TRUE(cgs_equal(arr, "uv"));
        ASSERT_EQ(cgs_cap(ref), 8);
    }

    TEST("cgs_mutstr_ref: ref to a StrBuf updates the StrBuf length");
    {
        char mem[16];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        CGS_MutStrRef ref = cgs_mutstr_ref(&sb);
        cgs_append(ref, "buf");
        ASSERT_EQ(cgs_len(&sb), 3);
        ASSERT_TRUE(cgs_equal(&sb, "buf"));
        ASSERT_EQ(cgs_cap(ref), 16);
    }

    TEST("cgs_mutstr_ref: StrBuf ref respects the StrBuf capacity");
    {
        char mem[16] = "ab\000GGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 4);
        CGS_MutStrRef ref = cgs_mutstr_ref(&sb);
        CGS_Error err = cgs_append(ref, "cdef");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
    }

    TEST("cgs_mutstr_ref: ref to a DStr can grow it");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        CGS_Error err = cgs_append(ref, "grows the dstr");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "grows the dstr"));
        ASSERT_EQ(cgs_len(&d), 14);
        ASSERT_TRUE(cgs_cap(&d) >= 15);
        ASSERT_NOT_NULL(d.chars);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_mutstr_ref: ref to a DStr reallocates past its capacity");
    {
        CGS_DStr d = cgs_dstr_init_from("x");
        cgs_dstr_shrink_to_fit(&d);
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        for (int i = 0; i < 200; i++)
            cgs_append(ref, "0123456789");
        ASSERT_EQ(cgs_len(&d), 2001);
        ASSERT_TRUE(cgs_cap(&d) >= 2002);
        ASSERT_TRUE(cgs_starts_with(&d, "x0123456789"));
        ASSERT_TRUE(cgs_ends_with(&d, "0123456789"));
        ASSERT_EQ(cgs_len(ref), 2001);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_mutstr_ref: DStr ref with a custom allocator uses that allocator");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        cgs_append(ref, "allocated through the ref");
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_mutstr_ref: copy, insert, del and clear through a ref");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        cgs_copy(ref, "hello");
        cgs_insert(ref, " big", 5);
        cgs_append(ref, " world");
        ASSERT_TRUE(cgs_equal(&d, "hello big world"));
        cgs_del(ref, 5, 9);
        ASSERT_TRUE(cgs_equal(&d, "hello world"));
        cgs_clear(ref);
        ASSERT_EQ(cgs_len(&d), 0);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_mutstr_ref: replace and toupper through a ref");
    {
        char arr[32] = "a-b-c";
        CGS_MutStrRef ref = cgs_mutstr_ref(arr);
        CGS_Result(unsigned) r = cgs_replace(ref, "-", "+");
        cgs_toupper(ref);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
        ASSERT_TRUE(strcmp(arr, "A+B+C") == 0);
    }

    TEST("cgs_mutstr_ref: ref to a ref");
    {
        char arr[16] = "in";
        CGS_MutStrRef inner = cgs_mutstr_ref(arr);
        CGS_MutStrRef outer = cgs_mutstr_ref(inner);
        cgs_append(outer, "ner");
        ASSERT_TRUE(strcmp(arr, "inner") == 0);
    }

    TEST("cgs_mutstr_ref: fmt into a ref");
    {
        char arr[32] = "old";
        CGS_MutStrRef ref = cgs_mutstr_ref(arr);
        cgs_sprintf(ref, "x=%[]", 5);
        ASSERT_TRUE(strcmp(arr, "x=5") == 0);
    }

    /* ── (2) cstr with an explicit capacity ─────────────────────────────── */

    TEST("cgs_mutstr_ref: cstr with capacity, enough room");
    {
        char mem[16] = "ab\000GGGGGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 8);
        ASSERT_EQ(cgs_cap(ref), 8);
        ASSERT_EQ(cgs_len(ref), 2);
        CGS_Error err = cgs_append(ref, "cdef");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(strcmp(mem, "abcdef") == 0);
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_mutstr_ref: cstr with capacity, fits exactly");
    {
        char mem[16] = "ab\000GGGGGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 5);
        CGS_Error err = cgs_append(ref, "cd");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(strcmp(mem, "abcd") == 0);
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_mutstr_ref: cstr with capacity, too small, never writes past cap");
    {
        char mem[16] = "ab\000GGGGGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 4);
        CGS_Error err = cgs_append(ref, "cdef");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "abc") == 0);
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
    }

    TEST("cgs_mutstr_ref: cstr with capacity 1 holds only the empty string");
    {
        char mem[8] = "\000GGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 1);
        CGS_Error e1 = cgs_putc(ref, 'x');
        CGS_Error e2 = cgs_append(ref, "");
        ASSERT_EQ(e1.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(mem[0] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 1, 7), "GGGGGG"));
    }

    TEST("cgs_mutstr_ref: cstr capacity overrides a larger array size");
    {
        char mem[32] = "";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 3);
        CGS_Error err = cgs_append(ref, "abcdef");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "ab") == 0);
    }

    TEST("cgs_mutstr_ref: unsigned char pointer with capacity");
    {
        unsigned char mem[16] = "x";
        unsigned char *p = mem;
        CGS_MutStrRef ref = cgs_mutstr_ref(p, 4);
        CGS_Error err = cgs_append(ref, "yzw");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp((char *)mem, "xyz") == 0);
    }

    TEST("cgs_mutstr_ref: char pointer with capacity, insert keeps tail within cap");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        char *p = mem;
        CGS_MutStrRef ref = cgs_mutstr_ref(p, 6);
        CGS_Error err = cgs_insert(ref, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "abXcd") == 0);
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_mutstr_ref: ref to a DStr reports CGS_ALLOC_ERROR like the DStr itself");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        CGS_MutStrRef ref = cgs_mutstr_ref(&s);
        CGS_Error err = cgs_append(ref, "x");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    TEST_EMPTY_WRITE("cgs_mutstr_ref", cgs_append(cgs_mutstr_ref(&d), ""));

    FOR_EACH_GROWABLE("cgs_mutstr_ref: every mutstr_t type", "hello",
        CGS_MutStrRef ref = cgs_mutstr_ref(dst);
        ASSERT_TRUE(cgs_equal(ref, "hello"));
        ASSERT_EQ(cgs_append(ref, " world").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "hello world"));
        ASSERT_TRUE(cgs_equal(ref, "hello world")));

    TEST("cgs_mutstr_ref: char pointers have a capacity of their length + 1");
    {
        char          buf[16]  = "hello";
        unsigned char ubuf[16] = "hello";
        char          *p  = buf;
        unsigned char *up = ubuf;
        CGS_MutStrRef ref  = cgs_mutstr_ref(p);
        CGS_MutStrRef uref = cgs_mutstr_ref(up);
        ASSERT_EQ(cgs_append(ref, "x").ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_append(uref, "x").ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_copy(ref, "abcde").ec, CGS_OK);
        ASSERT_EQ(cgs_copy(uref, "abcde").ec, CGS_OK);
        ASSERT_TRUE(strcmp(buf, "abcde") == 0);
        ASSERT_STR_EQ(ubuf, "abcde");
    }
}
