#include "test_common.h"

// ============================================================================
// cgs_assert checks inside cgs.c
//
// cgs.c is built with a cgs_assert that reports to cgs_test_assert_ (main.c) and doesn't
// stop the program, so the documented error is still returned. These tests pin down,
// from doc.md, which calls fail a cgs_assert and which don't. doc.md (CGS_Error) says
// CGS_INDEX_OUT_OF_BOUNDS, CGS_BAD_RANGE, CGS_ALIASING_ERROR, CGS_BAD_FORMAT,
// CGS_NOT_ENOUGH_ARGS and CGS_TOO_MANY_ARGS are always checked with cgs_assert:
//   - cgs_insert, cgs_del, cgs_replace_range: CGS_INDEX_OUT_OF_BOUNDS and CGS_BAD_RANGE
//   - cgs_replace: CGS_ALIASING_ERROR
//   - cgs_advance, cgs_strv, cgs_zstrv: an index past the end, or begin > end
//   - the fmt family: CGS_BAD_FORMAT, CGS_INDEX_OUT_OF_BOUNDS, CGS_NOT_ENOUGH_ARGS,
//     CGS_TOO_MANY_ARGS
// Every other error must not fail a cgs_assert.
//
// doc.md doesn't say what cgs_strv, cgs_zstrv and cgs_advance return after a failed
// cgs_assert, so for those only the assert is checked, and the result is not used.
// ============================================================================

typedef struct FailingObj { int unused; } FailingObj;

static CGS_Error failing_obj_tostr([[maybe_unused]] CGS_Writer *dst, [[maybe_unused]] FailingObj o,
                                   [[maybe_unused]] CGS_StrView spec)
{
    return (CGS_Error){CGS_ENCODING_ERROR};
}

#define CGS_ADD_TOSTR FailingObj, failing_obj_tostr
#include "cgs.h"

