#include "test_common.h"

// ============================================================================
// cgs_read_until, cgs_append_read_until, cgs_read_line, cgs_append_read_line
// These read from stdin, so stdin is redirected to temporary files.
// This test must run last: stdin is left redirected to the null device.
// ============================================================================

#ifdef _WIN32
#define NULL_DEVICE "NUL"
#else
#define NULL_DEVICE "/dev/null"
#endif

#define STDIN_FILE "cgs_test_stdin.tmp"

static bool redirect_stdin(const char *contents, size_t n)
{
    FILE *w = fopen(STDIN_FILE, "wb");
    if (!w)
        return false;
    fwrite(contents, 1, n, w);
    fclose(w);
    return freopen(STDIN_FILE, "rb", stdin) != NULL;
}

#define REDIRECT_STDIN(lit) redirect_stdin((lit), sizeof(lit) - 1)

void test_read_stdin() {
    TEST("stdin redirect: setup");
    {
        ASSERT_TRUE(REDIRECT_STDIN("first line\nsecond line\nkey=value;rest\nno newline at end"));
    }

    TEST("cgs_read_line: clears dst and reads up to and including the newline");
    {
        CGS_DStr s = cgs_dstr_init_from("old contents");
        CGS_Error err = cgs_read_line(&s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "first line\n"));

        TEST("cgs_append_read_line: keeps dst and appends the next line");
        err = cgs_append_read_line(&s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "first line\nsecond line\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_until: reads up to and including a custom delim");
    {
        char buf[32] = "junk";
        CGS_Error err = cgs_read_until(buf, '=');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "key="));

        TEST("cgs_append_read_until: appends up to and including the delim");
        err = cgs_append_read_until(buf, ';');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "key=value;"));
    }

    TEST("cgs_read_line: the rest of a partly read line");
    {
        char buf[32];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_read_line(&sb);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "rest\n"));
    }

    TEST("cgs_read_until: EOF reads to the end of the stream");
    {
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_read_until(&s, EOF);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "no newline at end"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_line: at the end of the stream returns CGS_NOT_FOUND and clears dst");
    {
        CGS_DStr s = cgs_dstr_init_from("stale");
        CGS_Error err = cgs_read_line(&s);
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_append_read_until: EOF at the end of the stream is CGS_OK and appends nothing");
    {
        char buf[16] = "kept";
        CGS_Error err = cgs_append_read_until(buf, EOF);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "kept"));
    }

    TEST("cgs_read_line: last line without a newline returns CGS_NOT_FOUND");
    {
        ASSERT_TRUE(REDIRECT_STDIN("no newline"));
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_read_line(&s);
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_append_read_until: delim not in the stream returns CGS_NOT_FOUND, dst kept");
    {
        ASSERT_TRUE(REDIRECT_STDIN("abc"));
        CGS_DStr s = cgs_dstr_init_from("pre:");
        CGS_Error err = cgs_append_read_until(&s, '#');
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        ASSERT_TRUE(cgs_starts_with(&s, "pre:"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_line: fixed capacity too small, rest stays in the stream");
    {
        ASSERT_TRUE(REDIRECT_STDIN("abcdefgh\nxyz\n"));
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 4);
        CGS_Error err = cgs_read_line(&sb);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));

        CGS_DStr s = cgs_dstr_init();
        err = cgs_read_line(&s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "defgh\n"));
        err = cgs_read_line(&s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "xyz\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_append_read_line: fixed capacity too small, appends what fits");
    {
        ASSERT_TRUE(REDIRECT_STDIN("12345\n"));
        char buf[6] = "ab";
        CGS_Error err = cgs_append_read_line(buf);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "ab123"));

        char rest[16] = "";
        err = cgs_read_line(rest);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(rest, "45\n"));
    }

    TEST("cgs_read_line: line that fits exactly");
    {
        ASSERT_TRUE(REDIRECT_STDIN("abc\nd"));
        char buf[5];
        CGS_Error err = cgs_read_line(buf);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abc\n"));
    }

    TEST("cgs_read_line: empty lines");
    {
        ASSERT_TRUE(REDIRECT_STDIN("\n\nx\n"));
        CGS_DStr s = cgs_dstr_init();
        CGS_Error e1 = cgs_read_line(&s);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "\n"));
        CGS_Error e2 = cgs_append_read_line(&s);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "\n\n"));
        CGS_Error e3 = cgs_read_line(&s);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "x\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_until: high byte delim");
    {
        ASSERT_TRUE(REDIRECT_STDIN("ab\xff" "cd"));
        char buf[16];
        CGS_Error err = cgs_read_until(buf, 0xff);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "ab\xff"));
    }

    TEST("cgs_read_until: delim 0 reads up to and including a null byte");
    {
        ASSERT_TRUE(redirect_stdin("ab\0cd", 5));
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_read_until(&s, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&s), 3);
        CGS_StrView expected = {.chars = "ab\0", .len = 3};
        ASSERT_TRUE(cgs_equal(&s, expected));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_until: delim as the first byte reads just that byte");
    {
        ASSERT_TRUE(REDIRECT_STDIN(";abc"));
        char buf[8];
        CGS_Error err = cgs_read_until(buf, ';');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, ";"));
    }

    TEST("cgs_read_until: EOF on an empty stream is CGS_OK with an empty dst");
    {
        ASSERT_TRUE(REDIRECT_STDIN(""));
        CGS_DStr s = cgs_dstr_init_from("x");
        CGS_Error err = cgs_read_until(&s, EOF);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_until: long input grows a DStr");
    {
        static char big[6002];
        memset(big, 'k', 6000);
        big[6000] = '\n';
        big[6001] = '\0';
        ASSERT_TRUE(redirect_stdin(big, 6001));
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_read_line(&s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&s), 6001);
        ASSERT_TRUE(cgs_equal(&s, big));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_line: CGS_MutStrRef to a DStr");
    {
        ASSERT_TRUE(REDIRECT_STDIN("via ref\n"));
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_read_line(cgs_mutstr_ref(&s));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "via ref\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_read_until, cgs_read_line and the append variants: delim missing returns CGS_NOT_FOUND");
    {
        char buf[32] = "old";
        ASSERT_TRUE(REDIRECT_STDIN("ab"));
        ASSERT_EQ(cgs_read_until(buf, ';').ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "ab");
        ASSERT_TRUE(REDIRECT_STDIN("cd"));
        ASSERT_EQ(cgs_append_read_until(buf, ';').ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "abcd");
        ASSERT_TRUE(REDIRECT_STDIN("ef"));
        ASSERT_EQ(cgs_append_read_line(buf).ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "abcdef");
        ASSERT_TRUE(REDIRECT_STDIN("gh"));
        ASSERT_EQ(cgs_read_line(buf).ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "gh");
    }

    TEST("cgs_read_until, cgs_read_line and the append variants: too small, the rest stays in stdin");
    {
        char a[4] = "";
        char b[4] = "x";
        char c[4] = "";
        char d[4] = "y";
        char rest[16] = "";
        ASSERT_TRUE(REDIRECT_STDIN("0123456789;\n"));
        ASSERT_EQ(cgs_read_until(a, ';').ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_append_read_until(b, ';').ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_read_line(c).ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_append_read_line(d).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(a, "012");
        ASSERT_STR_EQ(b, "x34");
        ASSERT_STR_EQ(c, "567");
        ASSERT_STR_EQ(d, "y89");
        ASSERT_EQ(cgs_read_line(rest).ec, CGS_OK);
        ASSERT_STR_EQ(rest, ";\n");
    }

    TEST("cgs_read_until, cgs_read_line and the append variants: DStr that cannot grow returns CGS_ALLOC_ERROR, nothing leaves stdin");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        char rest[16] = "";
        ASSERT_TRUE(REDIRECT_STDIN("ab;\n"));
        ASSERT_EQ(cgs_read_until(&d, ';').ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_append_read_until(&d, ';').ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_read_line(&d).ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_append_read_line(&d).ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_read_until(rest, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "ab;\n");
        cgs_dstr_deinit(&d);
    }

    FOR_EACH_WRITER("cgs_append_read_until, cgs_append_read_line: every writer_t type", "ab;cd\nef",
        ASSERT_TRUE(REDIRECT_STDIN("ab;cd\nef"));
        ASSERT_EQ(cgs_append_read_until(w, ';').ec, CGS_OK);
        ASSERT_EQ(cgs_append_read_line(w).ec, CGS_OK);
        err = cgs_append_read_until(w, EOF));

    FOR_EACH_WRITER("cgs_append_read_until, cgs_append_read_line: delim missing, every writer_t type", "abcd",
        ASSERT_TRUE(REDIRECT_STDIN("ab"));
        ASSERT_EQ(cgs_append_read_until(w, ';').ec, CGS_NOT_FOUND);
        ASSERT_TRUE(REDIRECT_STDIN("cd"));
        ASSERT_EQ(cgs_append_read_line(w).ec, CGS_NOT_FOUND));

    TEST("cgs_append_read_until, cgs_append_read_line: a failing writer's error is returned, the rest stays in stdin");
    {
        LimitCtx a = {.max = 2};
        LimitCtx b = {.max = 3};
        CGS_CustomWriter wa = {.base = {.write = limited_write}, .ctx = &a};
        CGS_CustomWriter wb = {.base = {.write = limited_write}, .ctx = &b};
        char rest[16] = "";
        ASSERT_TRUE(REDIRECT_STDIN("abcdef;\n"));
        ASSERT_EQ(cgs_append_read_until(&wa, ';').ec, CGS_ENCODING_ERROR);
        ASSERT_STR_EQ(a.buf, "ab");
        ASSERT_EQ(a.failures, 1);
        ASSERT_EQ(cgs_append_read_line(&wb).ec, CGS_ENCODING_ERROR);
        ASSERT_STR_EQ(b.buf, "cde");
        ASSERT_EQ(b.failures, 1);
        ASSERT_EQ(cgs_read_until(rest, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "f;\n");
    }

    TEST("cgs_append_read_until, cgs_append_read_line: FILE* dst that can't be written returns CGS_IO_ERROR, nothing leaves stdin");
    {
        FILE *out = open_read_only_file("cgs_test_read_stdin_ro.tmp");
        ASSERT_NOT_NULL(out);
        if (out)
        {
            char rest[16] = "";
            ASSERT_TRUE(REDIRECT_STDIN("ab;\n"));
            ASSERT_EQ(cgs_append_read_until(out, ';').ec, CGS_IO_ERROR);
            clearerr(out);
            ASSERT_EQ(cgs_append_read_line(out).ec, CGS_IO_ERROR);
            ASSERT_EQ(cgs_read_until(rest, EOF).ec, CGS_OK);
            ASSERT_STR_EQ(rest, "ab;\n");
            fclose(out);
        }
        remove("cgs_test_read_stdin_ro.tmp");
    }

    TEST("cgs_read_until, cgs_read_line and the append variants: stdin that can't be read returns CGS_IO_ERROR");
    {
        char buf[16] = "old";
        ASSERT_NOT_NULL(freopen(STDIN_FILE, "w", stdin));
        ASSERT_EQ(cgs_append_read_until(buf, ';').ec, CGS_IO_ERROR);
        clearerr(stdin);
        ASSERT_EQ(cgs_append_read_line(buf).ec, CGS_IO_ERROR);
        ASSERT_STR_EQ(buf, "old");
        clearerr(stdin);
        ASSERT_EQ(cgs_read_until(buf, ';').ec, CGS_IO_ERROR);
        clearerr(stdin);
        ASSERT_EQ(cgs_read_line(buf).ec, CGS_IO_ERROR);
        ASSERT_EQ(cgs_len(buf), 0);
    }

    freopen(NULL_DEVICE, "rb", stdin);
    remove(STDIN_FILE);
}
