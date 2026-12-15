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

#define ADD_TOSTR (FailingObj, failing_obj_tostr)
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
        CGS_Error err = cgs_fmt(buf, "%[2]%[]", "A", "B", "C");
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
        CGS_Error err = cgs_fmt(buf, "ok %[5]", 1, 2);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(buf, "ok "));
    }

    TEST("cgs_fmt: %[idx] equal to the argument count returns CGS_INDEX_OUT_OF_BOUNDS");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[0]%[2]", "a", "b");
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(buf, "a"));
    }

    TEST("cgs_fmt: %[0] with no arguments returns CGS_INDEX_OUT_OF_BOUNDS");
    {
        char buf[16];
        CGS_Error err = cgs_fmt(buf, "%[0]");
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
        CGS_Error err = cgs_fmt(buf, "pre %[(a(b)]", t);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "pre "));
    }

    /* ── malformed fmt ──────────────────────────────────────────────────── */

    TEST("cgs_fmt: unterminated %[ returns CGS_BAD_FORMAT, earlier text kept");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "abc%[", 1);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "abc"));
    }

    TEST("cgs_fmt: unterminated %[idx returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "x%[0", 1);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "x"));
    }

    TEST("cgs_fmt: unterminated spec returns CGS_BAD_FORMAT");
    {
        char buf[32];
        Tagged t = {1};
        CGS_Error err = cgs_fmt(buf, "y%[(abc", t);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "y"));
    }

    TEST("cgs_fmt: spec not followed by ] returns CGS_BAD_FORMAT");
    {
        char buf[32];
        Tagged t = {1};
        CGS_Error err = cgs_fmt(buf, "z%[0(abc)x]", t);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "z"));
    }

    TEST("cgs_fmt: non-numeric index returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[abc]", 1);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
    }

    TEST("cgs_fmt: lone % at the end returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "50%");
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "50"));
    }

    TEST("cgs_fmt: % followed by an unknown character returns CGS_BAD_FORMAT");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "a%db", 1);
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "a"));
    }

    TEST("cgs_fmt: processing stops at the first error");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[] %[ %[]", "one", "two");
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        ASSERT_TRUE(cgs_equal(buf, "one "));
    }

    /* ── argument count errors ──────────────────────────────────────────── */

    TEST("cgs_fmt: more %[] than arguments returns CGS_NOT_ENOUGH_ARGS");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[] and %[]", "one");
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "one and "));
    }

    TEST("cgs_fmt: %[] with no arguments returns CGS_NOT_ENOUGH_ARGS");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "x%[]y");
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "x"));
    }

    TEST("cgs_fmt: unused arguments without indexes return CGS_TOO_MANY_ARGS after full output");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "%[] done", 1, 2);
        ASSERT_EQ(err.ec, CGS_TOO_MANY_ARGS);
        ASSERT_TRUE(cgs_equal(buf, "1 done"));
    }

    TEST("cgs_fmt: arguments with no specifiers return CGS_TOO_MANY_ARGS");
    {
        char buf[32];
        CGS_Error err = cgs_fmt(buf, "plain", 1);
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
        CGS_Error err = cgs_fmt(buf, "%[", 1, 2, 3);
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

    TEST("cgs_sprintf: errors are the same as cgs_fmt");
    {
        char buf[32];
        CGS_Error err = cgs_sprintf(buf, "%[3]", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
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
        err = cgs_appendf(buf, "-%[]-%[]", "x");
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

    TEST("cgs_fprintf: format errors are returned");
    {
        FILE *f = tmpfile();
        char out[64];
        CGS_Error err = cgs_fprintf(f, "ok%[1]", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        read_back(f, out, sizeof out);
        ASSERT_TRUE(strcmp(out, "ok") == 0);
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

    /* ── cgs_printf / cgs_printfln (stdout) ────────────────────────────── */

    TEST("cgs_printf: writes to stdout and returns CGS_OK");
    {
        CGS_Error err = cgs_printf("[cgs_printf %[]]", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        fflush(stdout);
    }

    TEST("cgs_printf: format errors are returned");
    {
        CGS_Error err = cgs_printf("%[4]", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
    }

    TEST("cgs_printfln: writes to stdout with a newline and returns CGS_OK");
    {
        CGS_Error err = cgs_printfln("[cgs_printfln %[]]", "test");
        ASSERT_EQ(err.ec, CGS_OK);
    }
}
