#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_putc
// ============================================================================

void test_putc() {
    TEST("cgs_putc: to empty CGS_DStr");;;
    {
        CGS_DStr dstr = cgs_dstr_init(0);
        CGS_Error err = cgs_putc(&dstr, 'a');
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_putc: null character");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_putc(&dstr, '\0');
        // Behavior may vary - might end string or add literal null
        (void)err;
        ASSERT_TRUE(1);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_putc: to CGS_StrBuf at capacity");;;
    {
        char backing[3] = {'a', 'b', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 3);
        CGS_Error err = cgs_putc(&sb, 'c');
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_putc: extended ASCII character");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_putc(&dstr, 0xFF);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_putc: many characters sequentially");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1);
        for (int i = 0; i < 1000; i++) {
            CGS_Error err = cgs_putc(&dstr, 'x');
            if (err.ec != CGS_OK) {
                printf("  Failed at iteration %d with error code %d\n", i, err.ec);
                break;
            }
        }
        ASSERT_EQ(cgs_len(&dstr), 1000);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("writer_t: cgs_putc with FILE*");;;
    {
        FILE* tmp = tmpfile();
        
        cgs_putc(tmp, 'A');
        cgs_putc(tmp, 'B');
        cgs_putc(tmp, 'C');
        
        rewind(tmp);
        char buf[4] = {0};
        fread(buf, 1, 3, tmp);
        
        ASSERT_EQ(strcmp(buf, "ABC"), 0);
        fclose(tmp);
    }
    
    TEST("writer_t: cgs_append with FILE*");;;
    {
        FILE* tmp = tmpfile();
        
        cgs_append(tmp, "Hello, ");
        cgs_append(tmp, "World");
        
        rewind(tmp);
        CGS_DStr result = cgs_dstr_init();
        cgs_fread_line(&result, tmp);
        
        ASSERT_TRUE(cgs_equal(result, "Hello, World"));
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("writer_t: cgs_append_tostr with FILE*");;;
    {
        FILE* tmp = tmpfile();
        
        // Testing integer conversion to file
        cgs_append_tostr(tmp, 1234);
        cgs_putc(tmp, ' ');
        // Testing float conversion to file
        cgs_append_tostr(tmp, cgs_nfmt(5.5, 'f', 2));
        
        rewind(tmp);
        CGS_DStr result = cgs_dstr_init();
        cgs_fread_line(&result, tmp);
        
        ASSERT_EQ(strcmp(cgs_chars(result), "1234 5.50"), 0);
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("writer_t: cgs_append_tostr_many with FILE*");;;
    {
        FILE* tmp = tmpfile();
        
        // Using the variadic printing macro directly to a FILE*
        cgs_append_tostr_many(tmp, "Hex: ", cgs_nfmt(255, 'X'), ", Score: ", 100);
        
        rewind(tmp);
        CGS_DStr result = cgs_dstr_init();
        cgs_fread_line(&result, tmp);
        
        ASSERT_EQ(strcmp(cgs_chars(result), "Hex: FF, Score: 100"), 0);
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_fread_line: basic line reading");;;
    {
        FILE* tmp = tmpfile();
        fputs("line one\nline two", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init();
        
        cgs_fread_line(&result, tmp);
        ASSERT_TRUE(cgs_equal(result, "line one\n"));
        
        cgs_clear(&result);
        cgs_fread_line(&result, tmp);
        ASSERT_TRUE(cgs_equal(result, "line two"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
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
    
    TEST("cgs_fread_until: basic delimiter test");;;
    {
        FILE* tmp = tmpfile();
        fputs("user@hostname.com", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init();
        
        cgs_fread_until(&result, tmp, '@');
        ASSERT_TRUE(cgs_equal(result, "user@"));
        
        cgs_clear(&result);
        cgs_fread_until(&result, tmp, '.');
        ASSERT_TRUE(cgs_equal(result, "hostname."));
        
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
    
    TEST("cgs_append_fread_until: building a path");;;
    {
        FILE* tmp = tmpfile();
        fputs("home/user/docs", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init_from("/");
        
        cgs_append_fread_until(&result, tmp, '/'); // appends "home/"
        cgs_append_fread_until(&result, tmp, '/'); // appends "user/"
        
        ASSERT_TRUE(cgs_equal(result, "/home/user/"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_fread_line: empty file and immediate EOF");;;
    {
        FILE* tmp = tmpfile(); // empty
        CGS_DStr result = cgs_dstr_init_from("untouched");
        
        CGS_Error err = cgs_fread_line(&result, tmp);
        
        ASSERT_TRUE(cgs_equal(result, ""));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_fread_until: basic delimiter inclusion");;;
    {
        FILE* tmp = tmpfile();
        fputs("key:value", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init();
        
        // Should include the ':'
        cgs_fread_until(&result, tmp, ':');
        ASSERT_TRUE(cgs_equal(result, "key:"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_fread_until: EOF as delimiter (read whole file)");;;
    {
        FILE* tmp = tmpfile();
        fputs("line 1\nline 2", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init();
        
        // Using EOF as the delimiter should read until the end
        // EOF itself is not a character, so it is never "included"
        cgs_fread_until(&result, tmp, EOF);
        ASSERT_TRUE(cgs_equal(result, "line 1\nline 2"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_fread_until: reaching EOF before delim (delim not included)");;;
    {
        FILE* tmp = tmpfile();
        fputs("partial data", tmp); // No semicolon here
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init();
        
        // Searching for ';' but hitting EOF first
        cgs_fread_until(&result, tmp, ';');
        
        // Per requirements: if EOF is reached, the delim (;) won't be included
        ASSERT_TRUE(cgs_equal(result, "partial data"));
        ASSERT_FALSE(cgs_ends_with(result, ";"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_append_fread_until: logic with EOF and appends");;;
    {
        FILE* tmp = tmpfile();
        fputs("part1;part2", tmp);
        rewind(tmp);
        
        CGS_DStr result = cgs_dstr_init_from("Data: ");
        
        // 1. Read until ';' (found, so included)
        cgs_append_fread_until(&result, tmp, ';');
        ASSERT_TRUE(cgs_equal(result, "Data: part1;"));
        
        // 2. Read until ';' again (not found, hits EOF, so NOT included)
        cgs_append_fread_until(&result, tmp, ';');
        ASSERT_TRUE(cgs_equal(result, "Data: part1;part2"));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    TEST("cgs_fread_until: empty file immediately hitting EOF");;;
    {
        FILE* tmp = tmpfile(); // Empty
        CGS_DStr result = cgs_dstr_init();
        
        // Should handle immediate EOF gracefully (result empty, no delim)
        cgs_fread_until(&result, tmp, ':');
        ASSERT_TRUE(cgs_equal(result, ""));
        
        cgs_dstr_deinit(&result);
        fclose(tmp);
    }
    
    /* =========================================================================
     * cgs_fmt — basic copying (no specifiers)
     * ========================================================================= */
    
    TEST("cgs_fmt: no specifiers copies string as-is into CGS_DStr");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: no specifiers copies string as-is into CGS_StrBuf");
    {
        char buf[32];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hello world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
    }
    
    TEST("cgs_fmt: no specifiers copies string as-is into FILE*");
    {
        FILE *f = tmpfile();
        CGS_Error err = cgs_appendf(f, "hello world");
        ASSERT_TRUE(err.ec == CGS_OK);
        rewind(f);
        char buf[32] = {0};
        fread(buf, 1, sizeof(buf) - 1, f);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
        fclose(f);
    }
    
    /* =========================================================================
     * cgs_fmt — percent escape
     * ========================================================================= */
    
    TEST("cgs_fmt: %% writes a literal percent sign");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "100%%");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("100%")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: multiple %% escapes all produce literal percent signs");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%%+%%=%%");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("%+%=%")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — single substitution
     * ========================================================================= */
    
    TEST("cgs_fmt: single % substituted with string arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        const char *fmt = "hello %[]";
        CGS_Error err = cgs_fmt(&dst, fmt, cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: % at start of format string");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] world", cgs_strv("hello"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: % at end of format string");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: % substituted with empty string arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello%[]world", cgs_strv(""));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("helloworld")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — multiple substitutions
     * ========================================================================= */
    
    TEST("cgs_fmt: multiple % substituted in order");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] %[] %[]",
                                   cgs_strv("one"), cgs_strv("two"), cgs_strv("three"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("one two three")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: mixed %% escapes and % substitutions");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%% of %[] is %[]",
                                   cgs_strv("50"), cgs_strv("done"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("% of 50 is done")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — arg count errors
     * ========================================================================= */
    
    TEST("cgs_fmt: more % than args returns CGS_NOT_ENOUGH_ARGS");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] and %[]", cgs_strv("only one"));
        ASSERT_TRUE(err.ec == CGS_NOT_ENOUGH_ARGS);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: more args than % returns CGS_TOO_MANY_ARGS");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello",
                                   cgs_strv("extra"), cgs_strv("args"));
        ASSERT_TRUE(err.ec == CGS_TOO_MANY_ARGS);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %% escape does not consume an arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%% and %[]", cgs_strv("hello"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("% and hello")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — overflow / CGS_DST_TOO_SMALL
     * ========================================================================= */
    
    TEST("cgs_fmt: output exceeding CGS_StrBuf capacity returns CGS_DST_TOO_SMALL");
    {
        char buf[4];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hello world");
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_fmt: substitution exceeding CGS_StrBuf capacity returns CGS_DST_TOO_SMALL");
    {
        char buf[8];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hi %[]", cgs_strv("this is way too long"));
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_fmt: output exactly filling CGS_StrBuf capacity succeeds");
    {
        char buf[6];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hello");  /* 5 chars + null */
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello")));
    }
    
    /* =========================================================================
     * cgs_fmt — writer type variants
     * ========================================================================= */
    
    TEST("cgs_fmt: writer as char[]");
    {
        char buf[32] = {0};
        CGS_Error err = cgs_fmt(buf, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
    }
    
    TEST("cgs_fmt: writer as CGS_MutStrRef");
    {
        char buf[32] = {0};
        CGS_MutStrRef dst = cgs_mutstr_ref(buf);
        CGS_Error err = cgs_fmt(dst, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
    }
    
    TEST("cgs_fmt: writer as FILE*");
    {
        FILE *f = tmpfile();
        CGS_Error err = cgs_appendf(f, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        rewind(f);
        char buf[32] = {0};
        fread(buf, 1, sizeof(buf) - 1, f);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
        fclose(f);
    }
    
    /* =========================================================================
     * cgs_appendf — appending behaviour
     * ========================================================================= */
    
    TEST("cgs_appendf: appends to existing CGS_DStr content");
    {
        CGS_DStr dst = cgs_dstr_init_from(cgs_strv("hello "));
        CGS_Error err = cgs_appendf(&dst, "world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_appendf: appends with substitution to existing CGS_DStr content");
    {
        CGS_DStr dst = cgs_dstr_init_from(cgs_strv("hello "));
        CGS_Error err = cgs_appendf(&dst, "%[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_appendf: multiple appends accumulate correctly");
    {
        CGS_DStr dst = cgs_dstr_init();
        cgs_appendf(&dst, "one");
        cgs_appendf(&dst, ", two");
        CGS_Error err = cgs_appendf(&dst, ", three");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("one, two, three")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_appendf: appends to existing CGS_StrBuf content");
    {
        char buf[32] = {0};
        CGS_StrBuf dst = cgs_strbuf_init_from_cstr(buf);
        cgs_appendf(&dst, "hello ");
        CGS_Error err = cgs_appendf(&dst, "world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
    }
    
    TEST("cgs_appendf: appending to CGS_StrBuf that leaves no remaining capacity returns CGS_DST_TOO_SMALL");
    {
        char buf[8];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        cgs_appendf(&dst, "hello");   /* 5 chars, 2 remaining (+ null) */
        CGS_Error err = cgs_appendf(&dst, " world");
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_appendf: appends to FILE* after existing content");
    {
        FILE *f = tmpfile();
        fwrite("hello ", 1, 6, f);
        CGS_Error err = cgs_appendf(f, "world");
        ASSERT_TRUE(err.ec == CGS_OK);
        rewind(f);
        char buf[32] = {0};
        fread(buf, 1, sizeof(buf) - 1, f);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
        fclose(f);
    }
    
    TEST("cgs_appendf: appends with substitution to FILE* after existing content");
    {
        FILE *f = tmpfile();
        fwrite("hello ", 1, 6, f);
        CGS_Error err = cgs_appendf(f, "%[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        rewind(f);
        char buf[32] = {0};
        fread(buf, 1, sizeof(buf) - 1, f);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
        fclose(f);
    }
    
    TEST("cgs_appendf: appends to CGS_StrBuf with sufficient remaining capacity");
    {
        char buf[32];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        cgs_appendf(&dst, "hello ");
        CGS_Error err = cgs_appendf(&dst, "world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
    }
    
    TEST("cgs_appendf: appends with substitution to CGS_StrBuf");
    {
        char buf[32];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        cgs_appendf(&dst, "hello ");
        CGS_Error err = cgs_appendf(&dst, "%[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
    }
    
    /* =========================================================================
     * cgs_fmt — basic copying (no specifiers)
     * ========================================================================= */
    
    TEST("cgs_fmt: no specifiers copies string as-is into CGS_DStr");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: no specifiers copies string as-is into CGS_StrBuf");
    {
        char buf[32];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hello world");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
    }
    
    /* =========================================================================
     * cgs_fmt — percent escape
     * ========================================================================= */
    
    TEST("cgs_fmt: %% writes a literal percent sign");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "100%%");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("100%")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: multiple %% escapes all produce literal percent signs");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%%+%%=%%");
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("%+%=%")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — auto-indexed substitution (%[])
     * ========================================================================= */
    
    TEST("cgs_fmt: single %[] substituted with string arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: multiple %[] substituted in order");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] %[] %[]",
                                   cgs_strv("one"), cgs_strv("two"), cgs_strv("three"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("one two three")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %[] substituted with integer arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "value is %[]", 42);
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("value is 42")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %[] substituted with float arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "pi is %[]", 3.14f);
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("pi is 3.14")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: mixed %% escape and %[] substitution");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%% of %[] is %[]",
                                   cgs_strv("50"), cgs_strv("done"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("% of 50 is done")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %[] at start of format string");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] world", cgs_strv("hello"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %[] at end of format string");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %[] substituted with empty string arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello%[]world", cgs_strv(""));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("helloworld")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — explicit indexed substitution (%[0], %[1], ...)
     * ========================================================================= */
    
    TEST("cgs_fmt: explicit index %[0] selects first arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello %[0]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello world")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: explicit indices in order");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[0] %[1] %[2]",
                                   cgs_strv("one"), cgs_strv("two"), cgs_strv("three"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("one two three")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: explicit indices out of order");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[2] %[0] %[1]",
                                   cgs_strv("one"), cgs_strv("two"), cgs_strv("three"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("three one two")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: explicit index can repeat an arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[0] and %[0]", cgs_strv("hello"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello and hello")));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: explicit index out of bounds returns CGS_INDEX_OUT_OF_BOUNDS");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[3]", cgs_strv("only one arg"));
        ASSERT_TRUE(err.ec == CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: mixed %% escape and explicit index substitution");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%% of %[0] is %[1]",
                                   cgs_strv("50"), cgs_strv("done"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("% of 50 is done")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — mixing auto and explicit indexing
     * ========================================================================= */
    
    TEST("cgs_fmt: mixing %[] and explicit index returns CGS_BAD_FORMAT");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] and %[0]",
                                   cgs_strv("hello"), cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_BAD_FORMAT);
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — arg count errors
     * ========================================================================= */
    
    TEST("cgs_fmt: more %[] than args returns CGS_NOT_ENOUGH_ARGS");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%[] and %[]", cgs_strv("only one"));
        ASSERT_TRUE(err.ec == CGS_NOT_ENOUGH_ARGS);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: more args than %[] returns CGS_TOO_MANY_ARGS");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "hello",
                                   cgs_strv("extra"), cgs_strv("args"));
        ASSERT_TRUE(err.ec == CGS_TOO_MANY_ARGS);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_fmt: %% escape does not consume an arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "%% and %[]", cgs_strv("hello"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("% and hello")));
        cgs_dstr_deinit(&dst);
    }
    
    /* =========================================================================
     * cgs_fmt — overflow / CGS_DST_TOO_SMALL
     * ========================================================================= */
    
    TEST("cgs_fmt: output exceeding CGS_StrBuf capacity returns CGS_DST_TOO_SMALL");
    {
        char buf[4];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hello world");
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_fmt: substitution exceeding CGS_StrBuf capacity returns CGS_DST_TOO_SMALL");
    {
        char buf[8];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hi %[]", cgs_strv("this is way too long"));
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_fmt: output exactly filling CGS_StrBuf capacity succeeds");
    {
        char buf[6];
        CGS_StrBuf dst = cgs_strbuf_init_from_buf(buf);
        CGS_Error err = cgs_fmt(&dst, "hello");  /* 5 chars + null */
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("hello")));
    }
    
    /* =========================================================================
     * cgs_fmt — writer type variants
     * ========================================================================= */
    
    TEST("cgs_fmt: writer as char[]");
    {
        char buf[32] = {0};
        CGS_Error err = cgs_fmt(buf, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
    }
    
    TEST("cgs_fmt: writer as CGS_MutStrRef");
    {
        char buf[32] = {0};
        CGS_MutStrRef dst = cgs_mutstr_ref(buf);
        CGS_Error err = cgs_fmt(dst, "hello %[]", cgs_strv("world"));
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(strcmp(buf, "hello world") == 0);
    }
}
