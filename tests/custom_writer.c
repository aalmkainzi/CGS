#include "test_common.h"
#define cgs_debug_break()


/* ── a custom writer that counts bytes and records the last chunk ── */

static CGS_Error count_lines(CGS_Writer *dst, CGS_StrView data)
{
    unsigned int *lines = ((CGS_CustomWriter *)dst)->ctx;
    *lines += cgs_count(data, "\n");
    return (CGS_Error){CGS_OK};
}

void test_custom_writer(void)
{
    /* ════════════════════════════════════════════════════════════
     * CGS_CustomWriter
     * ════════════════════════════════════════════════════════════ */

    TEST("CGS_CustomWriter: cgs_append routes through the callback");
    {
        CountCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = count_write }, .ctx = &ctx };

        cgs_append(&cw, "hello");

        ASSERT_TRUE(ctx.total == 5);
        ASSERT_TRUE(ctx.calls >= 1);
        ASSERT_STR_EQ(ctx.last, "hello");
    }

    TEST("CGS_CustomWriter: multiple appends accumulate in ctx");
    {
        CountCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = count_write }, .ctx = &ctx };

        cgs_append(&cw, "abc");
        cgs_append(&cw, "de");

        ASSERT_TRUE(ctx.total == 5);
        ASSERT_STR_EQ(ctx.last, "de");
    }

    TEST("CGS_CustomWriter: cgs_putc reaches the callback");
    {
        CountCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = count_write }, .ctx = &ctx };

        cgs_putc(&cw, 'x');

        ASSERT_TRUE(ctx.total == 1);
        ASSERT_STR_EQ(ctx.last, "x");
    }

    TEST("CGS_CustomWriter: cgs_appendf routes formatted output");
    {
        CountCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = count_write }, .ctx = &ctx };

        cgs_appendf(&cw, "%[] + %[] = %[]", 1, 2, 3);

        /* "1 + 2 = 3" is 9 chars total, however many chunks it arrives in */
        ASSERT_TRUE(ctx.total == 9);
    }

    TEST("CGS_CustomWriter: cgs_append_tostr_many routes all args");
    {
        CountCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = count_write }, .ctx = &ctx };

        cgs_append_tostr_many(&cw, "ab", 42, "!");

        /* "ab" + "42" + "!" = 5 chars */
        ASSERT_TRUE(ctx.total == 5);
    }

    TEST("CGS_CustomWriter: transforming writer uppercases appended text");
    {
        UpperCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = upper_write }, .ctx = &ctx };

        cgs_append(&cw, "hello, world");

        ASSERT_STR_EQ(ctx.buf, "HELLO, WORLD");
        ASSERT_TRUE(ctx.len == 12);
    }

    TEST("CGS_CustomWriter: transforming writer works with cgs_appendf");
    {
        UpperCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = upper_write }, .ctx = &ctx };

        cgs_appendf(&cw, "value is %[]", "forty two");

        ASSERT_STR_EQ(ctx.buf, "VALUE IS FORTY TWO");
    }

    TEST("CGS_CustomWriter: empty append does not corrupt ctx");
    {
        UpperCtx ctx = {0};
        CGS_CustomWriter cw = { .base = { .write = upper_write }, .ctx = &ctx };

        cgs_append(&cw, "");

        ASSERT_TRUE(ctx.len == 0);
        ASSERT_STR_EQ(ctx.buf, "");
    }

    TEST("CGS_CustomWriter: two writers with separate ctx stay independent");
    {
        CountCtx c1 = {0}, c2 = {0};
        CGS_CustomWriter w1 = { .base = { .write = count_write }, .ctx = &c1 };
        CGS_CustomWriter w2 = { .base = { .write = count_write }, .ctx = &c2 };

        cgs_append(&w1, "aaa");
        cgs_append(&w2, "bb");

        ASSERT_TRUE(c1.total == 3);
        ASSERT_TRUE(c2.total == 2);
    }

    TEST("CGS_CustomWriter: error from the callback propagates to the caller");
    {
        CGS_CustomWriter cw = { .base = { .write = failing_write }, .ctx = NULL };

        CGS_Error e = cgs_append(&cw, "anything");
        ASSERT_TRUE(e.ec == CGS_IO_ERROR);
    }

    TEST("CGS_CustomWriter: NULL ctx is fine when the callback ignores it");
    {
        CGS_CustomWriter cw = { .base = { .write = failing_write }, .ctx = NULL };

        CGS_Error e = cgs_putc(&cw, 'z');
        ASSERT_TRUE(e.ec == CGS_IO_ERROR);
    }

    TEST("CGS_CustomWriter: doc example");
    {
        unsigned int lines = 0;
        CGS_CustomWriter writer = {.base = {.write = count_lines}, .ctx = &lines};
        cgs_appendf(&writer, "id: %[]\n  email: %[]\n", 42, "a@b.c");
        ASSERT_EQ(lines, 2);
    }
}
