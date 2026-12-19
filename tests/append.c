#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_append() {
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

    /* ── cgs_appendln ───────────────────────────────────────────────────── */

    TEST("cgs_appendln: appends after existing content");
    {
        CGS_DStr s = cgs_dstr_init_from("a\n");
        cgs_appendln(&s, "b");
        cgs_appendln(&s, "c");
        ASSERT_TRUE(cgs_equal(&s, "a\nb\nc\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln: empty src writes only a newline");
    {
        CGS_DStr s = cgs_dstr_init_from("x");
        CGS_Error err = cgs_appendln(&s, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "x\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln: char array that fits exactly");
    {
        char buf[6] = "ab";
        CGS_Error err = cgs_appendln(buf, "cd");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abcd\n"));
    }

    TEST("cgs_appendln: room for src but not the newline returns CGS_DST_TOO_SMALL");
    {
        char mem[16] = "ab\000GGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_appendln(&sb, "cd");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_appendln: src too long fills to capacity");
    {
        char mem[16] = "ab\000GGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 4);
        CGS_Error err = cgs_appendln(&sb, "cdef");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_TRUE(mem[3] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
    }

    TEST("cgs_appendln: full StrBuf, empty src, no room for newline");
    {
        char mem[4] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_appendln(&sb, "");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
    }

    TEST("cgs_appendln: CGS_MutStrRef with explicit capacity");
    {
        char mem[16] = "a\000GGGGGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 4);
        CGS_Error err = cgs_appendln(ref, "b");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "ab\n"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
    }

    TEST("cgs_appendln: unsigned int counter counts src plus newline");
    {
        unsigned int n = 0;
        CGS_Error err = cgs_appendln(&n, "hello");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(n, 6);
        cgs_appendln(&n, "");
        ASSERT_EQ(n, 7);
    }

    TEST("cgs_appendln: custom writer error is returned");
    {
        CGS_CustomWriter w = {.base = {.write = failing_write}, .ctx = NULL};
        CGS_Error err = cgs_appendln(&w, "abc");
        ASSERT_EQ(err.ec, CGS_IO_ERROR);
    }

    TEST("cgs_appendln: src is the DStr itself");
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        cgs_dstr_shrink_to_fit(&s);
        CGS_Error err = cgs_appendln(&s, &s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "abcabc\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln: src is a view into the DStr");
    {
        CGS_DStr s = cgs_dstr_init_from("hello world");
        cgs_dstr_shrink_to_fit(&s);
        CGS_Error err = cgs_appendln(&s, cgs_strv(&s, 6, 11));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "hello worldworld\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln: src is the char array itself");
    {
        char buf[16] = "xy";
        CGS_Error err = cgs_appendln(buf, buf);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "xyxy\n"));
    }

    TEST("cgs_appendln: src is the StrBuf itself, too small");
    {
        char mem[6] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_appendln(&sb, &sb);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcab"));
    }

    TEST("cgs_append: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("abc", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_append(&s, "a long string that cannot fit in the current capacity");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_append: new DStr that cannot grow returns CGS_ALLOC_ERROR, stays empty");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_append(&s, "x");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_append: DStr that does not need to grow succeeds while allocator fails");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(64, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_append(&s, "fits");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "fits"));
        ASSERT_EQ(ta.failures, 0);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_appendln(&s, "line");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }


    TEST("cgs_append: empty write to a DStr that has capacity needs no allocation");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("abc", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_append(&s, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(ta.failures, 0);
        ASSERT_TRUE(cgs_equal(&s, "abc"));
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST_EMPTY_WRITE("cgs_append", cgs_append(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_append", cgs_append(&d, ""));
    TEST_EMPTY_WRITE("cgs_append (view)", cgs_append(&d, cgs_strv("abc", 1, 1)));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_append (view)", cgs_append(&d, cgs_strv("abc", 1, 1)));
    TEST_EMPTY_WRITE("cgs_writer_ptr", cgs_append(cgs_writer_ptr(&d), ""));

    FOR_EACH_WRITER("cgs_append: every writer_t type", "hello world",
        err = cgs_append(w, "hello");
        ASSERT_EQ(err.ec, CGS_OK);
        err = cgs_append(w, " world"));

    FOR_EACH_WRITER("cgs_appendln: every writer_t type", "a\nb\n",
        err = cgs_appendln(w, "a");
        ASSERT_EQ(err.ec, CGS_OK);
        err = cgs_appendln(w, "b"));

    FOR_EACH_ANYSTR("cgs_append, cgs_appendln: every anystr_t type as src", "hello",
        char b[32] = "> ";
        ASSERT_EQ(cgs_append(b, s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "> hello"));
        ASSERT_EQ(cgs_appendln(b, s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "> hellohello\n")));

    TEST("cgs_append: too small fills dst to its capacity and stays null-terminated");
    {
        GUARDED_STRBUF(sb, mem, 6, "ab");
        ASSERT_EQ(cgs_append(&sb, "0123456789").ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_len(&sb), 5);
        ASSERT_TRUE(strcmp(mem, "ab012") == 0);
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_append: src is the DStr itself, with and without reallocation");
    {
        CGS_DStr tight = cgs_dstr_init_from("test");
        CGS_DStr roomy = cgs_dstr_init_from("test");
        cgs_dstr_shrink_to_fit(&tight);
        cgs_dstr_ensure_cap(&roomy, 64);
        ASSERT_EQ(cgs_append(&tight, &tight).ec, CGS_OK);
        ASSERT_EQ(cgs_append(&roomy, &roomy).ec, CGS_OK);
        ASSERT_STR_EQ(&tight, "testtest");
        ASSERT_STR_EQ(&roomy, "testtest");
        cgs_dstr_deinit(&tight);
        cgs_dstr_deinit(&roomy);
    }

    TEST("cgs_append: src is the DStr passed by value, reallocates");
    {
        CGS_DStr d = cgs_dstr_init_from("test");
        cgs_dstr_shrink_to_fit(&d);
        ASSERT_EQ(cgs_append(&d, d).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "testtest");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_append: src is a view into the DStr, reallocates");
    {
        CGS_DStr d = cgs_dstr_init_from("hello world");
        cgs_dstr_shrink_to_fit(&d);
        ASSERT_EQ(cgs_append(&d, cgs_strv(&d, 5)).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello world world");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_append: MutStrRef to a DStr, src is a view into it, reallocates");
    {
        CGS_DStr d = cgs_dstr_init_from("hello world");
        cgs_dstr_shrink_to_fit(&d);
        ASSERT_EQ(cgs_append(cgs_mutstr_ref(&d), cgs_strv(&d, 0, 5)).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello worldhello");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_append: src is the char array itself and a view into it");
    {
        char a[16] = "abc";
        char b[16] = "abc";
        ASSERT_EQ(cgs_append(a, a).ec, CGS_OK);
        ASSERT_EQ(cgs_append(b, cgs_strv(b, 1)).ec, CGS_OK);
        ASSERT_STR_EQ(a, "abcabc");
        ASSERT_STR_EQ(b, "abcbc");
    }

    TEST("cgs_append: src is the StrBuf itself, too small");
    {
        GUARDED_STRBUF(sb, mem, 7, "test");
        ASSERT_EQ(cgs_append(&sb, &sb).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "testte");
        ASSERT_TRUE(guard_ok(mem, 7));
    }

    TEST("cgs_append: src is a view into the middle of the StrBuf");
    {
        char mem[16] = "abcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 12);
        ASSERT_EQ(cgs_append(&sb, cgs_strv(mem, 2, 4)).ec, CGS_OK);
        ASSERT_EQ(cgs_append(&sb, cgs_strv(mem, 3, 6)).ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "abcdcddcd");
    }

    TEST("cgs_append, cgs_appendln: writing to a read-only stream returns CGS_IO_ERROR");
    {
        FILE *f = open_read_only_file("cgs_test_append_ro.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            CGS_Error err = cgs_append(f, "x");
            if (err.ec == CGS_OK)
                err.ec = fflush(f) == 0 ? CGS_OK : CGS_IO_ERROR;
            ASSERT_EQ(err.ec, CGS_IO_ERROR);
            clearerr(f);
            err = cgs_appendln(f, "x");
            if (err.ec == CGS_OK)
                err.ec = fflush(f) == 0 ? CGS_OK : CGS_IO_ERROR;
            ASSERT_EQ(err.ec, CGS_IO_ERROR);
            fclose(f);
        }
        remove("cgs_test_append_ro.tmp");
    }
}
