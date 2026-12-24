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

    TEST("cgs_asprintf: empty fmt gives non-NULL chars and length 0");
    {
        CGS_DStr s = cgs_asprintf("");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: a lone %[] with no arguments fails a cgs_assert (not enough arguments), result is empty with non-NULL chars");
    {
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("%[]"));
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
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: empty result from several empty arguments has non-NULL chars");
    {
        CGS_DStr s = cgs_asprintf("%[]%[]%[]", "", cgs_strv("abc", 1, 1), "");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: empty result can be appended to later");
    {
        CGS_DStr s = cgs_asprintf("");
        CGS_Error err = cgs_append(&s, "grown");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&s, "grown"));
        ASSERT_NOT_NULL(s.chars);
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
        ASSERT_TRUE(cgs_starts_with(&s, big));
        ASSERT_TRUE(s.chars[4000] == '|');
        ASSERT_TRUE(cgs_ends_with(&s, big));
        ASSERT_TRUE(s.chars[8001] == '\0');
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
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("ok %[] %[5] never", "a", "b"));
        ASSERT_TRUE(cgs_equal(&s, "ok a "));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: malformed fmt keeps the text before it");
    {
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("before %[ after", 1));
        ASSERT_TRUE(cgs_equal(&s, "before "));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: not enough arguments keeps the text before it");
    {
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("%[]-%[]", "only"));
        ASSERT_TRUE(cgs_equal(&s, "only-"));
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: error before anything is written gives non-NULL chars and length 0");
    {
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("%[ never", 1));
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: index error before anything is written gives non-NULL chars and length 0");
    {
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("%[3]rest", 1));
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_asprintf: too many arguments still holds the full output");
    {
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf("%[]", 1, 2));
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

    TEST("cgs_asprintf: custom allocator with an empty result still gives an allocated DStr");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_asprintf(&ta.base, "");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: custom allocator, empty arguments still give an allocated DStr");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s = cgs_asprintf(&ta.base, "%[]%[]", "", "");
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: custom allocator, a lone %[] with no arguments fails a cgs_assert (not enough arguments), still gives an allocated DStr");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf(&ta.base, "%[]"));
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: custom allocator, error before any output still gives an allocated DStr");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr s;
        EXPECT_ASSERT_FAIL(s = cgs_asprintf(&ta.base, "%[", 1));
        ASSERT_NOT_NULL(s.chars);
        ASSERT_EQ(cgs_len(&s), 0);
        ASSERT_TRUE(s.chars && s.chars[0] == '\0');
        ASSERT_EQ(ta.live_blocks, 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: allocation failure before anything is formatted gives an empty DStr");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_asprintf(&ta.base, "%[]", "will not fit anywhere");
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        ASSERT_TRUE(ta.failures >= 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: allocation failure while growing keeps what was formatted before it");
    {
        static char big[8001];
        static char full[8008];
        memset(big, 'b', 8000);
        big[8000] = '\0';
        strcpy(full, "start|");
        strcat(full, big);

        TestAllocator ta = make_test_allocator(1); /* the first allocation succeeds, then all fail */
        CGS_DStr s = cgs_asprintf(&ta.base, "start|%[]", big);
        if (ta.failures > 0)
            ASSERT_TRUE(cgs_len(&s) < 8006);      /* an allocation failed, so not all of it */
        else
            ASSERT_TRUE(cgs_equal(&s, full));     /* no failure happened: the whole output */
        ASSERT_TRUE(cgs_starts_with(full, &s));   /* what is there is a prefix of the output */
        if (cgs_len(&s) > 0)
        {
            ASSERT_NOT_NULL(s.chars);
            ASSERT_TRUE(s.chars && s.chars[cgs_len(&s)] == '\0');
        }
        ta.fail_after = -1;
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_TRUE(ta.live_bytes == 0);
    }

    TEST("cgs_asprintf: allocation failure at any point keeps what was formatted before it");
    {
        static char big[8001];
        static char full[8003];
        memset(big, 'z', 8000);
        big[8000] = '\0';
        strcpy(full, "ab");
        strcat(full, big);

        /* How many allocations are made, and their sizes, is not documented, so
         * let n of them succeed, for every n until none fails. */
        bool failed = true;
        for (int n = 0; failed; n++)
        {
            TestAllocator ta = make_test_allocator(n);
            CGS_DStr s = cgs_asprintf(&ta.base, "%[]%[]", "ab", big);
            failed = ta.failures > 0;

            if (n == 0) /* the initial allocation failed */
            {
                ASSERT_TRUE(failed);
                ASSERT_NULL(s.chars);
                ASSERT_EQ(s.len, 0);
                ASSERT_EQ(s.cap, 0);
            }
            else
            {
                ASSERT_NOT_NULL(s.chars);
                ASSERT_TRUE(s.chars && s.chars[cgs_len(&s)] == '\0');
                ASSERT_TRUE(cgs_starts_with(full, &s)); /* a prefix of the full output */
                if (failed)
                    ASSERT_TRUE(cgs_len(&s) < 8002);
                else
                    ASSERT_TRUE(cgs_equal(&s, full));
            }

            cgs_dstr_deinit(&s);
            ASSERT_EQ(ta.live_blocks, 0);
        }
    }

    TEST("cgs_asprintf: failed first allocation holds nothing: NULL chars, length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_asprintf(&ta.base, "hello world");
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: failed first allocation with an empty result: NULL chars, length 0");
    {
        TestAllocator ta = make_test_allocator(0);
        CGS_DStr s = cgs_asprintf(&ta.base, "");
        ASSERT_NULL(s.chars);
        ASSERT_EQ(s.len, 0);
        ASSERT_EQ(s.cap, 0);
        ASSERT_TRUE(ta.failures >= 1);
        cgs_dstr_deinit(&s);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("cgs_asprintf: CGS_ZStrView");
    {
        CGS_ZStrView s = cgs_zstrv("%[]!");
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr a = cgs_asprintf(s, 1);
        CGS_DStr b = cgs_asprintf(&ta.base, s, 2);
        ASSERT_TRUE(cgs_equal(&a, "1!"));
        ASSERT_TRUE(cgs_equal(&b, "2!"));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    FOR_EACH_ZSTR("cgs_asprintf: every zstr_t type as fmt, both overloads", "%[]!",
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr a = cgs_asprintf(s, 1);
        CGS_DStr b = cgs_asprintf(&ta.base, s, 2);
        ASSERT_TRUE(cgs_equal(&a, "1!"));
        ASSERT_TRUE(cgs_equal(&b, "2!"));
        cgs_dstr_deinit(&a);
        cgs_dstr_deinit(&b);
        ASSERT_EQ(ta.live_blocks, 0));
}