void test_assert() {
    /* ===== the hook itself ===== */

    TEST("cgs_assert: the hook is called from cgs.c and records the failure");
    {
        char s[16] = "abc";
        int evals_before = cgs_test_assert_evals;
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_insert(s, "x", 4));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_test_assert_evals > evals_before);
        ASSERT_TRUE(cgs_test_assert_last_expr != NULL && cgs_test_assert_last_expr[0] != '\0');
        ASSERT_STR_EQ(s, "abc");
    }

    TEST("cgs_assert: nested EXPECT_ASSERT_PASS inside EXPECT_ASSERT_FAIL restores the state");
    {
        char s[16] = "abc";
        EXPECT_ASSERT_FAIL(
            EXPECT_ASSERT_PASS(cgs_insert(s, "x", 3));
            cgs_insert(s, "y", 9)
        );
        ASSERT_FALSE(cgs_test_assert_expected);
        ASSERT_STR_EQ(s, "abcx");
    }

    /* ===== cgs_insert ===== */

    TEST("cgs_insert: idx == len passes, idx == len + 1 fails");
    {
        char s[16] = "abc";
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_insert(s, "x", 3));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(s, "abcx");
        EXPECT_ASSERT_FAIL(err = cgs_insert(s, "x", 5));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_STR_EQ(s, "abcx");
    }

    TEST("cgs_insert: idx 0 into an empty string passes, idx 1 fails");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_insert(&d, "x", 1));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        EXPECT_ASSERT_PASS(err = cgs_insert(&d, "x", 0));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(&d, "x");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_insert: the max unsigned int index fails");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_insert(&sb, "x", (unsigned int)-1));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
    }

    TEST("cgs_insert: an index within capacity but past the length fails");
    {
        GUARDED_STRBUF(sb, mem, 16, "abc");
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_insert(&sb, "x", 4));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_STR_EQ(&sb, "abc");
    }

    TEST("cgs_insert: a valid index into a dst that is too small passes");
    {
        GUARDED_STRBUF(sb, mem, 5, "abc");
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_insert(&sb, "xyz", 3));
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(guard_ok(mem, 5));
    }

    TEST("cgs_prepend: never fails a cgs_assert, even into an empty or full dst");
    {
        char empty[8] = "";
        GUARDED_STRBUF(sb, mem, 4, "abc");
        CGS_Error e1, e2;
        EXPECT_ASSERT_PASS(e1 = cgs_prepend(empty, "x"); e2 = cgs_prepend(&sb, "x"));
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_DST_TOO_SMALL);
    }

    /* ===== cgs_del ===== */

    TEST("cgs_del: begin == end == len passes, end == len + 1 fails");
    {
        char s[16] = "hello";
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_del(s, 5, 5));
        ASSERT_EQ(err.ec, CGS_OK);
        EXPECT_ASSERT_PASS(err = cgs_del(s, 0, 0));
        ASSERT_EQ(err.ec, CGS_OK);
        EXPECT_ASSERT_FAIL(err = cgs_del(s, 0, 6));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_STR_EQ(s, "hello");
    }

    TEST("cgs_del: begin past the length fails");
    {
        char s[16] = "hello";
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_del(s, 6, 6));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_STR_EQ(s, "hello");
    }

    TEST("cgs_del: begin > end fails, begin == end passes");
    {
        CGS_DStr d = cgs_dstr_init_from("hello");
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_del(&d, 3, 2));
        ASSERT_EQ(err.ec, CGS_BAD_RANGE);
        ASSERT_STR_EQ(&d, "hello");
        EXPECT_ASSERT_PASS(err = cgs_del(&d, 3, 3));
        ASSERT_EQ(err.ec, CGS_OK);
        EXPECT_ASSERT_PASS(err = cgs_del(&d, 0, 5));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&d), 0);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_del: any range on an empty string other than [0, 0) fails");
    {
        char s[8] = "";
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_del(s, 0, 0));
        ASSERT_EQ(err.ec, CGS_OK);
        EXPECT_ASSERT_FAIL(err = cgs_del(s, 0, 1));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        EXPECT_ASSERT_FAIL(err = cgs_del(s, 1, 0));
        ASSERT_TRUE(err.ec == CGS_INDEX_OUT_OF_BOUNDS || err.ec == CGS_BAD_RANGE);
    }

    /* ===== cgs_replace_range ===== */

    TEST("cgs_replace_range: [len, len) passes, end == len + 1 fails");
    {
        char s[16] = "hello";
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_replace_range(s, 5, 5, "!"));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(s, "hello!");
        EXPECT_ASSERT_FAIL(err = cgs_replace_range(s, 0, 7, "x"));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_STR_EQ(s, "hello!");
    }

    TEST("cgs_replace_range: begin past the length fails");
    {
        CGS_DStr d = cgs_dstr_init_from("hello");
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_replace_range(&d, 6, 6, "x"));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_STR_EQ(&d, "hello");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace_range: begin > end fails, the whole range passes");
    {
        char mem[16] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_replace_range(&sb, 4, 1, "x"));
        ASSERT_EQ(err.ec, CGS_BAD_RANGE);
        ASSERT_STR_EQ(&sb, "hello");
        EXPECT_ASSERT_PASS(err = cgs_replace_range(&sb, 0, 5, "bye"));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "bye");
    }

    TEST("cgs_replace_range: a valid range into a dst that is too small passes");
    {
        GUARDED_STRBUF(sb, mem, 6, "hello");
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_replace_range(&sb, 1, 2, "EEE"));
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_replace_range: a valid range overlapping dst passes");
    {
        char s[32] = "hello";
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_replace_range(s, 1, 4, cgs_strv(s, 0, 5)));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(s, "hhelloo");
    }

    /* ===== cgs_strv ===== */

    TEST("cgs_strv: begin == len passes, begin == len + 1 fails");
    {
        char s[16] = "abc";
        CGS_StrView v;
        EXPECT_ASSERT_PASS(v = cgs_strv(s, 3));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_PASS(v = cgs_strv(s, 0));
        ASSERT_STR_EQ(v, "abc");
        EXPECT_ASSERT_FAIL((void)cgs_strv(s, 4));
    }

    TEST("cgs_strv: [len, len) and [0, len) pass, end == len + 1 fails");
    {
        char s[16] = "abc";
        CGS_StrView v;
        EXPECT_ASSERT_PASS(v = cgs_strv(s, 3, 3));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_PASS(v = cgs_strv(s, 0, 3));
        ASSERT_STR_EQ(v, "abc");
        EXPECT_ASSERT_FAIL((void)cgs_strv(s, 0, 4));
    }

    TEST("cgs_strv: begin > end fails");
    {
        char s[16] = "abcdef";
        CGS_StrView v;
        EXPECT_ASSERT_PASS(v = cgs_strv(s, 2, 2));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_FAIL((void)cgs_strv(s, 3, 2));
    }

    TEST("cgs_strv: the bounds are checked against the length of src, not its capacity");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr d = cgs_dstr_init(16);
        cgs_append(&d, "abc");
        EXPECT_ASSERT_FAIL((void)cgs_strv(&sb, 4));
        EXPECT_ASSERT_FAIL((void)cgs_strv(&d, 0, 4));
        EXPECT_ASSERT_FAIL((void)cgs_strv(d, 4));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_strv: a view of a view checks the length of the inner view");
    {
        char s[16] = "abcdef";
        CGS_StrView inner = cgs_strv(s, 1, 3);
        CGS_StrView v;
        EXPECT_ASSERT_PASS(v = cgs_strv(inner, 2));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_FAIL((void)cgs_strv(inner, 3));
        EXPECT_ASSERT_FAIL((void)cgs_strv(inner, 0, 3));
    }

    /* ===== cgs_zstrv ===== */

    TEST("cgs_zstrv: begin == len passes, begin == len + 1 fails");
    {
        char s[16] = "abc";
        CGS_ZStrView v;
        EXPECT_ASSERT_PASS(v = cgs_zstrv(s, 3));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_PASS(v = cgs_zstrv(s));
        ASSERT_STR_EQ(v, "abc");
        EXPECT_ASSERT_FAIL((void)cgs_zstrv(s, 4));
    }

    TEST("cgs_zstrv: the bound is the length of src, not its capacity");
    {
        CGS_DStr d = cgs_dstr_init(16);
        cgs_append(&d, "ab");
        CGS_ZStrView v;
        EXPECT_ASSERT_PASS(v = cgs_zstrv(&d, 2));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_FAIL((void)cgs_zstrv(&d, 3));
        cgs_dstr_deinit(&d);
    }

    /* ===== cgs_advance ===== */

    TEST("cgs_advance (1): zstr_t src, by == len passes, by == len + 1 fails");
    {
        char s[16] = "abc";
        CGS_ZStrView v;
        EXPECT_ASSERT_PASS(v = cgs_advance(s, 3));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_FAIL((void)cgs_advance(s, 4));
    }

    TEST("cgs_advance (2): StrView src, by == len passes, by == len + 1 fails");
    {
        char s[16] = "abcdef";
        CGS_StrView src = cgs_strv(s, 0, 3);
        CGS_StrView v;
        EXPECT_ASSERT_PASS(v = cgs_advance(src, 3));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_FAIL((void)cgs_advance(src, 4));
    }

    TEST("cgs_advance (3): CGS_StrView*, by == len passes, by == len + 1 fails");
    {
        char s[16] = "abcdef";
        CGS_StrView v = cgs_strv(s, 0, 3);
        EXPECT_ASSERT_PASS(cgs_advance(&v, 2));
        ASSERT_STR_EQ(v, "c");
        EXPECT_ASSERT_PASS(cgs_advance(&v, 1));
        ASSERT_EQ(cgs_len(v), 0);
        EXPECT_ASSERT_FAIL(cgs_advance(&v, 1));
    }

    TEST("cgs_advance (4): CGS_ZStrView*, by == len passes, by == len + 1 fails");
    {
        char s[16] = "abc";
        CGS_ZStrView v = cgs_zstrv(s);
        EXPECT_ASSERT_PASS(cgs_advance(&v, 3));
        ASSERT_EQ(cgs_len(v), 0);
        CGS_ZStrView w = cgs_zstrv(s);
        EXPECT_ASSERT_FAIL(cgs_advance(&w, 4));
    }

    TEST("cgs_advance: by 0 on an empty string passes");
    {
        CGS_StrView v = cgs_strv("");
        CGS_ZStrView z = cgs_zstrv("");
        EXPECT_ASSERT_PASS(cgs_advance(&v, 0); cgs_advance(&z, 0); (void)cgs_advance("", 0));
        ASSERT_EQ(cgs_len(v), 0);
        ASSERT_EQ(cgs_len(z), 0);
    }

    /* ===== the fmt family ===== */

    TEST("cgs_sprintf: each format error fails a cgs_assert");
    {
        char b[32];
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "x%[", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "x%[1]", 1));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "x%[]%[]", 1));
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "x%[]", 1, 2));
        ASSERT_EQ(err.ec, CGS_TOO_MANY_ARGS);
    }

    TEST("cgs_sprintf: more malformed fmts fail a cgs_assert");
    {
        char b[32];
        Tagged t = {1};
        CGS_Error err;
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "50%"));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "a%db", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "%[abc]", 1));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "%[(a(b)]", t));
        ASSERT_EQ(err.ec, CGS_BAD_FORMAT);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "%[0]"));
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "x%[]"));
        ASSERT_EQ(err.ec, CGS_NOT_ENOUGH_ARGS);
        EXPECT_ASSERT_FAIL(err = cgs_sprintf(b, "plain", 1));
        ASSERT_EQ(err.ec, CGS_TOO_MANY_ARGS);
    }

    TEST("cgs_sprintf: valid fmts at the edges pass");
    {
        char b[64];
        Tagged t = {3};
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, "100%%"));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(b, "100%");
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, "%[1]%[0]", "a", "b"));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(b, "ba");
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, "%[]%[]", 1, 2));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(b, "12");
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, "%[(a(b)c)]", t));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_STR_EQ(b, "id=3[a(b)c]");
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, "%[0]", 1, 2));
        ASSERT_EQ(err.ec, CGS_OK); /* an index is used, so unused arguments are allowed */
        ASSERT_STR_EQ(b, "1");
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, ""));
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(b), 0);
    }

    TEST("cgs_appendf, cgs_fprintf, cgs_printf: format errors fail a cgs_assert");
    {
        char b[32] = "";
        char out[64];
        FILE *f = tmpfile();
        CGS_Error e1, e2, e3;
        EXPECT_ASSERT_FAIL(e1 = cgs_appendf(b, "%[]%[]", 1));
        ASSERT_EQ(e1.ec, CGS_NOT_ENOUGH_ARGS);
        EXPECT_ASSERT_FAIL(e2 = cgs_fprintf(f, "%[2]", 1));
        ASSERT_EQ(e2.ec, CGS_INDEX_OUT_OF_BOUNDS);
        int saved = capture_stdout_begin();
        EXPECT_ASSERT_FAIL(e3 = cgs_printf("%[", 1));
        capture_stdout_end(saved, out, sizeof out);
        ASSERT_EQ(e3.ec, CGS_BAD_FORMAT);
        fclose(f);
    }

    TEST("cgs_sprintf: a dst that is too small passes");
    {
        GUARDED_STRBUF(sb, mem, 4, "");
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_sprintf(&sb, "%[]", 123456));
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(guard_ok(mem, 4));
    }

    TEST("cgs_appendf: a failing custom writer passes");
    {
        CGS_CustomWriter w = {.base = {.write = failing_write}};
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_appendf(&w, "a%[]b", 1));
        ASSERT_EQ(err.ec, CGS_IO_ERROR);
    }

    TEST("cgs_sprintf: a failing tostr passes, and its error is returned");
    {
        char b[32];
        FailingObj o = {0};
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_sprintf(b, "x%[]", o));
        ASSERT_EQ(err.ec, CGS_ENCODING_ERROR);
    }

    /* ===== cgs_replace ===== */

    TEST("cgs_replace: target overlapping dst fails, CGS_ALIASING_ERROR");
    {
        char s[16] = "a-b";
        CGS_Result(unsigned) r;
        EXPECT_ASSERT_FAIL(r = cgs_replace(s, cgs_strv(s, 1, 2), "x"));
        ASSERT_EQ(r.err.ec, CGS_ALIASING_ERROR);
    }

    TEST("cgs_replace: replacement overlapping dst fails, CGS_ALIASING_ERROR");
    {
        CGS_DStr d = cgs_dstr_init_from("a-b");
        CGS_Result(unsigned) r;
        EXPECT_ASSERT_FAIL(r = cgs_replace(&d, "-", &d));
        ASSERT_EQ(r.err.ec, CGS_ALIASING_ERROR);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_replace: target and replacement that don't overlap dst pass");
    {
        char s[16] = "a-b-a";
        char other[16] = "-+";
        CGS_Result(unsigned) r;
        EXPECT_ASSERT_PASS(r = cgs_replace(s, cgs_strv(other, 0, 1), cgs_strv(other, 1, 2)));
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
        ASSERT_STR_EQ(s, "a+b+a");
        char same[] = "a";
        EXPECT_ASSERT_PASS(r = cgs_replace(s, same, same));
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
        ASSERT_STR_EQ(s, "a+b+a");
    }

    /* ===== errors that are not checked with cgs_assert ===== */

    TEST("cgs_replace_first: CGS_NOT_FOUND passes");
    {
        char s[16] = "abc";
        CGS_Error err;
        EXPECT_ASSERT_PASS(err = cgs_replace_first(s, "z", "x"));
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
    }

    TEST("cgs_copy, cgs_append, cgs_putc: CGS_DST_TOO_SMALL passes");
    {
        GUARDED_STRBUF(a, amem, 3, "");
        GUARDED_STRBUF(b, bmem, 3, "ab");
        GUARDED_STRBUF(c, cmem, 3, "ab");
        CGS_Error e1, e2, e3;
        EXPECT_ASSERT_PASS(
            e1 = cgs_copy(&a, "abcdef");
            e2 = cgs_append(&b, "cd");
            e3 = cgs_putc(&c, 'c')
        );
        ASSERT_EQ(e1.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(e2.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(e3.ec, CGS_DST_TOO_SMALL);
    }

    TEST("cgs_append, cgs_insert: CGS_ALLOC_ERROR passes");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("ab", &ta.base);
        cgs_dstr_shrink_to_fit(&d);
        ta.fail_after = 0;
        CGS_Error e1, e2;
        EXPECT_ASSERT_PASS(
            e1 = cgs_append(&d, "a string much longer than two characters");
            e2 = cgs_insert(&d, "another string much longer than two", 1)
        );
        ASSERT_EQ(e1.ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(e2.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_fwrite: CGS_IO_ERROR passes");
    {
        FILE *f = open_read_only_file("cgs_test_assert_ro.tmp");
        ASSERT_NOT_NULL(f);
        if (f)
        {
            setvbuf(f, NULL, _IONBF, 0);
            CGS_Error err;
            EXPECT_ASSERT_PASS(err = cgs_fwrite(f, "abc"));
            ASSERT_EQ(err.ec, CGS_IO_ERROR);
            fclose(f);
        }
        remove("cgs_test_assert_ro.tmp");
    }
}
