#include "test_common.h"

// ============================================================================
// cgs_fmt, cgs_sprintf, cgs_sprintfln, cgs_appendf, cgs_appendfln,
// cgs_fprintf, cgs_fprintfln, cgs_printf, cgs_printfln
// (spec passing in depth is covered in fmt_spec.c)
// ============================================================================

/* a tostr that always fails, to check that tostr errors are returned */
typedef struct FailingObj { int unused; } FailingObj;

static CGS_Error failing_obj_tostr(CGS_Writer *dst, FailingObj o, CGS_StrView spec)
{
    (void)o; (void)spec;
    cgs_append(dst, "<partial>");
    return (CGS_Error){CGS_ENCODING_ERROR};
}

#define CGS_ADD_TOSTR FailingObj, failing_obj_tostr
#include "cgs.h"

void test_fmt() {
    /* ── basics ─────────────────────────────────────────────────────────── */

    TEST("cgs_fmt: doc example");
    {
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&s, "%[] + %[] = %[1] + %[0]", 1, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "1 + 2 = 2 + 1"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fmt: no specifiers and no args copies fmt");
    {
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&s, "plain text");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "plain text"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fmt: empty fmt gives an empty string");
    {
        char buf[8] = "old";
        CGS_Error err = cgs_fmt(buf, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, ""));
    }

    TEST("cgs_fmt: clears dst first");
    {
        CGS_DStr s = cgs_dstr_init_from("previous contents");
        CGS_Error err = cgs_fmt(&s, "new %[]", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "new 1"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fmt: a single %[] with one argument");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[]", 42);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "42"));
    }

    TEST("cgs_fmt: sequential %[] format arguments in order");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[],%[],%[]", 1, 2, 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "1,2,3"));
    }

    TEST("cgs_fmt: specifiers at the start, middle and end");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[]-mid-%[]", "a", "b");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "a-mid-b"));
    }

    TEST("cgs_fmt: adjacent specifiers");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[]%[]%[]", "x", "y", "z");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "xyz"));
    }

    TEST("cgs_fmt: negative and zero integers");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[] %[] %[]", -7, 0, 123456);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "-7 0 123456"));
    }

    TEST("cgs_fmt: every string type as an argument");
    {
        CGS_DStr s = cgs_dstr_init();
        char arr[8] = "arr";
        char mem[8] = "sb";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init_from("ds");
        CGS_Error err = cgs_fmt(&s, "%[]|%[]|%[]|%[]|%[]|%[]",
                                "lit", arr, &sb, &d, cgs_strv("view", 1, 3), cgs_zstrv("zstr", 1));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "lit|arr|sb|ds|ie|str"));
        cgs_dstr_deinit(&d);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fmt: empty string argument");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "[%[]]", "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "[]"));
    }

    TEST("cgs_fmt: char and unsigned char arguments are written as characters");
    {
        char          buf[32] = "old";
        char          c = 'x';
        unsigned char u = 'y';
        ASSERT_EQ(cgs_fmt(buf, "[%[]%[]] %[]", c, u, (signed char)7).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "[xy] 7");
    }

    TEST("cgs_fmt: user type with a registered tostr");
    {
        char buf[32];
        Point p = {3, -4};
        CGS_Error err = cgs_fmt(buf, "p=%[]", p);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "p=(3, -4)"));
    }

    TEST("cgs_fmt: argument text containing format characters is not reparsed");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[]", "%[] %% %[0]");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "%[] %% %[0]"));
    }

    /* ── %% ─────────────────────────────────────────────────────────────── */

    TEST("cgs_fmt: %% writes a single percent sign");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "100%%");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "100%"));
    }

    TEST("cgs_fmt: %%%% writes two percent signs");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%%%%");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "%%"));
    }

    TEST("cgs_fmt: %% does not consume an argument");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%%%[]%%", 5);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "%5%"));
    }

    TEST("cgs_fmt: %%[] is a percent sign followed by literal []");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%%[]");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "%[]"));
    }

    /* ── indexed specifiers ─────────────────────────────────────────────── */

    TEST("cgs_fmt: %[idx] selects arguments counted from 0");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[2]%[0]%[1]", "a", "b", "c");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "cab"));
    }

    TEST("cgs_fmt: the same argument can be formatted many times");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[0]%[0]%[0]", "ab");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "ababab"));
    }

    TEST("cgs_fmt: %[] after %[idx] formats argument idx + 1");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[1]%[]", "A", "B", "C");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "BC"));
    }

    TEST("cgs_fmt: %[] after %[0] formats argument 1");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[]%[0]%[]", "A", "B");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "AAB"));
    }

    TEST("cgs_fmt: %[] after the last argument by index returns CGS_NOT_ENOUGH_ARGS");
    {
        char buf[16];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[2]%[]", "A", "B", "C"));
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "C"));
    }

    TEST("cgs_fmt: multi-digit index");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[10]", 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "10"));
    }

    TEST("cgs_fmt: %[idx] past the last argument returns CGS_INDEX_OUT_OF_BOUNDS");
    {
        char buf[16];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "ok %[5]", 1, 2));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(buf, "ok "));
    }

    TEST("cgs_fmt: %[idx] equal to the argument count returns CGS_INDEX_OUT_OF_BOUNDS");
    {
        char buf[16];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[0]%[2]", "a", "b"));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(buf, "a"));
    }

    TEST("cgs_fmt: %[0] with no arguments returns CGS_INDEX_OUT_OF_BOUNDS");
    {
        char buf[16];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[0]"));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
    }

    /* ── specs ──────────────────────────────────────────────────────────── */

    TEST("cgs_fmt: %[(spec)] passes spec to the tostr");
    {
        char buf[32];
        Tagged t = {1};
        CGS_Error err = cgs_fmt(buf, "%[(xy)]", t);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id=1[xy]"));
    }

    TEST("cgs_fmt: %[idx(spec)] passes spec to the indexed argument");
    {
        char buf[32];
        Tagged a = {1}, b = {2};
        CGS_Error err = cgs_fmt(buf, "%[1(s)]%[0]", a, b);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id=2[s]id=1"));
    }

    TEST("cgs_fmt: %[(spec)] advances like %[]");
    {
        char buf[32];
        Tagged a = {1}, b = {2};
        CGS_Error err = cgs_fmt(buf, "%[(a)] %[(b)]", a, b);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id=1[a] id=2[b]"));
    }

    TEST("cgs_fmt: spec with balanced nested parentheses");
    {
        char buf[32];
        Tagged t = {3};
        CGS_Error err = cgs_fmt(buf, "%[(f(x)(y))]", t);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id=3[f(x)(y)]"));
    }

    TEST("cgs_fmt: empty spec %[()] is an empty spec");
    {
        char buf[32];
        Tagged t = {4};
        CGS_Error err = cgs_fmt(buf, "%[()]", t);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id=4"));
    }

    TEST("cgs_fmt: spec with unbalanced parentheses returns CGS_BAD_FORMAT");
    {
        char buf[32];
        Tagged t = {5};
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "pre %[(a(b)]", t));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "pre "));
    }

    /* ── malformed fmt ──────────────────────────────────────────────────── */

    TEST("cgs_fmt: unterminated %[ returns CGS_BAD_FORMAT, earlier text kept");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "abc%[", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "abc"));
    }

    TEST("cgs_fmt: unterminated %[idx returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "x%[0", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "x"));
    }

    TEST("cgs_fmt: unterminated spec returns CGS_BAD_FORMAT");
    {
        char buf[32];
        Tagged t = {1};
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "y%[(abc", t));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "y"));
    }

    TEST("cgs_fmt: spec not followed by ] returns CGS_BAD_FORMAT");
    {
        char buf[32];
        Tagged t = {1};
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "z%[0(abc)x]", t));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "z"));
    }

    TEST("cgs_fmt: non-numeric index returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[abc]", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
    }

    TEST("cgs_fmt: lone % at the end returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "50%"));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "50"));
    }

    TEST("cgs_fmt: % followed by an unknown character returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "a%db", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "a"));
    }

    TEST("cgs_fmt: processing stops at the first error");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[] %[ %[]", "one", "two"));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "one "));
    }

    /* ── argument count errors ──────────────────────────────────────────── */

    TEST("cgs_fmt: more %[] than arguments returns CGS_NOT_ENOUGH_ARGS");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[] and %[]", "one"));
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "one and "));
    }

    TEST("cgs_fmt: %[] with no arguments returns CGS_NOT_ENOUGH_ARGS");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "x%[]y"));
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "x"));
    }

    TEST("cgs_fmt: unused arguments without indexes return CGS_TOO_MANY_ARGS after full output");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[] done", 1, 2));
        ASSERT_EQ(err.ec, CGS_TOO_MANY_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "1 done"));
    }

    TEST("cgs_fmt: arguments with no specifiers return CGS_TOO_MANY_ARGS");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "plain", 1));
        ASSERT_EQ(err.ec, CGS_TOO_MANY_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "plain"));
    }

    TEST("cgs_fmt: unused arguments are not an error when an index was used");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[1]", "a", "b", "c");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "b"));
    }

    TEST("cgs_fmt: indexed spec also disables the too-many check");
    {
        char buf[32];
        Tagged t = {9};
        CGS_Error err = cgs_fmt(buf, "%[0(q)]", t, 1, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "id=9[q]"));
    }

    TEST("cgs_fmt: every argument formatted means no CGS_TOO_MANY_ARGS");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[]%[]", 1, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "12"));
    }

    TEST("cgs_fmt: a malformed fmt reports CGS_BAD_FORMAT, not CGS_TOO_MANY_ARGS");
    {
        char buf[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_fmt(buf, "%[", 1, 2, 3));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
    }

    /* ── destination errors ─────────────────────────────────────────────── */

    TEST("cgs_fmt: fixed buffer too small returns CGS_DST_TOO_SMALL, filled to capacity");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_fmt(&sb, "%[]-%[]", "abc", "def");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc-d"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_fmt: literal text that does not fit returns CGS_DST_TOO_SMALL");
    {
        char buf[4];
        CGS_Error err = cgs_fmt(buf, "hello");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "hel"));
    }

    TEST("cgs_fmt: output that fits exactly");
    {
        char buf[6];
        CGS_Error err = cgs_fmt(buf, "%[]%[]", "ab", "cde");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abcde"));
    }

    TEST("cgs_fmt: error from a tostr is returned, earlier output kept");
    {
        CGS_DStr s = cgs_dstr_init();
        FailingObj f = {0};
        CGS_Error err = cgs_fmt(&s, "a%[]b%[]", f, 1);
        ASSERT_EQ(err.ec, CGS_ENCODING_ERROR);
        ASSERT_TRUE(cgs_starts_with(&s, "a"));
        ASSERT_FALSE(cgs_ends_with(&s, "b"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fmt: DStr grows to hold long output");
    {
        static char big[3001];
        memset(big, 'q', 3000);
        big[3000] = '\0';
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&s, "<%[]><%[0]>", big);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&s), 6004);
        ASSERT_TRUE(cgs_starts_with(&s, "<qqq"));
        ASSERT_TRUE(cgs_ends_with(&s, "qqq>"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_fmt: CGS_MutStrRef destination");
    {
        char mem[16] = "junk";
        CGS_Error err = cgs_fmt(cgs_mutstr_ref(mem, 8), "%[]%[]", "abcd", "efgh");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "abcdefg") == 0);
    }

    /* ── cgs_sprintf / cgs_sprintfln ────────────────────────────────────── */

    TEST("cgs_sprintf: same as cgs_fmt, clears dst");
    {
        char buf[32] = "old";
        CGS_Error err = cgs_sprintf(buf, "%[]+%[]", 1, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "1+2"));
    }

    TEST("cgs_sprintfln: clears dst and adds a newline");
    {
        CGS_DStr s = cgs_dstr_init_from("old");
        CGS_Error err = cgs_sprintfln(&s, "v=%[]", 7);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "v=7\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_sprintfln: no room for the newline returns CGS_DST_TOO_SMALL");
    {
        char buf[4];
        CGS_Error err = cgs_sprintfln(buf, "%[]", "abc");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abc"));
    }

    /* ── cgs_appendf / cgs_appendfln ────────────────────────────────────── */

    TEST("cgs_appendf: does not clear dst");
    {
        CGS_DStr s = cgs_dstr_init_from("start:");
        CGS_Error err = cgs_appendf(&s, "%[]", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "start:1"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendf: repeated calls accumulate");
    {
        char buf[32] = "";
        for (int i = 0; i < 4; i++)
            cgs_appendf(buf, "%[];", i);
        ASSERT_TRUE(cgs_equal(buf, "0;1;2;3;"));
    }

    TEST("cgs_appendf: unsigned int counter counts the output");
    {
        unsigned int n = 0;
        CGS_Error err = cgs_appendf(&n, "%[]-%[]", "abc", 12345);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(n, 9);
    }

    TEST("cgs_appendf: chain writer gets the same output twice");
    {
        CGS_DStr a = cgs_dstr_init();
        char b[32] = "";
        CGS_ChainWriter chain = cgs_writer(&a, b);
        CGS_Error err = cgs_appendf(&chain, "id: %[]", 42);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&a, "id: 42"));
        ASSERT_TRUE(cgs_equal(b, "id: 42"));
        cgs_dstr_deinit(&a);
    }

    TEST("cgs_appendf: custom writer error is returned");
    {
        CGS_CustomWriter w = {.base = {.write = failing_write}, .ctx = NULL};
        CGS_Error err = cgs_appendf(&w, "x%[]", 1);
        ASSERT_EQ(err.ec, CGS_IO_ERROR);
    }

    TEST("cgs_appendf: custom writer sees all of the output");
    {
        UpperCtx ctx = {0};
        CGS_CustomWriter w = {.base = {.write = upper_write}, .ctx = &ctx};
        CGS_Error err = cgs_appendf(&w, "hi %[]!", "there");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(strcmp(ctx.buf, "HI THERE!") == 0);
    }

    TEST("cgs_appendf: fixed buffer that is already full");
    {
        char mem[4] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_appendf(&sb, "%[]", 1);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
    }

    TEST("cgs_appendf: error keeps both old and newly written text");
    {
        char buf[32] = "old|";
        CGS_Error err = cgs_appendf(buf, "new%[]", "");
        ASSERT_EQ(err.ec, CGS_OK);
        EXPECT_ASSERT_FAIL(err = cgs_appendf(buf, "-%[]-%[]", "x"));
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "old|new-x-"));
    }

    TEST("cgs_appendfln: appends output and a newline");
    {
        CGS_DStr s = cgs_dstr_init_from("a\n");
        cgs_appendfln(&s, "%[]", "b");
        cgs_appendfln(&s, "c");
        ASSERT_TRUE(cgs_equal(&s, "a\nb\nc\n"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendfln: unsigned int counter includes the newline");
    {
        unsigned int n = 0;
        cgs_appendfln(&n, "%[]", "four");
        ASSERT_EQ(n, 5);
    }

    /* ── cgs_fprintf / cgs_fprintfln ────────────────────────────────────── */

    TEST("cgs_fprintf: writes to the stream");
    {
        FILE *f = tmpfile();
        char out[64];
        CGS_Error err = cgs_fprintf(f, "%[] = %[]", "x", 10);
        ASSERT_EQ(err.ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "x = 10") == 0);
        fclose(f);
    }

    TEST("cgs_fprintf: does not clear the stream");
    {
        FILE *f = tmpfile();
        char out[64];
        fputs("pre:", f);
        cgs_fprintf(f, "%[]", 1);
        cgs_fprintf(f, "%[]", 2);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "pre:12") == 0);
        fclose(f);
    }

    TEST("cgs_fprintfln: writes output and a newline");
    {
        FILE *f = tmpfile();
        char out[64];
        CGS_Error e1 = cgs_fprintfln(f, "%[]", 1);
        CGS_Error e2 = cgs_fprintfln(f, "two");
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "1\ntwo\n") == 0);
        fclose(f);
    }

    /* ── more argument types and allocation failures ───────────────────── */

    TEST("cgs_fmt: %[] substituted with float arg");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_fmt(&dst, "pi is %[]", 3.14f);
        ASSERT_TRUE(err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, cgs_strv("pi is 3.14")));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_fmt: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_fmt(&s, "plain text");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_appendf: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        CGS_Error err = cgs_appendf(&s, "plain text");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&s);
    }

    TEST_EMPTY_WRITE("cgs_fmt", cgs_fmt(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_fmt", cgs_fmt(&d, ""));
    TEST_EMPTY_WRITE("cgs_fmt (arg)", cgs_fmt(&d, "%[]", ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_fmt (arg)", cgs_fmt(&d, "%[]", ""));
    TEST_EMPTY_WRITE("cgs_sprintf", cgs_sprintf(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_sprintf", cgs_sprintf(&d, ""));
    TEST_EMPTY_WRITE("cgs_appendf", cgs_appendf(&d, ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_appendf", cgs_appendf(&d, ""));
    TEST_EMPTY_WRITE("cgs_appendf (arg)", cgs_appendf(&d, "%[]", ""));
    TEST_EMPTY_WRITE_TO_FAILED("cgs_appendf (arg)", cgs_appendf(&d, "%[]", ""));

    FOR_EACH_GROWABLE("cgs_fmt, cgs_sprintf, cgs_sprintfln: every mutstr_t type, clear dst", "old",
        ASSERT_EQ(cgs_fmt(dst, "%[]+%[]", 1, "b").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "1+b"));
        ASSERT_EQ(cgs_sprintf(dst, "%[]-%[]", 2, "c").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "2-c"));
        ASSERT_EQ(cgs_sprintfln(dst, "%[]", 3).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "3\n")));

    FOR_EACH_GROWABLE("cgs_appendf, cgs_appendfln: every mutstr_t type, keep dst", "old",
        ASSERT_EQ(cgs_appendf(dst, "%[]+%[]", 1, "b").ec, CGS_OK);
        ASSERT_EQ(cgs_appendfln(dst, "%[]", 3).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "old1+b3\n")));

    FOR_EACH_WRITER("cgs_appendf: every writer_t type", "1+b%",
        err = cgs_appendf(w, "%[]+%[]%%", 1, "b"));

    FOR_EACH_WRITER("cgs_appendfln: every writer_t type", "1+b\n\n",
        err = cgs_appendfln(w, "%[]+%[]", 1, "b");
        ASSERT_EQ(err.ec, CGS_OK);
        err = cgs_appendfln(w, ""));

    FOR_EACH_ZSTR("cgs_fmt family: every zstr_t type as fmt", "%[]!",
        char b[32] = "old";
        char out[32];
        FILE *f = tmpfile();
        ASSERT_EQ(cgs_fmt(b, s, 1).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "1!"));
        ASSERT_EQ(cgs_sprintf(b, s, 2).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "2!"));
        ASSERT_EQ(cgs_sprintfln(b, s, 3).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "3!\n"));
        ASSERT_EQ(cgs_appendf(b, s, 4).ec, CGS_OK);
        ASSERT_EQ(cgs_appendfln(b, s, 5).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "3!\n4!5!\n"));
        ASSERT_EQ(cgs_fprintf(f, s, 6).ec, CGS_OK);
        ASSERT_EQ(cgs_fprintfln(f, s, 7).ec, CGS_OK);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "6!7!\n") == 0);
        fclose(f));

    FOR_EACH_ANYSTR("cgs_fmt: every anystr_t type as an argument", "hello",
        char b[32] = "";
        ASSERT_EQ(cgs_fmt(b, "[%[]|%[0]]", s).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b, "[hello|hello]")));

    TEST("cgs_printf, cgs_printfln: what reaches stdout");
    {
        char out[64];
        int saved = capture_stdout_begin();
        CGS_Error e1 = cgs_printf("%[]+%[]", 1, "b");
        CGS_Error e2 = cgs_printfln("=%[]", 2);
        CGS_Error e3 = cgs_printfln("");
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_TRUE(strcmp(out, "1+b=2\n\n") == 0);
    }

    TEST("cgs_printf, cgs_fprintf: text before an error was written");
    {
        char out[64];
        FILE *f = tmpfile();
        int saved = capture_stdout_begin();
        CGS_Error e1;
        EXPECT_ASSERT_FAIL(e1 = cgs_printf("a%[]b%[]c", 1));
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e1.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(strcmp(out, "a1b") == 0);
        EXPECT_ASSERT_FAIL(ASSERT_EQ(cgs_fprintf(f, "a%[]b%[]c", 1).ec, CGS_NOT_ENOUGH_ARGS));
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "a1b") == 0);
        fclose(f);
    }

    TEST("cgs_fmt family: each function returns each format error");
    {
        char b[64] = "";
        char out[256];
        FILE *f = tmpfile();
        int saved = capture_stdout_begin();
#define CHECK_FORMAT_ERRORS(fn, ...) \
        EXPECT_ASSERT_FAIL(ASSERT_EQ(fn(__VA_ARGS__ __VA_OPT__(,) "%[", 1).ec, CGS_BAD_FORMAT)); \
        EXPECT_ASSERT_FAIL(ASSERT_EQ(fn(__VA_ARGS__ __VA_OPT__(,) "%[3]", 1).ec, CGS_INDEX_OUT_OF_BOUNDS)); \
        EXPECT_ASSERT_FAIL(ASSERT_EQ(fn(__VA_ARGS__ __VA_OPT__(,) "%[]%[]", 1).ec, CGS_NOT_ENOUGH_ARGS)); \
        EXPECT_ASSERT_FAIL(ASSERT_EQ(fn(__VA_ARGS__ __VA_OPT__(,) "%[]", 1, 2).ec, CGS_TOO_MANY_ARGS))
        CHECK_FORMAT_ERRORS(cgs_fmt, b);
        CHECK_FORMAT_ERRORS(cgs_sprintf, b);
        CHECK_FORMAT_ERRORS(cgs_sprintfln, b);
        CHECK_FORMAT_ERRORS(cgs_appendf, b);
        CHECK_FORMAT_ERRORS(cgs_appendfln, b);
        CHECK_FORMAT_ERRORS(cgs_fprintf, f);
        CHECK_FORMAT_ERRORS(cgs_fprintfln, f);
        CHECK_FORMAT_ERRORS(cgs_printf);
        CHECK_FORMAT_ERRORS(cgs_printfln);
#undef CHECK_FORMAT_ERRORS
        capture_stdout_end(saved, out, sizeof out);
        fclose(f);
    }

    TEST("cgs_fprintf, cgs_fprintfln, cgs_appendf: writing to a read-only stream returns CGS_IO_ERROR");
    {
        FILE *f = open_read_only_file("cgs_test_fmt_ro.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            setvbuf(f, NULL, _IONBF, 0);
            ASSERT_EQ(cgs_fprintf(f, "a%[]", 1).ec, CGS_IO_ERROR);
            clearerr(f);
            ASSERT_EQ(cgs_fprintfln(f, "a%[]", 1).ec, CGS_IO_ERROR);
            clearerr(f);
            ASSERT_EQ(cgs_appendf(f, "a%[]", 1).ec, CGS_IO_ERROR);
            fclose(f);
        }
        remove("cgs_test_fmt_ro.tmp");
    }

    TEST("cgs_fmt family: too small fills dst to its capacity");
    {
        GUARDED_STRBUF(sb, mem, 6, "ab");
        ASSERT_EQ(cgs_appendf(&sb, "%[]", "0123456789").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "ab012");
        ASSERT_TRUE(guard_ok(mem, 6));
        ASSERT_EQ(cgs_appendfln(&sb, "").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "ab012");
        ASSERT_EQ(cgs_sprintf(&sb, "x%[]", "0123456789").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(&sb, "x0123");
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_fmt, cgs_sprintfln: char pointers have a capacity of their length + 1");
    {
        char          buf[16]  = "hello";
        unsigned char ubuf[16] = "hello";
        char          *p  = buf;
        unsigned char *up = ubuf;
        ASSERT_EQ(cgs_fmt(p, "%[]", 1234567).ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_sprintfln(up, "%[]", 1234).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "12345");
        ASSERT_STR_EQ(ubuf, "1234\n");
    }
}
