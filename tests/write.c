#include "test_common.h"

// ============================================================================
// cgs_appendln, cgs_fwrite, cgs_fwriteln, cgs_write, cgs_writeln
// (cgs_append itself is covered in append.c)
// ============================================================================

static FILE *open_read_only_file(const char *name)
{
    FILE *w = fopen(name, "w");
    if (w) { fputs("existing", w); fclose(w); }
    return fopen(name, "r");
}

void test_write() {
    /* ── cgs_appendln ───────────────────────────────────────────────────── */

    TEST("cgs_appendln: DStr gets src then a newline");
    {
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_appendln(&s, "line");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "line\n"));
        cgs_dstr_deinit(&s);
    }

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

    TEST("cgs_appendln: char array with room");
    {
        char buf[8] = "ab";
        CGS_Error err = cgs_appendln(buf, "cd");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abcd\n"));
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

    TEST("cgs_appendln: chain writer writes both");
    {
        CGS_DStr a = cgs_dstr_init();
        char b[16] = "";
        CGS_ChainWriter chain = cgs_writer(&a, b);
        CGS_Error err = cgs_appendln(&chain, "both");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&a, "both\n"));
        ASSERT_TRUE(cgs_equal(b, "both\n"));
        cgs_dstr_deinit(&a);
    }

    TEST("cgs_appendln: custom writer receives src and the newline");
    {
        UpperCtx ctx = {0};
        CGS_CustomWriter w = {.base = {.write = upper_write}, .ctx = &ctx};
        CGS_Error err = cgs_appendln(&w, "abc");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(strcmp(ctx.buf, "ABC\n") == 0);
    }

    TEST("cgs_appendln: custom writer error is returned");
    {
        CGS_CustomWriter w = {.base = {.write = failing_write}, .ctx = NULL};
        CGS_Error err = cgs_appendln(&w, "abc");
        ASSERT_EQ(err.ec, CGS_IO_ERROR);
    }

    TEST("cgs_appendln: CGS_Writer pointer");
    {
        CGS_DStr s = cgs_dstr_init();
        CGS_Writer *w = cgs_writer_ptr(&s);
        cgs_appendln(w, "via ptr");
        ASSERT_TRUE(cgs_equal(&s, "via ptr\n"));
        cgs_dstr_deinit(&s);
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

    /* ── cgs_fwrite / cgs_fwriteln ──────────────────────────────────────── */

    TEST("cgs_fwrite: writes src to the stream");
    {
        FILE *f = tmpfile();
        char out[64];
        CGS_Error err = cgs_fwrite(f, "file data");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(read_back(f, out, sizeof out), 9);
        ASSERT_TRUE(strcmp(out, "file data") == 0);
        fclose(f);
    }

    TEST("cgs_fwrite: consecutive writes are concatenated");
    {
        FILE *f = tmpfile();
        char out[64];
        cgs_fwrite(f, "ab");
        cgs_fwrite(f, cgs_strv("xcdx", 1, 3));
        cgs_fwrite(f, "");
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "abcd") == 0);
        fclose(f);
    }

    TEST("cgs_fwrite: empty src writes nothing");
    {
        FILE *f = tmpfile();
        char out[8];
        CGS_Error err = cgs_fwrite(f, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(read_back(f, out, sizeof out), 0);
        fclose(f);
    }

    TEST("cgs_fwrite: every source type");
    {
        FILE *f = tmpfile();
        char out[64];
        char arr[8] = "a";
        unsigned char uarr[8] = "b";
        char mem[8] = "c";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("d");
        cgs_fwrite(f, arr);
        cgs_fwrite(f, uarr);
        cgs_fwrite(f, sb);
        cgs_fwrite(f, &sb);
        cgs_fwrite(f, d);
        cgs_fwrite(f, &d);
        cgs_fwrite(f, cgs_zstrv("xe", 1));
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "abccdde") == 0);
        cgs_dstr_deinit(&d);
        fclose(f);
    }

    TEST("cgs_fwrite: embedded high bytes are written as they are");
    {
        FILE *f = tmpfile();
        char out[8];
        cgs_fwrite(f, "\x80\xff");
        ASSERT_EQ(read_back(f, out, sizeof out), 2);
        ASSERT_TRUE((unsigned char)out[0] == 0x80 && (unsigned char)out[1] == 0xff);
        fclose(f);
    }

    TEST("cgs_fwrite: writing to a read-only stream returns CGS_IO_ERROR");
    {
        FILE *f = open_read_only_file("cgs_test_write_ro.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            CGS_Error err = cgs_fwrite(f, "data that cannot be written");
            if (err.ec == CGS_OK)
                err.ec = fflush(f) == 0 ? CGS_OK : CGS_IO_ERROR;
            ASSERT_EQ(err.ec, CGS_IO_ERROR);
            fclose(f);
        }
        remove("cgs_test_write_ro.tmp");
    }

    TEST("cgs_fwriteln: writes src then a newline");
    {
        FILE *f = tmpfile();
        char out[64];
        CGS_Error e1 = cgs_fwriteln(f, "one");
        CGS_Error e2 = cgs_fwriteln(f, "two");
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "one\ntwo\n") == 0);
        fclose(f);
    }

    TEST("cgs_fwriteln: empty src writes only a newline");
    {
        FILE *f = tmpfile();
        char out[8];
        cgs_fwriteln(f, "");
        ASSERT_EQ(read_back(f, out, sizeof out), 1);
        ASSERT_TRUE(strcmp(out, "\n") == 0);
        fclose(f);
    }

    TEST("cgs_fwriteln: writing to a read-only stream returns CGS_IO_ERROR");
    {
        FILE *f = open_read_only_file("cgs_test_writeln_ro.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            CGS_Error err = cgs_fwriteln(f, "nope");
            if (err.ec == CGS_OK)
                err.ec = fflush(f) == 0 ? CGS_OK : CGS_IO_ERROR;
            ASSERT_EQ(err.ec, CGS_IO_ERROR);
            fclose(f);
        }
        remove("cgs_test_writeln_ro.tmp");
    }

    TEST("cgs_append: FILE* destination behaves like cgs_fwrite");
    {
        FILE *f = tmpfile();
        char out[32];
        cgs_append(f, "via append");
        cgs_appendln(f, "");
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "via append\n") == 0);
        fclose(f);
    }

    /* ── cgs_write / cgs_writeln (stdout) ──────────────────────────────── */

    TEST("cgs_write: writes to stdout and returns CGS_OK");
    {
        CGS_Error err = cgs_write("[cgs_write test]");
        ASSERT_EQ(err.ec, CGS_OK);
        fflush(stdout);
    }

    TEST("cgs_write: empty src returns CGS_OK");
    {
        CGS_Error err = cgs_write("");
        ASSERT_EQ(err.ec, CGS_OK);
    }

    TEST("cgs_writeln: writes to stdout with a newline and returns CGS_OK");
    {
        CGS_Error err = cgs_writeln(cgs_strv("[cgs_writeln test]"));
        ASSERT_EQ(err.ec, CGS_OK);
        fflush(stdout);
    }
}
