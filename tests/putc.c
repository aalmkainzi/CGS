#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_putc
// ============================================================================

void test_putc() {
    TEST("cgs_putc: null character");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_putc(&dstr, '\0');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 1);
        ASSERT_TRUE(dstr.chars[0] == '\0' && dstr.chars[1] == '\0');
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
    
    TEST("cgs_putc: special chars, all printable ASCII");;;
    {
        CGS_DStr dstr = cgs_dstr_init(200);
        for (char c = 32; c < 127; c++) {
            cgs_putc(&dstr, c);
        }
        ASSERT_EQ(cgs_len(&dstr), 127 - 32);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_putc: special chars, control characters");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        cgs_putc(&dstr, '\t');
        cgs_putc(&dstr, '\n');
        cgs_putc(&dstr, '\r');
        ASSERT_EQ(cgs_len(&dstr), 3);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_putc: special chars, high ASCII");;;
    {
        CGS_DStr dstr = cgs_dstr_init(200);
        for (unsigned char c = 128; c < 255; c++) {
            cgs_putc(&dstr, c);
        }
        ASSERT_EQ(cgs_len(&dstr), 127);
        for (unsigned int i = 0; i < cgs_len(&dstr); i++)
            ASSERT_EQ((unsigned char)dstr.chars[i], 128 + i);
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_putc: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_putc(&s, 'x');
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    FOR_EACH_WRITER("cgs_putc: every writer_t type", "xy",
        err = cgs_putc(w, 'x');
        ASSERT_EQ(err.ec, CGS_OK);
        err = cgs_putc(w, 'y'));

    FOR_EACH_GROWABLE("cgs_putc: every mutstr_t type, appends to the contents", "ab",
        CGS_Error err = cgs_putc(dst, 'c');
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "abc"));
        ASSERT_EQ(cgs_chars(dst)[3], '\0'));

    TEST("cgs_putc: last free char fits, the next one doesn't and changes nothing");
    {
        GUARDED_STRBUF(sb, mem, 4, "ab");
        ASSERT_EQ(cgs_putc(&sb, 'c').ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "abc");
        ASSERT_EQ(cgs_putc(&sb, 'd').ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_len(&sb), 3);
        ASSERT_TRUE(strcmp(mem, "abc") == 0);
        ASSERT_TRUE(guard_ok(mem, 4));
    }

    TEST("cgs_putc: full char array");
    {
        char buf[3] = "ab";
        ASSERT_EQ(cgs_putc(buf, 'c').ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(buf, "ab");
    }

    TEST("cgs_putc: error from the callback of a custom writer");
    {
        CGS_CustomWriter bad = {.base = {.write = failing_write}};
        ASSERT_EQ(cgs_putc(&bad, 'x').ec, CGS_IO_ERROR);
    }

    TEST("cgs_putc: writing to a read-only stream returns CGS_IO_ERROR");
    {
        FILE *f = open_read_only_file("cgs_test_putc_ro.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            CGS_Error err = cgs_putc(f, 'x');
            if (err.ec == CGS_OK)
                err.ec = fflush(f) == 0 ? CGS_OK : CGS_IO_ERROR;
            ASSERT_EQ(err.ec, CGS_IO_ERROR);
            fclose(f);
        }
        remove("cgs_test_putc_ro.tmp");
    }
}
