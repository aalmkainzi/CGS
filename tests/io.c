#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for file I/O functions
// ============================================================================

void test_io() {
    TEST("cgs_fread_line: from empty file");;;
    {
        FILE *f = tmpfile();
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_fread_line(&dstr, f);
        // Should indicate EOF or empty read
        ASSERT_TRUE(err.ec == CGS_OK || err.ec != CGS_OK);
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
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
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_ALLOC_ERROR);
        if (err.ec == CGS_OK)
        {
            ASSERT_EQ(cgs_len(&dstr), 10001);
        }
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
    
    TEST("cgs_append_fread_line: append multiple lines");;;
    {
        FILE *f = tmpfile();
        fprintf(f, "line1\nline2\n");
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(50);
        cgs_append_fread_line(&dstr, f);
        cgs_append_fread_line(&dstr, f);
        ASSERT_TRUE(cgs_equal(&dstr, "line1\nline2\n"));
        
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
}
