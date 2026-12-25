#include "test_common.h"

// ============================================================================
// cgs_arrfmt
// ============================================================================

#define ARRFMT_EQ(obj, expected)                    \
do {                                                \
    char af_buf_[256];                              \
    CGS_Error af_err_ = cgs_tostr(af_buf_, obj);    \
    ASSERT_EQ(af_err_.ec, CGS_OK);                  \
    ASSERT_TRUE(cgs_equal(af_buf_, expected));      \
    if (!cgs_equal(af_buf_, expected))              \
        fprintf(stderr, "    got \"%s\", expected \"%s\"\n", af_buf_, expected); \
} while (0)

void test_arrfmt() {
    /* ── (1) default braces and separator ───────────────────────────────── */

    TEST("cgs_arrfmt: ints with default braces and separator");
    {
        int arr[] = {1, 2, 3};
        ARRFMT_EQ(cgs_arrfmt(arr, 3), "{1, 2, 3}");
    }

    TEST("cgs_arrfmt: bool elements are written as true and false");
    {
        bool arr[] = {true, false, true};
        ARRFMT_EQ(cgs_arrfmt(arr, 3), "{true, false, true}");
    }

    TEST("cgs_arrfmt: single element has no separator");
    {
        int arr[] = {42};
        ARRFMT_EQ(cgs_arrfmt(arr, 1), "{42}");
    }

    TEST("cgs_arrfmt: only the first nb elements");
    {
        int arr[] = {1, 2, 3, 4, 5};
        ARRFMT_EQ(cgs_arrfmt(arr, 2), "{1, 2}");
    }

    TEST("cgs_arrfmt: pointer into the middle of an array");
    {
        int arr[] = {1, 2, 3, 4, 5};
        ARRFMT_EQ(cgs_arrfmt(arr + 2, 3), "{3, 4, 5}");
    }

    TEST("cgs_arrfmt: negative numbers");
    {
        long long arr[] = {-1, 0, LLONG_MIN};
        ARRFMT_EQ(cgs_arrfmt(arr, 3), "{-1, 0, -9223372036854775808}");
    }

    TEST("cgs_arrfmt: strings use their own text");
    {
        const char *arr[] = {"a", "bc", ""};
        ARRFMT_EQ(cgs_arrfmt(arr, 3), "{a, bc, }");
    }

    TEST("cgs_arrfmt: string views");
    {
        CGS_StrView arr[] = {cgs_strv("hello", 0, 2), cgs_strv("world", 3, 5)};
        ARRFMT_EQ(cgs_arrfmt(arr, 2), "{he, ld}");
    }

    TEST("cgs_arrfmt: user type with a registered tostr");
    {
        Point arr[] = {{1, 2}, {3, 4}};
        ARRFMT_EQ(cgs_arrfmt(arr, 2), "{(1, 2), (3, 4)}");
    }

    TEST("cgs_arrfmt: elements formatted with cgs_nfmt");
    {
        typeof(cgs_nfmt(0, 'x')) arr[] = {cgs_nfmt(10, 'x'), cgs_nfmt(255, 'x')};
        ARRFMT_EQ(cgs_arrfmt(arr, 2), "{a, ff}");
    }

    TEST("cgs_arrfmt: nested arrays");
    {
        int a[] = {1, 2};
        int b[] = {3};
        CGS_ArrayFmt inner[] = {cgs_arrfmt(a, 2), cgs_arrfmt(b, 1)};
        ARRFMT_EQ(cgs_arrfmt(inner, 2), "{{1, 2}, {3}}");
    }

    TEST("cgs_arrfmt: refers to the elements, so later changes are seen");
    {
        int arr[] = {1, 2};
        CGS_ArrayFmt af = cgs_arrfmt(arr, 2);
        arr[1] = 9;
        ARRFMT_EQ(af, "{1, 9}");
    }

    /* ── (2) custom open, close and separators ──────────────────────────── */

    TEST("cgs_arrfmt: custom open, close and separator");
    {
        int arr[] = {1, 2, 3};
        ARRFMT_EQ(cgs_arrfmt(arr, 3, "[", "]", "; "), "[1; 2; 3]");
    }

    TEST("cgs_arrfmt: default trailing separator is empty");
    {
        int arr[] = {1, 2};
        ARRFMT_EQ(cgs_arrfmt(arr, 2, "(", ")", ","), "(1,2)");
    }

    TEST("cgs_arrfmt: trailing separator after the last element, before close");
    {
        int arr[] = {1, 2};
        ARRFMT_EQ(cgs_arrfmt(arr, 2, "[", "]", ", ", ","), "[1, 2,]");
    }

    TEST("cgs_arrfmt: trailing separator with a single element");
    {
        int arr[] = {7};
        ARRFMT_EQ(cgs_arrfmt(arr, 1, "<", ">", "|", ";"), "<7;>");
    }

    TEST("cgs_arrfmt: empty open and close");
    {
        int arr[] = {1, 2, 3};
        ARRFMT_EQ(cgs_arrfmt(arr, 3, "", "", " "), "1 2 3");
    }

    TEST("cgs_arrfmt: empty separator");
    {
        const char *arr[] = {"a", "b", "c"};
        ARRFMT_EQ(cgs_arrfmt(arr, 3, "", "", ""), "abc");
    }

    TEST("cgs_arrfmt: multi-character open and close");
    {
        int arr[] = {1, 2};
        ARRFMT_EQ(cgs_arrfmt(arr, 2, "arr = {\n  ", "\n}", ",\n  ", ","), "arr = {\n  1,\n  2,\n}");
    }

    TEST("cgs_arrfmt: open, close and separators of other string types");
    {
        int arr[] = {1, 2};
        CGS_DStr open = cgs_dstr_init_from("<<");
        char close[4] = ">>";
        CGS_ArrayFmt af = cgs_arrfmt(arr, 2, &open, close, cgs_strv("x|y", 1, 2), cgs_zstrv("!"));
        ARRFMT_EQ(af, "<<1|2!>>");
        cgs_dstr_deinit(&open);
    }

    /* ── through other APIs ─────────────────────────────────────────────── */

    TEST("cgs_arrfmt: through cgs_sprintf with surrounding text");
    {
        char buf[64];
        int arr[] = {4, 5};
        CGS_Error err = cgs_sprintf(buf, "v=%[]!", cgs_arrfmt(arr, 2));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "v={4, 5}!"));
    }

    TEST("cgs_arrfmt: through cgs_appendf to a DStr");
    {
        CGS_DStr s = cgs_dstr_init_from(">");
        int arr[] = {1};
        cgs_appendf(&s, "%[]", cgs_arrfmt(arr, 1, "[", "]", ","));
        ASSERT_TRUE(cgs_equal(&s, ">[1]"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_arrfmt: cgs_tostr_len measures the output");
    {
        int arr[] = {10, 20, 30};
        ASSERT_EQ(cgs_tostr_len(cgs_arrfmt(arr, 3)), 12);
        ASSERT_EQ(cgs_tostr_len(cgs_arrfmt(arr, 3, "", "", "")), 6);
    }

    TEST("cgs_arrfmt: inside cgs_alignfmt");
    {
        char buf[32];
        int arr[] = {1, 2};
        cgs_sprintf(buf, "%[]", cgs_alignfmt(cgs_arrfmt(arr, 2), RIGHT, 8));
        ASSERT_TRUE(cgs_equal(buf, "  {1, 2}"));
    }

    TEST("cgs_arrfmt: inside cgs_repeatfmt");
    {
        char buf[32];
        int arr[] = {7};
        cgs_sprintf(buf, "%[]", cgs_repeatfmt(cgs_arrfmt(arr, 1), 3));
        ASSERT_TRUE(cgs_equal(buf, "{7}{7}{7}"));
    }

    TEST("cgs_arrfmt: into a fixed buffer that is too small fills it to capacity");
    {
        char buf[6];
        int arr[] = {1, 2, 3};
        cgs_tostr(buf, cgs_arrfmt(arr, 3));
        ASSERT_TRUE(cgs_equal(buf, "{1, 2"));
    }

    TEST("cgs_arrfmt: has a registered tostr");
    {
        ASSERT_TRUE(cgs_has_tostr(CGS_ArrayFmt));
    }

    /* ── alignfmt inside arrfmt ───────────────────────────────── */

    TEST("cgs_arrfmt: array of aligned ints via alignfmt");
    {
        char buf[64];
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
        cgs_sprintf(buf, "%[]", af);
        ASSERT_TRUE(cgs_equal (buf, "{0001, 0020, 0300}"));
    }

    TEST("cgs_arrfmt: array of center-aligned strings");
    {
        char buf[64];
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
        cgs_sprintf(buf, "%[]", af);
        ASSERT_TRUE(cgs_equal (buf, "[--a--, -bb--, -ccc-]"));
    }

    TEST("cgs_arrfmt: no elements");
    {
        char buf[16] = "";
        int arr[] = {1, 2};
        cgs_tostr(buf, cgs_arrfmt(arr, 0));
        ASSERT_STR_EQ(buf, "{}");
        cgs_tostr(buf, cgs_arrfmt(arr, 0, "<", ">", "-"));
        ASSERT_STR_EQ(buf, "<>");
    }

    FOR_EACH_ANYSTR("cgs_arrfmt: every anystr_t type as open, close and separators", "|",
        char buf[16] = "";
        int arr[2] = {1};
        arr[1] = 2;
        cgs_tostr(buf, cgs_arrfmt(arr, 2, s, s, s, s));
        ASSERT_TRUE(cgs_equal(buf, "|1|2||")));
}
