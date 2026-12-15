#include "test_common.h"

// ============================================================================
// cgs_asprintf
// ============================================================================

void test_asprintf() {
    TEST("cgs_asprintf: formats into a new DStr");
    {
        CGS_DStr s = cgs_asprintf("%[] + %[] = %[]", 1, 2, 3);
        ASSERT_NOT_NULL(s.chars);
        ASSERT_TRUE(cgs_equal(&s, "1 + 2 = 3"));
        ASSERT_EQ(cgs_len(&s), 9);
        ASSERT_TRUE(s.chars[9] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: plain fmt with no arguments");
    {
        CGS_DStr s = cgs_asprintf("no args");
        ASSERT_TRUE(cgs_equal(&s, "no args"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: empty result has non-NULL, null-terminated chars");
    {
        CGS_DStr s = cgs_asprintf("");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: empty result from an empty string argument has non-NULL chars");
    {
        CGS_DStr s = cgs_asprintf("%[]", "");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: indexed arguments and specs");
    {
        Tagged t = {8};
        CGS_DStr s = cgs_asprintf("%[1]/%[0(z)]", t, "x");
        ASSERT_TRUE(cgs_equal(&s, "x/id=8[z]"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: %% escape");
    {
        CGS_DStr s = cgs_asprintf("%[]%%", 50);
        ASSERT_TRUE(cgs_equal(&s, "50%"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: long result");
    {
        static char big[4001];
        memset(big, 'w', 4000);
        big[4000] = '\0';
        CGS_DStr s = cgs_asprintf("%[]|%[0]", big);
        ASSERT_EQ(cgs_len(&s), 8001);
        ASSERT_TRUE(cgs_ends_with(&s, "w|wwww"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: result can be modified and grown like any DStr");
    {
        CGS_DStr s = cgs_asprintf("%[]", "base");
        CGS_Error err = cgs_append(&s, " extended");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "base extended"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: formatting error keeps what was formatted before it");
    {
        CGS_DStr s = cgs_asprintf("ok %[] %[5] never", "a", "b");
        ASSERT_TRUE(cgs_equal(&s, "ok a "));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: malformed fmt keeps the text before it");
    {
        CGS_DStr s = cgs_asprintf("before %[ after", 1);
        ASSERT_TRUE(cgs_equal(&s, "before "));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: not enough arguments keeps the text before it");
    {
        CGS_DStr s = cgs_asprintf("%[]-%[]", "only");
        ASSERT_TRUE(cgs_equal(&s, "only-"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: too many arguments still holds the full output");
    {
        CGS_DStr s = cgs_asprintf("%[]", 1, 2);
        ASSERT_TRUE(cgs_equal(&s, "1"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: custom allocator is used for the result");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_asprintf(&ta.base, "%[]:%[]", "k", 9);
        ASSERT_TRUE(cgs_equal(&s, "k:9"));
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_asprintf: custom allocator stays with the DStr when it grows");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_asprintf(&ta.base, "x");
        int before = ta.allocs + ta.reallocs;
        for (int i = 0; i < 50; i++)
            cgs_append(&s, "0123456789");
        ASSERT_TRUE(ta.allocs + ta.reallocs > before);
        ASSERT_EQ(ta.live_blocks, 1);
        ASSERT_EQ(cgs_len(&s), 501);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: custom allocator with an empty result has non-NULL chars");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_asprintf(&ta.base, "");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: allocation failure gives NULL chars and length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_asprintf(&ta.base, "%[]", "will not fit anywhere");
        ASSERT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }
}
