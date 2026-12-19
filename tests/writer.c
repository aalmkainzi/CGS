#include "test_common.h"

// ============================================================================
// cgs_writer, cgs_writer_ptr
// ============================================================================

void test_writer() {
    /* ── cgs_writer ────────────────────────────────────────────────────── */

    TEST("cgs_writer: a pointer to the writer object of a char array is a writer_t");
    {
        char buf[32] = "> ";
        auto w = cgs_writer(buf);
        ASSERT_EQ(cgs_append(&w, "hello").ec, CGS_OK);
        ASSERT_EQ(cgs_putc(&w, '!').ec, CGS_OK);
        ASSERT_STR_EQ(buf, "> hello!");
    }

    TEST("cgs_writer: the writer object of a char array respects its size");
    {
        char buf[6] = "ab";
        auto w = cgs_writer(buf);
        ASSERT_EQ(cgs_append(&w, "0123456").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "ab012");
    }

    TEST("cgs_writer: a pointer to the writer object of a DStr is a writer_t");
    {
        CGS_DStr d = cgs_dstr_init();
        auto w = cgs_writer(&d);
        ASSERT_EQ(cgs_append(&w, "a").ec, CGS_OK);
        ASSERT_EQ(cgs_appendf(&w, "%[]", 1).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "a1");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_writer: a pointer to the writer object of a FILE* is a writer_t");
    {
        FILE *f = tmpfile();
        char out[16];
        auto w = cgs_writer(f);
        ASSERT_EQ(cgs_append(&w, "hello").ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "hello") == 0);
        fclose(f);
    }

    FOR_EACH_PLAIN_WRITER("cgs_writer: every writer_t type that is not a pointer to a writer object", "hello",
        auto obj = cgs_writer(w);
        err = cgs_append(&obj, "hello"));

    /* ── writer objects passed by value are returned unchanged ─────────── */

    TEST("cgs_writer: the writer object of a char array passed again is returned unchanged");
    {
        char buf[32] = "> ";
        auto first = cgs_writer(buf);
        auto again = cgs_writer(first);
        ASSERT_TRUE(_Generic(again, typeof(first): true, default: false));
        ASSERT_EQ(cgs_append(&again, "hello").ec, CGS_OK);
        ASSERT_STR_EQ(buf, "> hello");
    }

    TEST("cgs_writer: the writer object of a DStr passed again is returned unchanged");
    {
        CGS_DStr d = cgs_dstr_init();
        auto first = cgs_writer(&d);
        auto again = cgs_writer(first);
        ASSERT_TRUE(_Generic(again, typeof(first): true, default: false));
        ASSERT_EQ(cgs_append(&again, "ab").ec, CGS_OK);
        ASSERT_EQ(cgs_append(&first, "cd").ec, CGS_OK);
        ASSERT_STR_EQ(&d, "abcd");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_writer: a CGS_ChainWriter passed by value is returned unchanged");
    {
        CGS_DStr a = cgs_dstr_init();
        unsigned int n = 0;
        CGS_ChainWriter chain = cgs_writer(&a, &n);
        auto again = cgs_writer(chain);
        ASSERT_TRUE(_Generic(again, CGS_ChainWriter: true, default: false));
        ASSERT_EQ(cgs_append(&again, "hello").ec, CGS_OK);
        ASSERT_STR_EQ(&a, "hello");
        ASSERT_EQ(n, 5);
        cgs_dstr_deinit(&a);
    }

    TEST("cgs_writer: a CGS_CustomWriter passed by value is returned unchanged");
    {
        CollectCtx ctx = {0};
        CGS_CustomWriter custom = {.base = {.write = collect_write}, .ctx = &ctx};
        auto again = cgs_writer(custom);
        ASSERT_TRUE(_Generic(again, CGS_CustomWriter: true, default: false));
        ASSERT_TRUE(again.base.write == collect_write);
        ASSERT_TRUE(again.ctx == &ctx);
        ASSERT_EQ(cgs_append(&again, "hello").ec, CGS_OK);
        ASSERT_TRUE(strcmp(ctx.buf, "hello") == 0);
    }

    /* ── cgs_writer(a, b) ──────────────────────────────────────────────── */

    TEST("cgs_writer: two writers give a CGS_ChainWriter");
    {
        char buf[16] = "";
        unsigned int n = 0;
        auto both = cgs_writer(buf, &n);
        ASSERT_TRUE(_Generic(both, CGS_ChainWriter: true, default: false));
        ASSERT_EQ(cgs_append(&both, "abc").ec, CGS_OK);
        ASSERT_STR_EQ(buf, "abc");
        ASSERT_EQ(n, 3);
    }

    FOR_EACH_WRITER("cgs_writer: every writer_t type as the first of two", "hello",
        CGS_DStr other = cgs_dstr_init();
        CGS_ChainWriter both = cgs_writer(w, &other);
        err = cgs_append(&both, "hello");
        ASSERT_TRUE(cgs_equal(&other, "hello"));
        cgs_dstr_deinit(&other));

    FOR_EACH_WRITER("cgs_writer: every writer_t type as the second of two", "hello",
        CGS_DStr other = cgs_dstr_init();
        CGS_ChainWriter both = cgs_writer(&other, w);
        err = cgs_append(&both, "hello");
        ASSERT_TRUE(cgs_equal(&other, "hello"));
        cgs_dstr_deinit(&other));

    /* ── cgs_writer_ptr ────────────────────────────────────────────────── */

    FOR_EACH_WRITER("cgs_writer_ptr: every writer_t type", "hello",
        CGS_Writer *p = cgs_writer_ptr(w);
        err = cgs_append(p, "hello"));

    FOR_EACH_WRITER("cgs_writer_ptr: every writer_t type as the first of two", "hello",
        CGS_DStr other = cgs_dstr_init();
        CGS_Writer *both = cgs_writer_ptr(w, &other);
        err = cgs_append(both, "hello");
        ASSERT_TRUE(cgs_equal(&other, "hello"));
        cgs_dstr_deinit(&other));

    FOR_EACH_WRITER("cgs_writer_ptr: every writer_t type as the second of two", "hello",
        CGS_DStr other = cgs_dstr_init();
        CGS_Writer *both = cgs_writer_ptr(&other, w);
        err = cgs_append(both, "hello");
        ASSERT_TRUE(cgs_equal(&other, "hello"));
        cgs_dstr_deinit(&other));

    TEST("cgs_writer_ptr: the write callback receives all of the data");
    {
        CollectCtx ctx = {0};
        CGS_CustomWriter cw = {.base = {.write = collect_write}, .ctx = &ctx};
        CGS_Writer *w = cgs_writer_ptr(&cw);
        CGS_Error err = w->write(w, cgs_strv("direct"));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(strcmp(ctx.buf, "direct") == 0);
    }

    TEST("cgs_writer_ptr: errors of the wrapped writer are returned");
    {
        char small[4] = "";
        CGS_CustomWriter bad = {.base = {.write = failing_write}};
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        ASSERT_EQ(cgs_append(cgs_writer_ptr(small), "hello").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(small, "hel");
        ASSERT_EQ(cgs_append(cgs_writer_ptr(&bad), "hello").ec, CGS_IO_ERROR);
        ASSERT_EQ(cgs_append(cgs_writer_ptr(&d), "hello").ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&d);
    }

}
