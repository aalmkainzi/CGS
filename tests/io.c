#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for file I/O functions
// ============================================================================

void test_io() {
    TEST("cgs_fread_line: very long line");;;
    {
        FILE *f = tmpfile();
        for (int i = 0; i < 10000; i++)
        {
            fputc('x', f);
        }
        fputc('\n', f);
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_fread_line(&dstr, f);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 10001);
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_fread_line: line without newline");;;
    {
        FILE *f = tmpfile();
        fprintf(f, "no newline");
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(20);
        CGS_Error err = cgs_fread_line(&dstr, f);
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        ASSERT_TRUE(cgs_equal(&dstr, "no newline"));
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_fread_line: multiple calls");;;
    {
        FILE *f = tmpfile();
        fprintf(f, "line1\nline2\nline3\n");
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(20);
        cgs_fread_line(&dstr, f);
        ASSERT_TRUE(cgs_equal(&dstr, "line1\n"));
        
        cgs_clear(&dstr);
        cgs_fread_line(&dstr, f);
        ASSERT_TRUE(cgs_equal(&dstr, "line2\n"));
        
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_fread_until: clears dst and reads up to and including delim");
    {
        FILE *f = tmpfile();
        fputs("a,b,c", f);
        rewind(f);
        CGS_DStr dstr = cgs_dstr_init_from("old");
        CGS_Error err = cgs_fread_until(&dstr, f, ',');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "a,"));
        err = cgs_fread_until(&dstr, f, ',');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "b,"));
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_fread_until: EOF reads the rest of the stream");
    {
        FILE *f = tmpfile();
        fputs("line1\nline2\nend", f);
        rewind(f);
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_fread_until(&dstr, f, EOF);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "line1\nline2\nend"));
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_fread_until: delim missing returns CGS_NOT_FOUND");
    {
        FILE *f = tmpfile();
        fputs("no delim here", f);
        rewind(f);
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_fread_until(&dstr, f, '#');
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_fread_until: fixed capacity too small, rest stays in the stream");
    {
        FILE *f = tmpfile();
        fputs("abcdef;tail", f);
        rewind(f);
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 4);
        CGS_Error err = cgs_fread_until(&sb, f, ';');
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
        CGS_DStr rest = cgs_dstr_init();
        err = cgs_fread_until(&rest, f, ';');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&rest, "def;"));
        fclose(f);
        cgs_dstr_deinit(&rest);
    }

    TEST("cgs_append_fread_until: keeps dst and appends");
    {
        FILE *f = tmpfile();
        fputs("k=v;", f);
        rewind(f);
        char buf[16] = "pre:";
        CGS_Error err = cgs_append_fread_until(buf, f, '=');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "pre:k="));
        err = cgs_append_fread_until(buf, f, EOF);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "pre:k=v;"));
        fclose(f);
    }

    TEST("cgs_append_fread_line: fixed capacity too small appends what fits");
    {
        FILE *f = tmpfile();
        fputs("12345\n", f);
        rewind(f);
        char buf[6] = "ab";
        CGS_Error err = cgs_append_fread_line(buf, f);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "ab123"));
        char rest[8];
        err = cgs_fread_line(rest, f);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(rest, "45\n"));
        fclose(f);
    }

    TEST("cgs_fread_line: at the end of the stream returns CGS_NOT_FOUND and clears dst");
    {
        FILE *f = tmpfile();
        CGS_DStr dstr = cgs_dstr_init_from("stale");
        CGS_Error err = cgs_fread_line(&dstr, f);
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_len(&dstr), 0);
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_fread_until: high byte delim");
    {
        FILE *f = tmpfile();
        fputs("ab\xff" "cd", f);
        rewind(f);
        char buf[8];
        CGS_Error err = cgs_fread_until(buf, f, 0xff);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "ab\xff"));
        fclose(f);
    }

    TEST("cgs_append_fread_line: appending multiple lines");;;
    {
        FILE* tmp = tmpfile();
        fputs("first\nsecond", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init_from("init:");
        
        cgs_append_fread_line(&result, tmp); // appends "first\n"
        cgs_append_fread_line(&result, tmp); // appends "second"
        
        ASSERT_TRUE(cgs_equal(result, "init:first\nsecond"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }

    TEST("cgs_fread_until: read until EOF (delimiter not found)");;;
    {
        FILE* tmp = tmpfile();
        fputs("hello world", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init();
        
        // Search for '!' which doesn't exist
        cgs_fread_until(&result, tmp, '!');
        ASSERT_TRUE(cgs_equal(result, "hello world"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }

    TEST("cgs_fread_until family: DStr that cannot grow midway, the rest stays in the stream");
    {
        // when the allocation fails isn't documented, only that no character is lost
        CGS_DStr input = cgs_dstr_init();
        for (int i = 0; i < 10000; i++)
            cgs_putc(&input, (char)('a' + i % 26));
        cgs_putc(&input, '\n');
        FILE *f = tmpfile();
        cgs_append(f, &input);
        for (int i = 0; i < 4; i++)
        {
            TestAllocator ta = make_test_allocator(-1);
            CGS_DStr d = cgs_dstr_init(0, &ta.base);
            ta.fail_after = 1;
            rewind(f);
            CGS_Error err = i == 0 ? cgs_fread_until(&d, f, '\n')
                          : i == 1 ? cgs_fread_line(&d, f)
                          : i == 2 ? cgs_append_fread_until(&d, f, '\n')
                          :          cgs_append_fread_line(&d, f);
            // a single allocation may already be enough for everything
            ASSERT_EQ(err.ec, ta.failures > 0 ? CGS_ALLOC_ERROR : CGS_OK);
            CGS_DStr all = cgs_dstr_init_from(&d);
            ASSERT_EQ(cgs_append_fread_until(&all, f, EOF).ec, CGS_OK);
            ASSERT_TRUE(cgs_equal(&all, &input));
            cgs_dstr_deinit(&all);
            cgs_dstr_deinit(&d);
        }
        cgs_dstr_deinit(&input);
        fclose(f);
    }

    TEST("cgs_fread_until, cgs_append_fread_until: reading an empty stream to EOF leaves dst empty and null-terminated");
    {
        FILE *f = tmpfile();
        CGS_DStr a = cgs_dstr_init();
        CGS_DStr b = cgs_dstr_init();
        CGS_Error e1 = cgs_fread_until(&a, f, EOF);
        CGS_Error e2 = cgs_append_fread_until(&b, f, EOF);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(a.chars && a.chars[0] == '\0');
        ASSERT_TRUE(b.chars && b.chars[0] == '\0');
        ASSERT_EQ(cgs_len(&a), 0);
        ASSERT_EQ(cgs_len(&b), 0);
        fclose(f);
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
    }

    FOR_EACH_MUTSTR("cgs_fread_until: every mutstr_t type, clears dst", "old contents",
        FILE *f = tmpfile();
        fputs("ab;cd\nrest", f);
        rewind(f);
        ASSERT_EQ(cgs_fread_until(dst, f, ';').ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ab;"));
        fclose(f));

    FOR_EACH_GROWABLE("cgs_fread_line, cgs_append_fread_until, cgs_append_fread_line: every mutstr_t type", "old",
        FILE *f = tmpfile();
        fputs("ab\ncd;ef\ngh", f);
        rewind(f);
        ASSERT_EQ(cgs_fread_line(dst, f).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ab\n"));
        ASSERT_EQ(cgs_append_fread_until(dst, f, ';').ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ab\ncd;"));
        ASSERT_EQ(cgs_append_fread_line(dst, f).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ab\ncd;ef\n"));
        ASSERT_EQ(cgs_append_fread_until(dst, f, EOF).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ab\ncd;ef\ngh"));
        fclose(f));

    TEST("cgs_fread_until: what is read fits exactly");
    {
        FILE *f = tmpfile();
        fputs("ab;xyz", f);
        rewind(f);
        char buf[4] = "";
        ASSERT_EQ(cgs_fread_until(buf, f, ';').ec, CGS_OK);
        ASSERT_STR_EQ(buf, "ab;");
        ASSERT_EQ(cgs_fread_until(buf, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "xyz");
        fclose(f);
    }

    TEST("cgs_fread_until: the stream ends without delim exactly when dst is full");
    {
        FILE *f = tmpfile();
        fputs("abc", f);
        rewind(f);
        char buf[4] = "";
        ASSERT_EQ(cgs_fread_until(buf, f, ';').ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "abc");
        fclose(f);
    }

    TEST("cgs_fread_until: reading to EOF into a dst that is too small");
    {
        FILE *f = tmpfile();
        fputs("abcdef", f);
        rewind(f);
        GUARDED_STRBUF(sb, mem, 4, "x");
        char rest[8] = "";
        ASSERT_EQ(cgs_fread_until(&sb, f, EOF).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "abc");
        ASSERT_TRUE(guard_ok(mem, 4));
        ASSERT_EQ(cgs_fread_until(rest, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "def");
        fclose(f);
    }

    TEST("cgs_fread_line: too small, the rest of the line stays in the stream");
    {
        FILE *f = tmpfile();
        fputs("abcdef\nnext\n", f);
        rewind(f);
        char buf[4] = "";
        char rest[8] = "";
        ASSERT_EQ(cgs_fread_line(buf, f).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "abc");
        ASSERT_EQ(cgs_fread_line(rest, f).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "def\n");
        fclose(f);
    }

    TEST("cgs_fread_until: delim 0 and bytes after it");
    {
        FILE *f = tmpfile();
        fwrite("ab\0cd", 1, 5, f);
        rewind(f);
        CGS_DStr d = cgs_dstr_init();
        ASSERT_EQ(cgs_fread_until(&d, f, 0).ec, CGS_OK);
        ASSERT_EQ(cgs_len(&d), 3);
        ASSERT_TRUE(cgs_len(&d) == 3 && memcmp(d.chars, "ab\0", 4) == 0);
        ASSERT_EQ(cgs_fread_until(&d, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "cd");
        cgs_dstr_deinit(&d);
        fclose(f);
    }

    TEST("cgs_fread_until: a 0xff byte is not EOF");
    {
        FILE *f = tmpfile();
        fputs("a\xff" "b", f);
        rewind(f);
        char buf[8] = "";
        ASSERT_EQ(cgs_fread_until(buf, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "a\xff" "b");
        fclose(f);
    }

    TEST("cgs_fread_until: delim is the first byte");
    {
        FILE *f = tmpfile();
        fputs(";a", f);
        rewind(f);
        char buf[8] = "old";
        ASSERT_EQ(cgs_fread_until(buf, f, ';').ec, CGS_OK);
        ASSERT_STR_EQ(buf, ";");
        fclose(f);
    }

    TEST("cgs_append_fread_until, cgs_append_fread_line: delim missing returns CGS_NOT_FOUND, keeps dst");
    {
        FILE *f = tmpfile();
        fputs("ab", f);
        rewind(f);
        char buf[16] = "> ";
        ASSERT_EQ(cgs_append_fread_until(buf, f, ';').ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "> ab");
        rewind(f);
        ASSERT_EQ(cgs_append_fread_line(buf, f).ec, CGS_NOT_FOUND);
        ASSERT_STR_EQ(buf, "> abab");
        fclose(f);
    }

    TEST("cgs_fread family: reading from a write-only stream returns CGS_IO_ERROR");
    {
        FILE *f = open_write_only_file("cgs_test_read_wo.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            char buf[16] = "old";
            CGS_DStr d = cgs_dstr_init_from("old");
            ASSERT_EQ(cgs_append_fread_until(buf, f, ';').ec, CGS_IO_ERROR);
            clearerr(f);
            ASSERT_EQ(cgs_append_fread_line(buf, f).ec, CGS_IO_ERROR);
            ASSERT_STR_EQ(buf, "old");
            clearerr(f);
            ASSERT_EQ(cgs_fread_until(buf, f, ';').ec, CGS_IO_ERROR);
            ASSERT_EQ(cgs_len(buf), 0);
            clearerr(f);
            ASSERT_EQ(cgs_fread_until(&d, f, EOF).ec, CGS_IO_ERROR);
            clearerr(f);
            ASSERT_EQ(cgs_fread_line(&d, f).ec, CGS_IO_ERROR);
            ASSERT_EQ(cgs_len(&d), 0);
            cgs_dstr_deinit(&d);
            fclose(f);
        }
        remove("cgs_test_read_wo.tmp");
    }

    TEST("cgs_fread_until family: DStr that cannot grow returns CGS_ALLOC_ERROR, nothing leaves the stream");
    {
        FILE *f = tmpfile();
        fputs("ab;cd\n", f);
        rewind(f);
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        char rest[16] = "";
        ASSERT_EQ(cgs_fread_until(&d, f, ';').ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_fread_line(&d, f).ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_append_fread_until(&d, f, ';').ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_append_fread_line(&d, f).ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_len(&d), 0);
        ASSERT_EQ(cgs_fread_until(rest, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "ab;cd\n");
        cgs_dstr_deinit(&d);
        fclose(f);
    }

    TEST("cgs_fread_until, cgs_append_fread_until: delim itself doesn't fit, it stays in the stream");
    {
        FILE *f = tmpfile();
        fputs("abc;x", f);
        rewind(f);
        char buf[4] = "";
        ASSERT_EQ(cgs_fread_until(buf, f, ';').ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "abc");
        ASSERT_EQ(cgs_append_fread_until(buf, f, ';').ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "abc");
        ASSERT_EQ(fgetc(f), ';');
        ASSERT_EQ(fgetc(f), 'x');
        fclose(f);
    }

    TEST("cgs_fread_until: null and 0xff bytes that don't fit stay in the stream");
    {
        FILE *f = tmpfile();
        fwrite("a\0\xff" "b", 1, 4, f);
        rewind(f);
        char buf[2] = "";
        ASSERT_EQ(cgs_fread_until(buf, f, EOF).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "a");
        ASSERT_EQ(fgetc(f), 0);
        buf[0] = 'c';
        ASSERT_EQ(cgs_append_fread_until(buf, f, EOF).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "c");
        ASSERT_EQ(fgetc(f), 0xff);
        ASSERT_EQ(fgetc(f), 'b');
        fclose(f);
    }

    // ── the append variants take any writer_t ────────────────────────────

    FOR_EACH_WRITER("cgs_append_fread_until, cgs_append_fread_line: every writer_t type", "ab;cd\nef",
        FILE *f = tmpfile();
        fputs("ab;cd\nef", f);
        rewind(f);
        ASSERT_EQ(cgs_append_fread_until(w, f, ';').ec, CGS_OK);
        ASSERT_EQ(cgs_append_fread_line(w, f).ec, CGS_OK);
        err = cgs_append_fread_until(w, f, EOF);
        fclose(f));

    FOR_EACH_WRITER("cgs_append_fread_until, cgs_append_fread_line: delim missing, every writer_t type", "abab",
        FILE *f = tmpfile();
        fputs("ab", f);
        rewind(f);
        ASSERT_EQ(cgs_append_fread_until(w, f, ';').ec, CGS_NOT_FOUND);
        rewind(f);
        ASSERT_EQ(cgs_append_fread_line(w, f).ec, CGS_NOT_FOUND);
        fclose(f));

    FOR_EACH_WRITER("cgs_append_fread_until, cgs_append_fread_line: empty stream, every writer_t type", "",
        FILE *f = tmpfile();
        ASSERT_EQ(cgs_append_fread_until(w, f, ';').ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_append_fread_line(w, f).ec, CGS_NOT_FOUND);
        err = cgs_append_fread_until(w, f, EOF);
        fclose(f));

    TEST("cgs_append_fread_until, cgs_append_fread_line: FILE* and unsigned int* keep what they had");
    {
        FILE *f = tmpfile();
        FILE *out = tmpfile();
        unsigned int n = 5;
        char buf[32];
        fputs("ab;cd\n", f);
        fputs("old:", out);
        rewind(f);
        ASSERT_EQ(cgs_append_fread_until(out, f, ';').ec, CGS_OK);
        ASSERT_EQ(cgs_append_fread_line(out, f).ec, CGS_OK);
        read_back(out, buf, sizeof buf);
        ASSERT_STR_EQ(buf, "old:ab;cd\n");
        rewind(f);
        ASSERT_EQ(cgs_append_fread_until(&n, f, ';').ec, CGS_OK);
        ASSERT_EQ(n, 8);
        ASSERT_EQ(cgs_append_fread_line(&n, f).ec, CGS_OK);
        ASSERT_EQ(n, 11);
        fclose(out);
        fclose(f);
    }

    TEST("cgs_append_fread_line: very long line to a writer");
    {
        FILE *f = tmpfile();
        CGS_DStr expected = cgs_dstr_init();
        for (int i = 0; i < 10000; i++)
            cgs_putc(&expected, (char)('a' + i % 26));
        cgs_putc(&expected, '\n');
        cgs_append(f, &expected);
        fputs("next", f);
        rewind(f);
        CGS_DStr d = cgs_dstr_init();
        unsigned int n = 0;
        ASSERT_EQ(cgs_append_fread_line(cgs_writer_ptr(&d, &n), f).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, &expected));
        ASSERT_EQ(n, 10001);
        ASSERT_EQ(cgs_append_fread_until(&n, f, EOF).ec, CGS_OK);
        ASSERT_EQ(n, 10005);
        cgs_dstr_deinit(&d);
        cgs_dstr_deinit(&expected);
        fclose(f);
    }

    TEST("cgs_append_fread_until: delim 0 is written to a writer");
    {
        FILE *f = tmpfile();
        fwrite("ab\0cd", 1, 5, f);
        rewind(f);
        CollectCtx ctx = {0};
        CGS_CustomWriter w = {.base = {.write = collect_write}, .ctx = &ctx};
        ASSERT_EQ(cgs_append_fread_until(&w, f, 0).ec, CGS_OK);
        ASSERT_EQ(ctx.len, 3);
        ASSERT_TRUE(memcmp(ctx.buf, "ab\0", 3) == 0);
        fclose(f);
    }

    TEST("cgs_append_fread_until, cgs_append_fread_line: a failing writer's error is returned, the rest stays in the stream");
    {
        FILE *f = tmpfile();
        fputs("abcdef;\n", f);
        rewind(f);
        LimitCtx a = {.max = 2};
        LimitCtx b = {.max = 3};
        LimitCtx c = {.max = 0};
        CGS_CustomWriter wa = {.base = {.write = limited_write}, .ctx = &a};
        CGS_CustomWriter wb = {.base = {.write = limited_write}, .ctx = &b};
        CGS_CustomWriter wc = {.base = {.write = limited_write}, .ctx = &c};
        char rest[16] = "";
        ASSERT_EQ(cgs_append_fread_until(&wa, f, ';').ec, CGS_ENCODING_ERROR);
        ASSERT_STR_EQ(a.buf, "ab");
        ASSERT_EQ(a.failures, 1);
        ASSERT_EQ(cgs_append_fread_line(&wb, f).ec, CGS_ENCODING_ERROR);
        ASSERT_STR_EQ(b.buf, "cde");
        ASSERT_EQ(b.failures, 1);
        ASSERT_EQ(cgs_append_fread_until(&wc, f, EOF).ec, CGS_ENCODING_ERROR);
        ASSERT_EQ(c.failures, 1);
        ASSERT_EQ(cgs_fread_until(rest, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "f;\n");
        fclose(f);
    }

    TEST("cgs_append_fread_until, cgs_append_fread_line: FILE* dst that can't be written returns CGS_IO_ERROR, nothing leaves the stream");
    {
        FILE *f = tmpfile();
        FILE *out = open_read_only_file("cgs_test_read_ro.tmp");
        ASSERT_NOT_NULL(out);
        if (out)
        {
            char rest[16] = "";
            fputs("ab;\n", f);
            rewind(f);
            ASSERT_EQ(cgs_append_fread_until(out, f, ';').ec, CGS_IO_ERROR);
            clearerr(out);
            ASSERT_EQ(cgs_append_fread_line(out, f).ec, CGS_IO_ERROR);
            ASSERT_EQ(cgs_fread_until(rest, f, EOF).ec, CGS_OK);
            ASSERT_STR_EQ(rest, "ab;\n");
            fclose(out);
        }
        remove("cgs_test_read_ro.tmp");
        fclose(f);
    }

    TEST("cgs_append_fread_until, cgs_append_fread_line: errors of the string behind a CGS_Writer* or CGS_ChainWriter*");
    {
        FILE *f = tmpfile();
        fputs("abcdefgh;\n", f);
        rewind(f);
        GUARDED_STRBUF(sb, mem, 4, "");
        unsigned int n = 0;
        CGS_ChainWriter chain = cgs_writer(&n, &sb);
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        char rest[16] = "";
        ASSERT_EQ(cgs_append_fread_until(cgs_writer_ptr(&sb), f, ';').ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "abc");
        cgs_clear(&sb);
        ASSERT_EQ(cgs_append_fread_line(&chain, f).ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "def");
        ASSERT_TRUE(guard_ok(mem, 4));
        ASSERT_EQ(cgs_append_fread_until(cgs_writer_ptr(&d), f, ';').ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_append_fread_line(cgs_writer_ptr(&d), f).ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_fread_until(rest, f, EOF).ec, CGS_OK);
        ASSERT_STR_EQ(rest, "gh;\n");
        cgs_dstr_deinit(&d);
        fclose(f);
    }

    TEST("cgs_append_fread_until, cgs_append_fread_line: reading fails, nothing reaches the writer");
    {
        FILE *f = open_write_only_file("cgs_test_read_wo.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            unsigned int n = 0;
            ASSERT_EQ(cgs_append_fread_until(&n, f, ';').ec, CGS_IO_ERROR);
            clearerr(f);
            ASSERT_EQ(cgs_append_fread_until(&n, f, EOF).ec, CGS_IO_ERROR);
            clearerr(f);
            ASSERT_EQ(cgs_append_fread_line(&n, f).ec, CGS_IO_ERROR);
            ASSERT_EQ(n, 0);
            fclose(f);
        }
        remove("cgs_test_read_wo.tmp");
    }
}
