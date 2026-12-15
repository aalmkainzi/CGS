#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_alignfmt(void)
{
    char buf[64];

    /* ── LEFT: content shorter than width ─────────────────────── */

    TEST("cgs_alignfmt: left-align 'hello' width=10 space fill");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 10, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello     "));
    }

    TEST("cgs_alignfmt: left-align 'hello' width=10 dash fill");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 10, '-'));
        ASSERT_TRUE(cgs_equal (buf, "hello-----"));
    }

    TEST("cgs_alignfmt: left-align default fill (space)");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 8));
        ASSERT_TRUE(cgs_equal (buf, "hello   "));
    }

    /* ── RIGHT: content shorter than width ────────────────────── */

    TEST("cgs_alignfmt: right-align 'hello' width=10 space fill");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 10, ' '));
        ASSERT_TRUE(cgs_equal (buf, "     hello"));
    }

    TEST("cgs_alignfmt: right-align 'hello' width=10 dash fill");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 10, '-'));
        ASSERT_TRUE(cgs_equal (buf, "-----hello"));
    }

    TEST("cgs_alignfmt: right-align default fill (space)");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 8));
        ASSERT_TRUE(cgs_equal (buf, "   hello"));
    }

    /* ── CENTER: even padding ─────────────────────────────────── */

    TEST("cgs_alignfmt: center 'hi' width=6 even padding → 2 left 2 right");
    {
        char *s = "hi";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 6, ' '));
        ASSERT_TRUE(cgs_equal (buf, "  hi  "));
    }

    TEST("cgs_alignfmt: center 'hi' width=6 star fill even padding");
    {
        char *s = "hi";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 6, '*'));
        ASSERT_TRUE(cgs_equal (buf, "**hi**"));
    }

    TEST("cgs_alignfmt: center 'hello' width=9 even padding → 2 left 2 right");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 9, ' '));
        ASSERT_TRUE(cgs_equal (buf, "  hello  "));
    }

    /* ── CENTER: odd padding (extra goes RIGHT) ───────────────── */

    TEST("cgs_alignfmt: center 'hi' width=7 odd padding → 2 left 3 right");
    {
        char *s = "hi";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 7, ' '));
        ASSERT_TRUE(cgs_equal (buf, "  hi   "));
    }

    TEST("cgs_alignfmt: center 'hi' width=7 star fill odd → extra right");
    {
        char *s = "hi";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 7, '*'));
        ASSERT_TRUE(cgs_equal (buf, "**hi***"));
    }

    TEST("cgs_alignfmt: center 'abc' width=8 odd padding → 2 left 3 right");
    {
        char *s = "abc";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 8, ' '));
        ASSERT_TRUE(cgs_equal (buf, "  abc   "));
    }

    TEST("cgs_alignfmt: center 'x' width=4 odd padding → 1 left 2 right");
    {
        /* 4-1=3 padding, 3/2=1 left, 2 right */
        char *s = "x";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 4, '.'));
        ASSERT_TRUE(cgs_equal (buf, ".x.."));
    }

    TEST("cgs_alignfmt: center 'X' width=20 odd padding → 9 left 10 right");
    {
        /* 20-1=19 padding, 19/2=9 left, 10 right */
        char *s = "X";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 20, ' '));
        ASSERT_TRUE(strlen(buf) == 20);
        ASSERT_TRUE(buf[9]  == 'X');
        ASSERT_TRUE(buf[0]  == ' ');
        ASSERT_TRUE(buf[19] == ' ');
    }

    /* ── Width == content length (no padding added) ───────────── */

    TEST("cgs_alignfmt: left-align exact width → no padding");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 5, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: right-align exact width → no padding");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 5, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: center exact width → no padding");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 5, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: center 'x' width=1 exact → no padding");
    {
        char *s = "x";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 1, ' '));
        ASSERT_TRUE(cgs_equal (buf, "x"));
    }

    /* ── Width < content length (no truncation) ──────────────── */

    TEST("cgs_alignfmt: left-align width < length → full content, no truncation");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 3, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: right-align width < length → full content, no truncation");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 3, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: center width < length → full content, no truncation");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 3, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    /* ── Width == 0 ───────────────────────────────────────────── */

    TEST("cgs_alignfmt: left-align width=0 → content unchanged");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 0, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: right-align width=0 → content unchanged");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 0, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    TEST("cgs_alignfmt: center width=0 → content unchanged");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 0, ' '));
        ASSERT_TRUE(cgs_equal (buf, "hello"));
    }

    /* ── Empty string ─────────────────────────────────────────── */

    TEST("cgs_alignfmt: left-align empty string width=4 → all fill");
    {
        char *s = "";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 4, '_'));
        ASSERT_TRUE(cgs_equal (buf, "____"));
    }

    TEST("cgs_alignfmt: right-align empty string width=4 → all fill");
    {
        char *s = "";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 4, '_'));
        ASSERT_TRUE(cgs_equal (buf, "____"));
    }

    TEST("cgs_alignfmt: center empty string width=4 → all fill");
    {
        /* 4-0=4 padding, even → 2 left 2 right */
        char *s = "";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 4, '_'));
        ASSERT_TRUE(cgs_equal (buf, "____"));
    }

    TEST("cgs_alignfmt: center empty string width=5 → all fill odd → extra right");
    {
        /* 5 padding, odd → 2 left 3 right */
        char *s = "";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, CENTER, 5, '_'));
        ASSERT_TRUE(cgs_equal (buf, "_____"));
    }

    /* ── Non-string types ─────────────────────────────────────── */

    TEST("cgs_alignfmt: right-align int 42 width=6 zero fill → '000042'");
    {
        int n = 42;
        cgs_fmt(buf, "%[]", cgs_alignfmt(n, RIGHT, 6, '0'));
        ASSERT_TRUE(cgs_equal (buf, "000042"));
    }

    TEST("cgs_alignfmt: left-align int 42 width=6 zero fill → '420000'");
    {
        int n = 42;
        cgs_fmt(buf, "%[]", cgs_alignfmt(n, LEFT, 6, '0'));
        ASSERT_TRUE(cgs_equal (buf, "420000"));
    }

    TEST("cgs_alignfmt: center int 42 width=6 zero fill → '004200'");
    {
        /* "42" len=2, 6-2=4 padding, even → 2 left 2 right */
        int n = 42;
        cgs_fmt(buf, "%[]", cgs_alignfmt(n, CENTER, 6, '0'));
        ASSERT_TRUE(cgs_equal (buf, "004200"));
    }

    TEST("cgs_alignfmt: right-align int 42 width=2 exact → '42'");
    {
        int n = 42;
        cgs_fmt(buf, "%[]", cgs_alignfmt(n, RIGHT, 2, '0'));
        ASSERT_TRUE(cgs_equal (buf, "42"));
    }

    TEST("cgs_alignfmt: right-align int 42 width=1 smaller → '42' no truncation");
    {
        int n = 42;
        cgs_fmt(buf, "%[]", cgs_alignfmt(n, RIGHT, 1, '0'));
        ASSERT_TRUE(cgs_equal (buf, "42"));
    }

    /* ── Large width ──────────────────────────────────────────── */

    TEST("cgs_alignfmt: left-align 'X' width=20 → 'X' followed by 19 spaces");
    {
        char *s = "X";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, LEFT, 20, ' '));
        ASSERT_TRUE(strlen(buf) == 20);
        ASSERT_TRUE(buf[0] == 'X');
        ASSERT_TRUE(buf[1] == ' ');
        ASSERT_TRUE(buf[19] == ' ');
    }

    TEST("cgs_alignfmt: right-align 'X' width=20 → 19 spaces then 'X'");
    {
        char *s = "X";
        cgs_fmt(buf, "%[]", cgs_alignfmt(s, RIGHT, 20, ' '));
        ASSERT_TRUE(strlen(buf) == 20);
        ASSERT_TRUE(buf[0]  == ' ');
        ASSERT_TRUE(buf[19] == 'X');
    }

    /* ── Composition: alignfmt inside larger fmt string ──────── */

    TEST("cgs_alignfmt: embedded in fmt string with brackets");
    {
        char *s = "ok";
        cgs_fmt(buf, "[%[]]", cgs_alignfmt(s, CENTER, 6, '-'));
        ASSERT_TRUE(cgs_equal (buf, "[--ok--]"));
    }

    TEST("cgs_alignfmt: two alignfmts as separate args in one fmt call");
    {
        char *s = "hello";
        cgs_fmt(buf, "%[] | %[]",
                cgs_alignfmt(s, LEFT, 8,  '.'),
                cgs_alignfmt(s, RIGHT, 8, '.'));
        ASSERT_TRUE(cgs_equal (buf, "hello... | ...hello"));
    }

    /* ── arrfmt inside alignfmt ───────────────────────────────── */

    TEST("cgs_alignfmt: left-align arrfmt result");
    {
        /* "{1, 2, 3}" is 9 chars, width=14 → 5 spaces right */
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, LEFT, 14, ' '));
        ASSERT_TRUE(cgs_equal (buf, "{1, 2, 3}     "));
    }

    TEST("cgs_alignfmt: right-align arrfmt result");
    {
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, RIGHT, 14, ' '));
        ASSERT_TRUE(cgs_equal (buf, "     {1, 2, 3}"));
    }

    TEST("cgs_alignfmt: center arrfmt result even padding");
    {
        /* "{1, 2, 3}" is 9 chars, width=13 → 4 padding even → 2 left 2 right */
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, CENTER, 13, ' '));
        ASSERT_TRUE(cgs_equal (buf, "  {1, 2, 3}  "));
    }

    TEST("cgs_alignfmt: center arrfmt result odd padding → extra right");
    {
        /* "{1, 2, 3}" is 9 chars, width=14 → 5 padding odd → 2 left 3 right */
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, CENTER, 14, '-'));
        ASSERT_TRUE(cgs_equal (buf, "--{1, 2, 3}---"));
    }

    TEST("cgs_alignfmt: right-align arrfmt with custom open/close/delim");
    {
        /* "[1|2|3]" is 7 chars, width=11 → 4 spaces left */
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3, "[", "]", "|", "");
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, RIGHT, 11, ' '));
        ASSERT_TRUE(cgs_equal (buf, "    [1|2|3]"));
    }

    TEST("cgs_alignfmt: center arrfmt exact width → no padding");
    {
        /* "{1, 2, 3}" is 9 chars, width=9 → no padding */
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, CENTER, 9, '*'));
        ASSERT_TRUE(cgs_equal (buf, "{1, 2, 3}"));
    }

    TEST("cgs_alignfmt: left-align arrfmt width < content → no truncation");
    {
        int arr[] = {1, 2, 3};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        cgs_fmt(buf, "%[]", cgs_alignfmt(af, LEFT, 3, ' '));
        ASSERT_TRUE(cgs_equal (buf, "{1, 2, 3}"));
    }

    /* ── alignfmt inside arrfmt ───────────────────────────────── */

    TEST("cgs_arrfmt: array of aligned ints via alignfmt");
    {
        /* each int aligned right in width 4 with '0':
         * 1 → "0001", 20 → "0020", 300 → "0300"
         * arrfmt default: "{0001, 0020, 0300}" */
        /* arrfmt takes T* and size_t, elements must have tostr.
         * CGS_AlignFmt has tostr, so make an array of them. */
        int n1 = 1, n2 = 20, n3 = 300;
        CGS_AlignFmt elems[3] = {
            cgs_alignfmt(n1, RIGHT, 4, '0'),
            cgs_alignfmt(n2, RIGHT, 4, '0'),
            cgs_alignfmt(n3, RIGHT, 4, '0'),
        };
        CGS_ArrayFmt af = cgs_arrfmt(elems, 3);
        cgs_fmt(buf, "%[]", af);
        ASSERT_TRUE(cgs_equal (buf, "{0001, 0020, 0300}"));
    }

    TEST("cgs_arrfmt: array of center-aligned strings");
    {
        char *a = "a", *bb = "bb", *ccc = "ccc";
        CGS_AlignFmt elems[3] = {
            cgs_alignfmt(a,   CENTER, 5, '-'),
            cgs_alignfmt(bb,  CENTER, 5, '-'),
            cgs_alignfmt(ccc, CENTER, 5, '-'),
        };
        /* "a"   width=5 → 2 left 2 right → "--a--"
         * "bb"  width=5 → 1 left 2 right → "-bb--" (odd extra right)
         * "ccc" width=5 → 1 left 1 right → "-ccc-" */
        CGS_ArrayFmt af = cgs_arrfmt(elems, 3, "[", "]", ", ", "");
        cgs_fmt(buf, "%[]", af);
        ASSERT_TRUE(cgs_equal (buf, "[--a--, -bb--, -ccc-]"));
    }

    /* ── both nested in cgs_fmt with other args ───────────────── */

    TEST("cgs_fmt: alignfmt and arrfmt as separate args in one call");
    {
        int arr[] = {7, 8, 9};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 3);
        char *label = "data";
        cgs_fmt(buf, "%[]: %[]",
                cgs_alignfmt(label, LEFT, 8, '.'),
                af);
        ASSERT_TRUE(cgs_equal (buf, "data....: {7, 8, 9}"));
    }

    TEST("cgs_fmt: aligned arrfmt next to aligned scalar");
    {
        int arr[] = {1, 2};
        CGS_ArrayFmt af  = cgs_arrfmt(arr, 2);
        int          n   = 42;
        cgs_fmt(buf, "[%[]][%[]]",
                cgs_alignfmt(af, RIGHT, 10, ' '),
                cgs_alignfmt(n,   LEFT, 6,  '0'));
        /* "{1, 2}" is 6 chars, right in 10 → "    {1, 2}"
         * "42"    is 2 chars, left  in  6 → "420000" */
        ASSERT_TRUE(cgs_equal (buf, "[    {1, 2}][420000]"));
    }

    TEST("cgs_fmt: arrfmt of alignfmts embedded inside another alignfmt");
    {
        /* inner: array of right-aligned ints → "{  1,  2,  3}"
         * outer: that whole string centered in width 17            */
        int n1 = 1, n2 = 2, n3 = 3;
        CGS_AlignFmt inner_elems[3] = {
            cgs_alignfmt(n1, RIGHT, 2, ' '),
            cgs_alignfmt(n2, RIGHT, 2, ' '),
            cgs_alignfmt(n3, RIGHT, 2, ' '),
        };
        CGS_ArrayFmt inner_af = cgs_arrfmt(inner_elems, 3);
        /* inner_af tostr → "{ 1,  2,  3}" (13 chars) */
        cgs_fmt(buf, "%[]", cgs_alignfmt(inner_af, CENTER, 17, '='));
        /* 17-13=4 padding even → 2 left 2 right */
        ASSERT_TRUE(cgs_equal (buf, "=={ 1,  2,  3}==="));
    }

    TEST("cgs_fmt: three-level nesting alignfmt(arrfmt(alignfmt))");
    {
        /* level 1: right-align each int in width 3 with '0'
         *   1 → "001", 22 → "022", 333 → "333"
         * level 2: arrfmt with custom brackets → "<001|022|333>"  (13 chars)
         * level 3: left-align that in width 16 with '.' */
        int n1 = 1, n2 = 22, n3 = 333;
        CGS_AlignFmt l1[3] = {
            cgs_alignfmt(n1, RIGHT, 3, '0'),
            cgs_alignfmt(n2, RIGHT, 3, '0'),
            cgs_alignfmt(n3, RIGHT, 3, '0'),
        };
        CGS_ArrayFmt l2 = cgs_arrfmt(l1, 3, "<", ">", "|", "");
        cgs_fmt(buf, "%[]", cgs_alignfmt(l2, LEFT, 16, '.'));
        ASSERT_TRUE(cgs_equal (buf, "<001|022|333>..."));
    }
}
