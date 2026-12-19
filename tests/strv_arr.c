#include "test_common.h"

// ============================================================================
// cgs_strv_arr, cgs_strv_arr_from
// ============================================================================

void test_strv_arr() {
    /* ── cgs_strv_arr ───────────────────────────────────────────────────── */

    TEST("cgs_strv_arr: one argument");
    {
        CGS_StrViewArray arr = cgs_strv_arr("only");
        ASSERT_EQ(arr.len, 1);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "only"));
    }

    TEST("cgs_strv_arr: several literals keep their order");
    {
        CGS_StrViewArray arr = cgs_strv_arr("a", "bb", "ccc");
        ASSERT_EQ(arr.len, 3);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "a"));
        ASSERT_TRUE(cgs_equal(arr.strs[1], "bb"));
        ASSERT_TRUE(cgs_equal(arr.strs[2], "ccc"));
        ASSERT_EQ(arr.strs[2].len, 3);
    }

    TEST("cgs_strv_arr: empty strings are kept");
    {
        CGS_StrViewArray arr = cgs_strv_arr("", "x", "");
        ASSERT_EQ(arr.len, 3);
        ASSERT_EQ(arr.strs[0].len, 0);
        ASSERT_EQ(arr.strs[2].len, 0);
    }

    TEST("cgs_strv_arr: mixed anystr_t types");
    {
        char arr_c[8] = "arr";
        unsigned char arr_u[8] = "uarr";
        char mem[8] = "sbuf";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("dstr");
        CGS_StrViewArray arr = cgs_strv_arr("lit", arr_c, arr_u, &sb, sb, &d, d,
                                            cgs_strv("view!", 0, 4), cgs_zstrv("zz zv", 3));
        ASSERT_EQ(arr.len, 9);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "lit"));
        ASSERT_TRUE(cgs_equal(arr.strs[1], "arr"));
        ASSERT_TRUE(cgs_equal(arr.strs[2], "uarr"));
        ASSERT_TRUE(cgs_equal(arr.strs[3], "sbuf"));
        ASSERT_TRUE(cgs_equal(arr.strs[4], "sbuf"));
        ASSERT_TRUE(cgs_equal(arr.strs[5], "dstr"));
        ASSERT_TRUE(cgs_equal(arr.strs[6], "dstr"));
        ASSERT_TRUE(cgs_equal(arr.strs[7], "view"));
        ASSERT_TRUE(cgs_equal(arr.strs[8], "zv"));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_strv_arr: views point into the passed strings");
    {
        char a[8] = "one";
        CGS_DStr d = cgs_dstr_init_from("two");
        CGS_StrViewArray arr = cgs_strv_arr(a, &d);
        ASSERT_TRUE(arr.strs[0].chars == a);
        ASSERT_TRUE(arr.strs[1].chars == d.chars);
        a[0] = 'O';
        ASSERT_TRUE(cgs_equal(arr.strs[0], "One"));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_strv_arr: views keep the length of each string, not a terminator");
    {
        CGS_StrViewArray arr = cgs_strv_arr(cgs_strv("abcdef", 1, 3));
        ASSERT_EQ(arr.strs[0].len, 2);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "bc"));
    }

    TEST("cgs_strv_arr: high bytes");
    {
        CGS_StrViewArray arr = cgs_strv_arr("\xff", "\x80\x81");
        ASSERT_EQ(arr.strs[0].len, 1);
        ASSERT_EQ(arr.strs[1].len, 2);
    }

    TEST("cgs_strv_arr: usable as an argument in a loop");
    {
        CGS_StrViewArray arr = cgs_strv_arr("a", "bc", "def");
        unsigned int total = 0;
        for (unsigned int i = 0; i < arr.len; i++)
            total += arr.strs[i].len;
        ASSERT_EQ(total, 6);
    }

    /* ── cgs_strv_arr_from ──────────────────────────────────────────────── */

    TEST("cgs_strv_arr_from: array overload uses N as the length");
    {
        CGS_StrView views[3] = {cgs_strv("x"), cgs_strv("yy"), cgs_strv("zzz")};
        CGS_StrViewArray arr = cgs_strv_arr_from(views);
        ASSERT_EQ(arr.len, 3);
        ASSERT_TRUE(arr.strs == views);
        ASSERT_TRUE(cgs_equal(arr.strs[2], "zzz"));
    }

    TEST("cgs_strv_arr_from: array of one");
    {
        CGS_StrView views[1] = {cgs_strv("solo")};
        CGS_StrViewArray arr = cgs_strv_arr_from(views);
        ASSERT_EQ(arr.len, 1);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "solo"));
    }

    TEST("cgs_strv_arr_from: pointer and length overload");
    {
        CGS_StrView views[4] = {cgs_strv("a"), cgs_strv("b"), cgs_strv("c"), cgs_strv("d")};
        CGS_StrView *p = views;
        CGS_StrViewArray arr = cgs_strv_arr_from(p, 4);
        ASSERT_EQ(arr.len, 4);
        ASSERT_TRUE(arr.strs == views);
        ASSERT_TRUE(cgs_equal(arr.strs[3], "d"));
    }

    TEST("cgs_strv_arr_from: length smaller than the array");
    {
        CGS_StrView views[4] = {cgs_strv("a"), cgs_strv("b"), cgs_strv("c"), cgs_strv("d")};
        CGS_StrViewArray arr = cgs_strv_arr_from(views, 2);
        ASSERT_EQ(arr.len, 2);
        ASSERT_TRUE(cgs_equal(arr.strs[1], "b"));
    }

    TEST("cgs_strv_arr_from: pointer into the middle of an array");
    {
        CGS_StrView views[4] = {cgs_strv("a"), cgs_strv("b"), cgs_strv("c"), cgs_strv("d")};
        CGS_StrViewArray arr = cgs_strv_arr_from(views + 1, 3);
        ASSERT_EQ(arr.len, 3);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "b"));
        ASSERT_TRUE(cgs_equal(arr.strs[2], "d"));
    }

    TEST("cgs_strv_arr_from: length 0");
    {
        CGS_StrView views[2] = {cgs_strv("a"), cgs_strv("b")};
        CGS_StrViewArray arr = cgs_strv_arr_from(views, 0);
        ASSERT_EQ(arr.len, 0);
    }

    TEST("cgs_strv_arr_from: refers to the array, so changes to it are seen");
    {
        CGS_StrView views[2] = {cgs_strv("old"), cgs_strv("b")};
        CGS_StrViewArray arr = cgs_strv_arr_from(views);
        views[0] = cgs_strv("new");
        ASSERT_TRUE(cgs_equal(arr.strs[0], "new"));
    }

    TEST("cgs_strv_arr_from: same views as cgs_strv_arr for the same strings");
    {
        CGS_StrView views[2] = {cgs_strv("p"), cgs_strv("q")};
        CGS_StrViewArray a = cgs_strv_arr_from(views);
        CGS_StrViewArray b = cgs_strv_arr("p", "q");
        ASSERT_EQ(a.len, b.len);
        ASSERT_TRUE(cgs_equal(a.strs[0], b.strs[0]));
        ASSERT_TRUE(cgs_equal(a.strs[1], b.strs[1]));
    }

    FOR_EACH_ANYSTR("cgs_strv_arr: every anystr_t type", "hello",
        CGS_StrViewArray arr = cgs_strv_arr(s, "x", s);
        ASSERT_EQ(arr.len, 3);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "hello"));
        ASSERT_TRUE(cgs_equal(arr.strs[2], "hello"));
        ASSERT_TRUE(arr.strs[0].chars == cgs_strv(s).chars));
}
