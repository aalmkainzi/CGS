#include "test_common.h"

// ============================================================================
// cgs_fwrite, cgs_fwriteln, cgs_write, cgs_writeln
// (cgs_append and cgs_appendln are covered in append.c)
// ============================================================================

void test_write() {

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

    /* ── cgs_write / cgs_writeln (stdout) ──────────────────────────────── */

    FOR_EACH_ANYSTR("cgs_fwrite, cgs_fwriteln: every anystr_t type", "hello",
        char out[32];
        FILE *f = tmpfile();
        ASSERT_EQ(cgs_fwrite(f, s).ec, CGS_OK);
        ASSERT_EQ(cgs_fwriteln(f, s).ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "hellohello\n") == 0);
        fclose(f));

    FOR_EACH_ANYSTR("cgs_write, cgs_writeln: every anystr_t type, what reaches stdout", "hello",
        char out[32];
        int saved = capture_stdout_begin();
        CGS_Error e1 = cgs_write(s);
        CGS_Error e2 = cgs_writeln(s);
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(strcmp(out, "hellohello\n") == 0));

    TEST("cgs_write, cgs_writeln: empty src");
    {
        char out[8];
        int saved = capture_stdout_begin();
        CGS_Error e1 = cgs_write("");
        CGS_Error e2 = cgs_writeln("");
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(strcmp(out, "\n") == 0);
    }
}
