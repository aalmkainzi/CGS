#include "test_common.h"
#define cgs_debug_break()


void test_chain_writer(void)
{
    /* ════════════════════════════════════════════════════════════
     * CGS_ChainWriter — cgs_writer(a, b) writes to both
     * ════════════════════════════════════════════════════════════ */

    TEST("CGS_ChainWriter: append reaches both StrBuf destinations");
    {
        char m1[64] = {0}, m2[64] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(m1);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(m2);

        CGS_ChainWriter chain = cgs_writer(&a, &b);
        cgs_append(&chain, "hello");

        ASSERT_TRUE(cgs_equal(a, "hello"));
        ASSERT_TRUE(cgs_equal(b, "hello"));
    }

    TEST("CGS_ChainWriter: multiple appends accumulate in both");
    {
        char m1[64] = {0}, m2[64] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(m1);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(m2);

        CGS_ChainWriter chain = cgs_writer(&a, &b);
        cgs_append(&chain, "abc");
        cgs_append(&chain, "def");

        ASSERT_TRUE(cgs_equal(a, "abcdef"));
        ASSERT_TRUE(cgs_equal(b, "abcdef"));
    }

    TEST("CGS_ChainWriter: cgs_putc reaches both");
    {
        char m1[16] = {0}, m2[16] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(m1);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(m2);

        CGS_ChainWriter chain = cgs_writer(&a, &b);
        cgs_putc(&chain, 'x');
        cgs_putc(&chain, 'y');

        ASSERT_TRUE(cgs_equal(a, "xy"));
        ASSERT_TRUE(cgs_equal(b, "xy"));
    }

    TEST("CGS_ChainWriter: cgs_appendf reaches both");
    {
        char m1[64] = {0}, m2[64] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(m1);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(m2);

        CGS_ChainWriter chain = cgs_writer(&a, &b);
        cgs_appendf(&chain, "%[] + %[] = %[]", 1, 2, 3);

        ASSERT_TRUE(cgs_equal(a, "1 + 2 = 3"));
        ASSERT_TRUE(cgs_equal(b, "1 + 2 = 3"));
    }

    TEST("CGS_ChainWriter: mixed destination types (DStr and StrBuf)");
    {
        CGS_DStr d = cgs_dstr_init();
        char m[64] = {0};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(m);

        CGS_ChainWriter chain = cgs_writer(&d, &sb);
        cgs_append(&chain, "mixed");

        ASSERT_TRUE(cgs_equal(d, "mixed"));
        ASSERT_TRUE(cgs_equal(sb, "mixed"));
        cgs_dstr_deinit(&d);
    }

    TEST("CGS_ChainWriter: chain a real sink with a counting writer");
    {
        CGS_DStr d = cgs_dstr_init();
        unsigned int n = 0;

        CGS_ChainWriter chain = cgs_writer(&d, &n);
        cgs_append(&chain, "hello");

        ASSERT_TRUE(cgs_equal(d, "hello"));
        ASSERT_TRUE(n == 5);
        cgs_dstr_deinit(&d);
    }

    TEST("CGS_ChainWriter: two counting writers both increment");
    {
        unsigned int n1 = 0, n2 = 0;

        CGS_ChainWriter chain = cgs_writer(&n1, &n2);
        cgs_appendf(&chain, "%[]", "abcdef");

        ASSERT_TRUE(n1 == 6);
        ASSERT_TRUE(n2 == 6);
    }

    TEST("CGS_ChainWriter: chained with a CustomWriter destination");
    {
        CountCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = count_write }, .ctx = &ctx };
        CGS_DStr d = cgs_dstr_init();

        CGS_ChainWriter chain = cgs_writer(&d, &cw);
        cgs_append(&chain, "tapped");

        ASSERT_TRUE(cgs_equal(d, "tapped"));
        ASSERT_TRUE(ctx.total == 6);
        cgs_dstr_deinit(&d);
    }

    TEST("CGS_ChainWriter: two CustomWriters both receive the data");
    {
        UpperCtx u = {0};
        CountCtx c = {0};
        CGS_CustomWriter wu = { .base = { .write = upper_write }, .ctx = &u };
        CGS_CustomWriter wc = { .base = { .write = count_write }, .ctx = &c };

        CGS_ChainWriter chain = cgs_writer(&wu, &wc);
        cgs_append(&chain, "abc");

        ASSERT_STR_EQ(u.buf, "ABC");
        ASSERT_TRUE(c.total == 3);
    }

    TEST("CGS_ChainWriter: nested chains fan out to three sinks");
    {
        unsigned int n = 0;
        CGS_DStr d1 = cgs_dstr_init();
        CGS_DStr d2 = cgs_dstr_init();

        CGS_ChainWriter inner = cgs_writer(&d1, &d2);
        CGS_ChainWriter outer = cgs_writer(&inner, &n);

        cgs_append(&outer, "fanout");

        ASSERT_TRUE(cgs_equal(d1, "fanout"));
        ASSERT_TRUE(cgs_equal(d2, "fanout"));
        ASSERT_TRUE(n == 6);

        cgs_dstr_deinit(&d1);
        cgs_dstr_deinit(&d2);
    }

    TEST("CGS_ChainWriter: empty append leaves both destinations empty");
    {
        char m1[16] = {0}, m2[16] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(m1);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(m2);

        CGS_ChainWriter chain = cgs_writer(&a, &b);
        cgs_append(&chain, "");

        ASSERT_TRUE(cgs_len(a) == 0);
        ASSERT_TRUE(cgs_len(b) == 0);
    }

    TEST("CGS_ChainWriter: same content regardless of destination order");
    {
        char m1[64] = {0}, m2[64] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(m1);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(m2);

        CGS_ChainWriter ab = cgs_writer(&a, &b);
        cgs_append(&ab, "order");

        ASSERT_TRUE(cgs_equal(a, b));
    }

    TEST("CGS_ChainWriter: error from one destination propagates");
    {
        /* second sink always fails → the chain call reports the error */
        CGS_DStr d = cgs_dstr_init();
        CGS_CustomWriter bad = { .base = { .write = failing_write }, .ctx = NULL };

        CGS_ChainWriter chain = cgs_writer(&d, &bad);
        CGS_Error e = cgs_append(&chain, "data");

        ASSERT_TRUE(e.ec == CGS_IO_ERROR);
        cgs_dstr_deinit(&d);
    }

    TEST("CGS_ChainWriter: destination too small reports DST_TOO_SMALL");
    {
        char big[64] = {0};
        char tiny[4] = {0};
        CGS_StrBuf a = cgs_strbuf_init_from_buf(big);
        CGS_StrBuf b = cgs_strbuf_init_from_buf(tiny);

        CGS_ChainWriter chain = cgs_writer(&a, &b);
        CGS_Error e = cgs_append(&chain, "way too long for tiny");

        ASSERT_TRUE(e.ec == CGS_DST_TOO_SMALL);
    }

    TEST("CGS_ChainWriter: tee a value while measuring its length");
    {
        /* common use: write to the real sink and count in one pass */
        CGS_DStr out = cgs_dstr_init();
        unsigned int len = 0;

        CGS_ChainWriter tee = cgs_writer(&out, &len);
        cgs_appendf(&tee, "%[]-%[]", "id", 99);

        ASSERT_TRUE(cgs_equal(out, "id-99"));
        ASSERT_TRUE(len == cgs_len(out));
        cgs_dstr_deinit(&out);
    }

    TEST("CGS_ChainWriter: doc example");
    {
        char out[32];
        CGS_DStr log = cgs_dstr_init();
        CGS_Writer *both = cgs_writer_ptr(stdout, &log);
        int saved = capture_stdout_begin();
        CGS_Error err = cgs_appendf(both, "id: %[]\n", 42);
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&log, "id: 42\n"));
        ASSERT_TRUE(strcmp(out, "id: 42\n") == 0);
        cgs_dstr_deinit(&log);
    }

    TEST("CGS_ChainWriter: error from the first destination propagates");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_CustomWriter bad = {.base = {.write = failing_write}};
        CGS_ChainWriter chain = cgs_writer(&bad, &d);
        ASSERT_EQ(cgs_append(&chain, "data").ec, CGS_IO_ERROR);
        cgs_dstr_deinit(&d);
    }
}
