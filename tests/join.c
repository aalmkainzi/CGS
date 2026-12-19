#include "test_common.h"

// ============================================================================
// cgs_join
// ============================================================================

void test_join() {

    /* ── what is written ─────────────────────────────────────────────── */

    TEST("cgs_join: single element");
    {
        char s1[] = "lonely";
        CGS_StrView views[] = { cgs_strv(s1, 0, 6) };
        CGS_StrViewArray arr = cgs_strv_arr_from(views);
        CGS_DStr dst = cgs_dstr_init(10);
        CGS_Error err = cgs_join(&dst, arr, ",");
        ASSERT_EQ(err.ec, CGS_OK);
        // no delim after the last string: "lonely", not "lonely,"
        ASSERT_TRUE(cgs_equal(&dst, "lonely"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: doc example");
    {
        CGS_DStr s = cgs_dstr_init();
        CGS_Error err = cgs_join(&s, cgs_strv_arr("a", "b", "c"), ", ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "a, b, c"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_join: two elements");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("left", "right"), "|");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "left|right"));
        ASSERT_EQ(cgs_len(&dst), 10);
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: multi-char delimiter");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("a", "b"), "::");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "a::b"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: empty delimiter concatenates the strings");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("a", "b", "c"), "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "abc"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: all strings empty gives only the delimiters");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("", "", ""), ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, ",,"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: empty first and last strings");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("", "mid", ""), ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, ",mid,"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: single empty string writes nothing");
    {
        CGS_DStr dst = cgs_dstr_init_from("old");
        CGS_Error err = cgs_join(&dst, cgs_strv_arr(""), ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dst), 0);
        ASSERT_EQ(cgs_chars(&dst)[0], '\0');
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: delimiter that also appears in the strings");
    {
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("a,b", "c"), ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "a,b,c"));
        cgs_dstr_deinit(&dst);
    }

    /* ── empty arrays ────────────────────────────────────────────────── */

    TEST("cgs_join: empty array leaves dst empty");
    {
        CGS_StrView views[] = { cgs_strv("unused") };
        CGS_DStr dst = cgs_dstr_init_from("old contents");
        CGS_Error err = cgs_join(&dst, cgs_strv_arr_from(views, 0), ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dst), 0);
        ASSERT_EQ(cgs_chars(&dst)[0], '\0');
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: empty array into a char array");
    {
        CGS_StrView views[] = { cgs_strv("unused") };
        char buf[16] = "old";
        CGS_Error err = cgs_join(buf, cgs_strv_arr_from(views, 0), ", ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(buf), 0);
        ASSERT_EQ(buf[0], '\0');
    }

    {
        CGS_StrView views_[] = { cgs_strv("unused") };
        TEST_EMPTY_WRITE("cgs_join (empty array)", cgs_join(&d, cgs_strv_arr_from(views_, 0), ","));
        TEST_EMPTY_WRITE_TO_FAILED("cgs_join (empty array)", cgs_join(&d, cgs_strv_arr_from(views_, 0), ","));
    }

    /* ── building the array ──────────────────────────────────────────── */

    TEST("cgs_join: array from a C array uses its whole length");
    {
        CGS_StrView views[] = { cgs_strv("x"), cgs_strv("y"), cgs_strv("z") };
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr_from(views), "-");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "x-y-z"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: array from a pointer and a length uses only that many");
    {
        CGS_StrView views[] = { cgs_strv("x"), cgs_strv("y"), cgs_strv("z") };
        CGS_StrView *p = views;
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr_from(p, 2), "-");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "x-y"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: array of views that are not null-terminated");
    {
        char text[] = "alpha beta gamma";
        CGS_StrView views[] = { cgs_strv(text, 0, 5), cgs_strv(text, 6, 10), cgs_strv(text, 11, 16) };
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr_from(views), ", ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "alpha, beta, gamma"));
        cgs_dstr_deinit(&dst);
    }

    TEST("cgs_join: array of mixed string types from cgs_strv_arr");
    {
        char arr_[] = "one";
        CGS_DStr two = cgs_dstr_init_from("two");
        char three_mem[8] = "three";
        CGS_StrBuf three = cgs_strbuf_init_from_cstr(three_mem);
        CGS_StrView four = cgs_strv("xfourx", 1, 5);
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr(arr_, &two, three, four), " ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "one two three four"));
        cgs_dstr_deinit(&dst);
        cgs_dstr_deinit(&two);
    }

    TEST("cgs_join: array from cgs_split joined back with the same delimiter");
    {
        char text[] = "a,b,,c";
        CGS_StrViewArray parts = cgs_split(text, ",");
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, parts, ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "a,b,,c"));
        cgs_dstr_deinit(&dst);
        cgs_dealloc(cgs_get_default_allocator(), parts.strs, CGS_StrView, parts.cap);
    }

    FOR_EACH_ANYSTR("cgs_join: every anystr_t type as the delimiter", ", ",
        CGS_DStr dst = cgs_dstr_init();
        CGS_Error err = cgs_join(&dst, cgs_strv_arr("a", "b", "c"), s);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dst, "a, b, c"));
        cgs_dstr_deinit(&dst));

    /* ── destinations ────────────────────────────────────────────────── */

    FOR_EACH_MUTSTR("cgs_join: every mutstr_t type is cleared first", "old contents",
        CGS_Error err = cgs_join(dst, cgs_strv_arr("a", "b", "c"), ", ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "a, b, c"));
        ASSERT_EQ(cgs_len(dst), 7);
        ASSERT_EQ(cgs_chars(dst)[7], '\0'));

    FOR_EACH_GROWABLE("cgs_join: every mutstr_t type, result longer than the old contents", "old",
        CGS_Error err = cgs_join(dst, cgs_strv_arr("first", "second", "third"), ", ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "first, second, third"));
        ASSERT_EQ(cgs_chars(dst)[20], '\0'));

    TEST("cgs_join: MutStrRef to a DStr grows it");
    {
        CGS_DStr d = cgs_dstr_init_from("ab");
        cgs_dstr_shrink_to_fit(&d);
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        CGS_Error err = cgs_join(ref, cgs_strv_arr("a long string", "another long string"), " and ");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "a long string and another long string"));
        ASSERT_EQ(d.len, 37);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_join: result fits a StrBuf exactly");
    {
        GUARDED_STRBUF(sb, mem, 6, "old");
        CGS_Error err = cgs_join(&sb, cgs_strv_arr("ab", "cd"), "-");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "ab-cd"));
        ASSERT_EQ(cgs_len(&sb), 5);
        ASSERT_EQ(mem[5], '\0');
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    /* ── errors ──────────────────────────────────────────────────────── */

    TEST("cgs_join: too small fills dst to its capacity, cut inside a string");
    {
        GUARDED_STRBUF(sb, mem, 5, "");
        CGS_Error err = cgs_join(&sb, cgs_strv_arr("long", "strings"), ",");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "long"));
        ASSERT_EQ(cgs_len(&sb), 4);
        ASSERT_EQ(mem[4], '\0');
        ASSERT_TRUE(guard_ok(mem, 5));
    }

    TEST("cgs_join: too small fills dst to its capacity, cut inside the delimiter");
    {
        GUARDED_STRBUF(sb, mem, 4, "");
        CGS_Error err = cgs_join(&sb, cgs_strv_arr("ab", "cd"), "::");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "ab:"));
        ASSERT_EQ(cgs_len(&sb), 3);
        ASSERT_EQ(mem[3], '\0');
        ASSERT_TRUE(guard_ok(mem, 4));
    }

    TEST("cgs_join: too small clears old contents before filling");
    {
        GUARDED_STRBUF(sb, mem, 6, "hello");
        CGS_Error err = cgs_join(&sb, cgs_strv_arr("abc", "def"), ", ");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abc, "));
        ASSERT_EQ(cgs_len(&sb), 5);
        ASSERT_TRUE(guard_ok(mem, 6));
    }

    TEST("cgs_join: char array too small");
    {
        char buf[4] = "";
        CGS_Error err = cgs_join(buf, cgs_strv_arr("a", "b", "c"), ", ");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "a, "));
        ASSERT_EQ(buf[3], '\0');
    }

    TEST("cgs_join: char pointer, capacity is its length + 1");
    {
        char mem[16] = "abc";
        char *p = mem;
        CGS_Error err = cgs_join(p, cgs_strv_arr("x", "y", "z"), "-");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "x-y") == 0);
    }

    TEST("cgs_join: MutStrRef with a capacity too small");
    {
        char mem[16] = "";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 4);
        CGS_Error err = cgs_join(ref, cgs_strv_arr("ab", "cd"), "-");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(strcmp(mem, "ab-") == 0);
    }

    TEST("cgs_join: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_dstr_init_from("ab", &ta.base);
        cgs_dstr_shrink_to_fit(&s);
        ta.fail_after = 0;
        CGS_Error err = cgs_join(&s, cgs_strv_arr("a string much longer", "than two characters"), ", ");
        ASSERT_EQ(err.ec, CGS_ALLOC_ERROR);
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }
}
