#include "test_common.h"

// ============================================================================
// cgs_tostr_many, cgs_append_tostr_many
// ============================================================================

void test_tostr_many() {
    TEST("cgs_tostr_many: multiple arguments into a StrBuf with no capacity write nothing");;;
    {
        CGS_StrBuf sb = {0};
        cgs_tostr_many(&sb, 123, " ", "test", " ", cgs_nfmt(456.78f, 'f', 2), "!", -99);
        ASSERT_TRUE(cgs_equal(sb, ""));
    }

    TEST("cgs_tostr_many: multiple arguments (concatenation)");;;
    {
        CGS_DStr dstr = cgs_dstr_init(50);
        cgs_tostr_many(&dstr, 123, " ", "test", " ", cgs_nfmt(456.78f, 'f', 2), "!", -99);
        ASSERT_TRUE(cgs_equal(&dstr, "123 test 456.78!-99"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_tostr_many: multiple arguments, buffer too small");;;
    {
        char backing[10];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 10);
        cgs_clear(&sb);
        cgs_tostr_many(&sb, 1, " ", "long_string_here");
        ASSERT_TRUE(cgs_equal(sb, "1 long_st"));
    }

    TEST("cgs_tostr_many: complex mixed types");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        int hex_val = 0xDEAD;
        float pi = 3.14159f;
        cgs_tostr_many(&dstr, "Hex: ", cgs_nfmt(hex_val, 'X'), ", Pi: ", cgs_nfmt(pi, 'g', 3), ", Bin: ", cgs_nfmt(7, 'b'));
        ASSERT_TRUE(cgs_equal(&dstr, "Hex: DEAD, Pi: 3.14, Bin: 111"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_tostr_many, cgs_append_tostr_many: empty arguments leave dst empty and null-terminated");
    {
        CGS_DStr a = cgs_dstr_init();
        CGS_DStr b = cgs_dstr_init();
        cgs_tostr_many(&a, "", "");
        cgs_append_tostr_many(&b, "", "");
        ASSERT_TRUE(a.chars && a.chars[0] == '\0');
        ASSERT_TRUE(b.chars && b.chars[0] == '\0');
        ASSERT_EQ(cgs_len(&a), 0);
        ASSERT_EQ(cgs_len(&b), 0);
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
    }

    FOR_EACH_GROWABLE("cgs_tostr_many: every mutstr_t type, clears dst", "old",
        cgs_tostr_many(dst, 1, "two", -3);
        ASSERT_TRUE(cgs_equal(dst, "1two-3"));
        ASSERT_EQ(cgs_chars(dst)[6], '\0'));

    FOR_EACH_GROWABLE("cgs_append_tostr_many: every mutstr_t type, keeps dst", "old",
        cgs_append_tostr_many(dst, 1, "two", -3);
        ASSERT_TRUE(cgs_equal(dst, "old1two-3")));

    FOR_EACH_WRITER("cgs_append_tostr_many: every writer_t type", "1two-3",
        cgs_append_tostr_many(w, 1, "two", -3));

    FOR_EACH_ANYSTR("cgs_tostr_many, cgs_append_tostr_many: every anystr_t type", "ab",
        char b[16] = "old";
        cgs_tostr_many(b, s, 1, s);
        ASSERT_TRUE(cgs_equal(b, "ab1ab"));
        cgs_append_tostr_many(b, s, s);
        ASSERT_TRUE(cgs_equal(b, "ab1ababab")));

    TEST("cgs_tostr_many: integer types, floats and user types");
    {
        char buf[64] = "";
        Point p = {1, 2};
        Tagged t = {3};
        cgs_tostr_many(buf, (short)-1, "|", 2u, "|", -3L, "|", 4ull, "|", 1.5, "|", 2.5f, "|", p, t);
        char expected[64] = "-1|2|-3|4|";
        cgs_append_tostr(expected, 1.5);
        cgs_append(expected, "|");
        cgs_append_tostr(expected, 2.5f);
        cgs_append(expected, "|(1, 2)id=3");
        ASSERT_STR_EQ(buf, expected);
    }

    TEST("cgs_tostr_many: a single argument");
    {
        char buf[16] = "old";
        cgs_tostr_many(buf, 7);
        ASSERT_STR_EQ(buf, "7");
    }

    TEST("cgs_append_tostr_many: too small fills dst to its capacity");
    {
        GUARDED_STRBUF(sb, mem, 6, "ab");
        cgs_append_tostr_many(&sb, 12, "345");
        ASSERT_STR_EQ(&sb, "ab123");
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_tostr_many: char pointers have a capacity of their length + 1");
    {
        char          buf[16]  = "hello";
        unsigned char ubuf[16] = "hello";
        char          *p  = buf;
        unsigned char *up = ubuf;
        cgs_tostr_many(p, 1, "2", 3);
        cgs_tostr_many(up, 123, "45", 67);
        ASSERT_STR_EQ(buf, "123");
        ASSERT_STR_EQ(ubuf, "12345");
    }
}
