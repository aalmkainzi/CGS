#include "test_common.h"

// ============================================================================
// cgs_append_tostr, cgs_appendln_tostr, cgs_fwrite_tostr, cgs_fwriteln_tostr,
// cgs_write_tostr, cgs_writeln_tostr
// (cgs_tostr itself is covered in tostr.c)
// ============================================================================

/* a tostr that writes something and then reports its own error */
typedef struct ErrObj { int code; } ErrObj;

static CGS_Error err_obj_tostr(CGS_Writer *dst, ErrObj o, CGS_StrView spec)
{
    (void)spec;
    cgs_append(dst, "E");
    return (CGS_Error){.ec = o.code};
}

#define CGS_ADD_TOSTR ErrObj, err_obj_tostr
#include "cgs.h"

/* a tostr that passes on the error from writing to dst */
typedef struct Propagating { const char *text; } Propagating;

static CGS_Error propagating_tostr(CGS_Writer *dst, Propagating p, CGS_StrView spec)
{
    (void)spec;
    return cgs_append(dst, p.text);
}

#define CGS_ADD_TOSTR Propagating, propagating_tostr
#include "cgs.h"

void test_tostr_io() {
    /* ── cgs_append_tostr ───────────────────────────────────────────────── */

    TEST("cgs_append_tostr: does not clear dst");
    {
        CGS_DStr s = cgs_dstr_init_from("n=");
        CGS_Error err = cgs_append_tostr(&s, 5);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "n=5"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_append_tostr: integers, strings and user types");
    {
        char buf[64] = "";
        Point p = {1, 2};
        Tagged t = {3};
        cgs_append_tostr(buf, -12);
        cgs_append_tostr(buf, "|");
        cgs_append_tostr(buf, cgs_strv("view", 0, 2));
        cgs_append_tostr(buf, "|");
        cgs_append_tostr(buf, p);
        cgs_append_tostr(buf, t);
        ASSERT_TRUE(cgs_equal(buf, "-12|vi|(1, 2)id=3"));
    }

    TEST("cgs_append_tostr: tostr receives an empty spec");
    {
        char buf[32] = "";
        Tagged t = {4};
        cgs_append_tostr(buf, t);
        ASSERT_TRUE(cgs_equal(buf, "id=4"));
    }

    TEST("cgs_append_tostr: unsigned int counter");
    {
        unsigned int n = 0;
        cgs_append_tostr(&n, 12345);
        cgs_append_tostr(&n, "ab");
        ASSERT_EQ(n, 7);
    }

    TEST("cgs_append_tostr: chain writer");
    {
        CGS_DStr a = cgs_dstr_init();
        char b[16] = "";
        CGS_ChainWriter chain = cgs_writer(&a, b);
        Point p = {0, 0};
        cgs_append_tostr(&chain, p);
        ASSERT_TRUE(cgs_equal(&a, "(0, 0)"));
        ASSERT_TRUE(cgs_equal(b, "(0, 0)"));
        cgs_dstr_deinit(&a);
    }

    TEST("cgs_append_tostr: returns the error of the tostr");
    {
        char buf[16] = "";
        ErrObj o = {CGS_ENCODING_ERROR};
        CGS_Error err = cgs_append_tostr(buf, o);
        ASSERT_EQ(err.ec, CGS_ENCODING_ERROR);
        ASSERT_TRUE(cgs_equal(buf, "E"));
    }

    TEST("cgs_append_tostr: a tostr that passes on write errors reports CGS_DST_TOO_SMALL");
    {
        char buf[4] = "";
        Propagating p = {"too long"};
        CGS_Error err = cgs_append_tostr(buf, p);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "too"));
    }

    TEST("cgs_append_tostr: a tostr that ignores write errors returns CGS_OK");
    {
        char buf[3] = "";
        Tagged t = {12345};
        CGS_Error err = cgs_append_tostr(buf, t);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id"));
    }

    TEST("cgs_append_tostr: a tostr passing on a custom writer error");
    {
        CGS_CustomWriter w = {.base = {.write = failing_write}, .ctx = NULL};
        Propagating p = {"x"};
        CGS_Error err = cgs_append_tostr(&w, p);
        ASSERT_EQ(err.ec, CGS_IO_ERROR);
    }

    /* ── cgs_appendln_tostr ─────────────────────────────────────────────── */

    TEST("cgs_appendln_tostr: appends the value and a newline");
    {
        CGS_DStr s = cgs_dstr_init_from("> ");
        CGS_Error err = cgs_appendln_tostr(&s, 99);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "> 99\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendln_tostr: several lines");
    {
        char buf[32] = "";
        Point p = {5, 6};
        cgs_appendln_tostr(buf, "a");
        cgs_appendln_tostr(buf, p);
        ASSERT_TRUE(cgs_equal(buf, "a\n(5, 6)\n"));
    }

    TEST("cgs_appendln_tostr: unsigned int counter includes the newline");
    {
        unsigned int n = 0;
        cgs_appendln_tostr(&n, "abc");
        ASSERT_EQ(n, 4);
    }

    TEST("cgs_appendln_tostr: returns the error of the tostr");
    {
        char buf[16] = "";
        ErrObj o = {CGS_NOT_FOUND};
        CGS_Error err = cgs_appendln_tostr(buf, o);
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
    }

    /* ── cgs_fwrite_tostr / cgs_fwriteln_tostr ──────────────────────────── */

    TEST("cgs_fwrite_tostr: writes the value to the stream");
    {
        FILE *f = tmpfile();
        char out[64];
        Point p = {7, 8};
        CGS_Error e1 = cgs_fwrite_tostr(f, 123);
        CGS_Error e2 = cgs_fwrite_tostr(f, " ");
        CGS_Error e3 = cgs_fwrite_tostr(f, p);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "123 (7, 8)") == 0);
        fclose(f);
    }

    TEST("cgs_fwrite_tostr: does not truncate the stream");
    {
        FILE *f = tmpfile();
        char out[64];
        fputs("start-", f);
        cgs_fwrite_tostr(f, 1);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "start-1") == 0);
        fclose(f);
    }

    TEST("cgs_fwrite_tostr: returns the error of the tostr");
    {
        FILE *f = tmpfile();
        ErrObj o = {CGS_BAD_RANGE};
        CGS_Error err = cgs_fwrite_tostr(f, o);
        ASSERT_EQ(err.ec, CGS_BAD_RANGE);
        fclose(f);
    }

    TEST("cgs_fwriteln_tostr: writes the value and a newline");
    {
        FILE *f = tmpfile();
        char out[64];
        cgs_fwriteln_tostr(f, 1);
        cgs_fwriteln_tostr(f, "two");
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "1\ntwo\n") == 0);
        fclose(f);
    }

    TEST("cgs_fwriteln_tostr: user type with nfmt");
    {
        FILE *f = tmpfile();
        char out[64];
        cgs_fwriteln_tostr(f, cgs_nfmt(255, 'X'));
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "FF\n") == 0);
        fclose(f);
    }

    TEST_EMPTY_WRITE("cgs_append_tostr", cgs_append_tostr(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_append_tostr", cgs_append_tostr(&d, ""));

    FOR_EACH_WRITER("cgs_append_tostr: every writer_t type", "42hello",
        err = cgs_append_tostr(w, 42);
        ASSERT_EQ(err.ec, CGS_OK);
        err = cgs_append_tostr(w, "hello"));

    FOR_EACH_WRITER("cgs_appendln_tostr: every writer_t type", "42\nhello\n",
        err = cgs_appendln_tostr(w, 42);
        ASSERT_EQ(err.ec, CGS_OK);
        err = cgs_appendln_tostr(w, "hello"));

    FOR_EACH_ANYSTR("cgs_append_tostr, cgs_appendln_tostr: every anystr_t type", "hello",
        char b[32] = "> ";
        ASSERT_EQ(cgs_append_tostr(b, s).ec, CGS_OK);
        ASSERT_EQ(cgs_appendln_tostr(b, s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "> hellohello\n")));

    TEST("cgs_write_tostr, cgs_writeln_tostr: what reaches stdout");
    {
        char out[64];
        Point p = {1, 2};
        int saved = capture_stdout_begin();
        CGS_Error e1 = cgs_write_tostr(42);
        CGS_Error e2 = cgs_writeln_tostr("hello");
        CGS_Error e3 = cgs_writeln_tostr(p);
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_TRUE(strcmp(out, "42hello\n(1, 2)\n") == 0);
    }

    TEST("cgs_fwriteln_tostr, cgs_write_tostr, cgs_writeln_tostr: return the error of the tostr");
    {
        char out[64];
        FILE *f = tmpfile();
        ErrObj o = {CGS_BAD_RANGE};
        ErrObj exit_o = {CGS_CALLBACK_EXIT};
        ASSERT_EQ(cgs_fwriteln_tostr(f, o).ec, CGS_BAD_RANGE);
        int saved = capture_stdout_begin();
        CGS_Error e1 = cgs_write_tostr(exit_o);
        CGS_Error e2 = cgs_writeln_tostr(o);
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e1.ec, CGS_CALLBACK_EXIT);
        ASSERT_EQ(e2.ec, CGS_BAD_RANGE);
        fclose(f);
    }

}
