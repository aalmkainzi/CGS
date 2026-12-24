#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_repeatfmt(void)
{
    char buf[128];

    /* ── Basic repetition of a string ─────────────────────────── */

    TEST("cgs_repeatfmt: repeat a string literal n times");
    {
        char *s = "ab";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 3));
        ASSERT_STR_EQ(buf, "ababab");
    }

    TEST("cgs_repeatfmt: repeat single char string");
    {
        char *s = "x";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 5));
        ASSERT_STR_EQ(buf, "xxxxx");
    }

    TEST("cgs_repeatfmt: repeat multi-char string");
    {
        char *s = "-=";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 4));
        ASSERT_STR_EQ(buf, "-=-=-=-=");
    }

    /* ── Edge: n == 1 → identity ──────────────────────────────── */

    TEST("cgs_repeatfmt: n=1 → single copy");
    {
        char *s = "hello";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 1));
        ASSERT_STR_EQ(buf, "hello");
    }

    /* ── Edge: n == 0 → empty output ──────────────────────────── */

    TEST("cgs_repeatfmt: n=0 → empty output");
    {
        char *s = "hello";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 0));
        ASSERT_STR_EQ(buf, "");
    }

    /* ── Edge: empty string repeated → empty output ───────────── */

    TEST("cgs_repeatfmt: empty string repeated n times → empty");
    {
        char *s = "";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 10));
        ASSERT_STR_EQ(buf, "");
    }

    TEST("cgs_repeatfmt: empty string with n=0 → empty");
    {
        char *s = "";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 0));
        ASSERT_STR_EQ(buf, "");
    }

    /* ── Non-string types (has tostr) ─────────────────────────── */

    TEST("cgs_repeatfmt: repeat an int's tostr");
    {
        /* 42 → "42", repeated 3x → "424242" */
        int n = 42;
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(n, 3));
        ASSERT_STR_EQ(buf, "424242");
    }

    TEST("cgs_repeatfmt: repeat a negative int");
    {
        /* -7 → "-7", repeated 3x → "-7-7-7" */
        int n = -7;
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(n, 3));
        ASSERT_STR_EQ(buf, "-7-7-7");
    }

    TEST("cgs_repeatfmt: repeat custom Point type tostr");
    {
        /* (1, 2) repeated twice → "(1, 2)(1, 2)" */
        Point p = {1, 2};
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(p, 2));
        ASSERT_STR_EQ(buf, "(1, 2)(1, 2)");
    }

    /* ── Composition with other fmt objects ───────────────────── */

    TEST("cgs_repeatfmt: repeat an nfmt object");
    {
        cgs_nfmt_t(int, 'X') hex = cgs_nfmt(255, 'X'); /* "FF" */
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(hex, 3));
        ASSERT_STR_EQ(buf, "FFFFFF");
    }

    TEST("cgs_repeatfmt: repeat an arrfmt object");
    {
        /* "{1, 2}" repeated twice → "{1, 2}{1, 2}" */
        int arr[] = {1, 2};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 2);
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(af, 2));
        ASSERT_STR_EQ(buf, "{1, 2}{1, 2}");
    }

    TEST("cgs_repeatfmt: repeat an alignfmt object");
    {
        /* "hi" centered in width 6 → "  hi  ", repeated twice */
        char *s = "hi";
        CGS_AlignFmt al = cgs_alignfmt(s, CENTER, 6, ' ');
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(al, 2));
        ASSERT_STR_EQ(buf, "  hi    hi  ");
    }

    /* ── repeatfmt nested in alignfmt and vice versa ──────────── */

    TEST("cgs_repeatfmt: repeatfmt result aligned via alignfmt");
    {
        /* "ab" x3 = "ababab" (6 chars), right-aligned in width 10 */
        char *s = "ab";
        CGS_RepeatFmt rf = cgs_repeatfmt(s, 3);
        cgs_sprintf(buf, "%[]", cgs_alignfmt(rf, RIGHT, 10, '.'));
        ASSERT_STR_EQ(buf, "....ababab");
    }

    TEST("cgs_repeatfmt: alignfmt repeated via repeatfmt (already covered) sanity");
    {
        /* "x" left in width 3 = "x  ", repeated 3x = "x  x  x  " */
        char *s = "x";
        CGS_AlignFmt al = cgs_alignfmt(s, LEFT, 3, ' ');
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(al, 3));
        ASSERT_STR_EQ(buf, "x  x  x  ");
    }

    /* ── repeatfmt inside a larger fmt string ─────────────────── */

    TEST("cgs_repeatfmt: embedded in a fmt string with surrounding text");
    {
        char *s = "=";
        cgs_sprintf(buf, "[%[]]", cgs_repeatfmt(s, 8));
        ASSERT_STR_EQ(buf, "[========]");
    }

    TEST("cgs_repeatfmt: multiple repeatfmts in one fmt call");
    {
        char *dash = "-", *star = "*";
        cgs_sprintf(buf, "%[]%[]%[]",
                cgs_repeatfmt(dash, 3),
                cgs_repeatfmt(star, 2),
                cgs_repeatfmt(dash, 3));
        ASSERT_STR_EQ(buf, "---**---");
    }

    TEST("cgs_repeatfmt: mixed with normal args in fmt");
    {
        char *s = ".";
        int count = 3;
        cgs_sprintf(buf, "loading%[] (%[])", cgs_repeatfmt(s, 3), count);
        ASSERT_STR_EQ(buf, "loading... (3)");
    }

    /* ── repeatfmt of a repeatfmt (nesting) ───────────────────── */

    TEST("cgs_repeatfmt: repeatfmt nested in repeatfmt");
    {
        /* inner "ab" x2 = "abab", outer repeats that 3x = "abababababab" */
        char *s = "ab";
        CGS_RepeatFmt inner = cgs_repeatfmt(s, 2);
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(inner, 3));
        ASSERT_STR_EQ(buf, "abababababab");
    }

    /* ── Larger repetition count ──────────────────────────────── */

    TEST("cgs_repeatfmt: large n produces correct length");
    {
        char *s = "ab";
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(s, 50));
        ASSERT_TRUE(cgs_len(buf) == 100);
        ASSERT_TRUE(buf[0] == 'a' && buf[1] == 'b');
        ASSERT_TRUE(buf[98] == 'a' && buf[99] == 'b');
    }

    /* ── Works with printf-family / counting writer ───────────── */

    TEST("cgs_repeatfmt: length via unsigned int* counting writer");
    {
        /* "xyz" x4 = 12 chars */
        char *s = "xyz";
        unsigned int len = 0;
        cgs_appendf(&len, "%[]", cgs_repeatfmt(s, 4));
        ASSERT_TRUE(len == 12);
    }

    TEST("cgs_repeatfmt: via cgs_append_tostr_many");
    {
        char *s = "ha";
        CGS_StrBuf sb = cgs_strbuf_init_from_buf((char[64]){0});
        cgs_append_tostr_many(&sb, "laughs: ", cgs_repeatfmt(s, 3));
        ASSERT_STR_EQ(cgs_chars(&sb), "laughs: hahaha");
    }

    FOR_EACH_ANYSTR("cgs_repeatfmt: every anystr_t type", "ab",
        char buf[16] = "";
        cgs_tostr(buf, cgs_repeatfmt(s, 3));
        ASSERT_TRUE(cgs_equal(buf, "ababab")));
}
