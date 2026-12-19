#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

typedef struct MapLog
{
    char *seen[16];
    int   n;
    int   stop_at; // returns false at this call, counted from 0. -1 never stops
} MapLog;

static bool cb_log(char *c, void *arg)
{
    MapLog *log = arg;
    log->seen[log->n] = c;
    *c = (char)('0' + log->n);
    return log->n++ != log->stop_at;
}

static bool cb_arg_is_null([[maybe_unused]] char *c, void *arg)
{
    return arg == NULL;
}

void test_map_chars()
{
    TEST("cgs_map_chars: edge cases (empty strings)");;;
    {
        char buf[] = "";
        int processed_count = 0;
        
        CGS_Error err = cgs_map_chars(buf, cb_exit_on_bang, &processed_count);
        
        ASSERT_EQ(err.ec, 0);
        ASSERT_EQ(processed_count, 0);
    }
    
    FOR_EACH_MUTSTR("cgs_map_chars: every mutstr_t type", "abc",
        ASSERT_EQ(cgs_map_chars(dst, cb_toupper, NULL).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ABC")));

    TEST("cgs_map_chars: goes from first to last, passing a pointer to each char and arg");
    {
        char buf[8] = "abcd";
        MapLog log = {.stop_at = -1};
        ASSERT_EQ(cgs_map_chars(buf, cb_log, &log).ec, CGS_OK);
        ASSERT_EQ(log.n, 4);
        for (int i = 0; i < log.n; i++)
            ASSERT_TRUE(log.seen[i] == &buf[i]);
        ASSERT_STR_EQ(buf, "0123");
    }

    TEST("cgs_map_chars: arg is NULL by default");
    {
        char buf[8] = "abc";
        int x = 0;
        ASSERT_EQ(cgs_map_chars(buf, cb_arg_is_null).ec, CGS_OK);
        ASSERT_EQ(cgs_map_chars(buf, cb_arg_is_null, &x).ec, CGS_CALLBACK_EXIT);
    }

    TEST("cgs_map_chars: stopping early keeps what was changed, the rest is not visited");
    {
        char buf[8] = "abcd";
        MapLog log = {.stop_at = 1};
        ASSERT_EQ(cgs_map_chars(buf, cb_log, &log).ec, CGS_CALLBACK_EXIT);
        ASSERT_EQ(log.n, 2);
        ASSERT_STR_EQ(buf, "01cd");
    }

    TEST("cgs_map_chars: stopping at the first and at the last char");
    {
        char first[8] = "abcd";
        char last[8]  = "abcd";
        MapLog log_first = {.stop_at = 0};
        MapLog log_last  = {.stop_at = 3};
        ASSERT_EQ(cgs_map_chars(first, cb_log, &log_first).ec, CGS_CALLBACK_EXIT);
        ASSERT_EQ(cgs_map_chars(last, cb_log, &log_last).ec, CGS_CALLBACK_EXIT);
        ASSERT_EQ(log_first.n, 1);
        ASSERT_EQ(log_last.n, 4);
    }

    TEST("cgs_map_chars: DStr from cgs_dstr_init()");
    {
        CGS_DStr d = cgs_dstr_init();
        MapLog log = {.stop_at = 0};
        ASSERT_EQ(cgs_map_chars(&d, cb_log, &log).ec, CGS_OK);
        ASSERT_EQ(log.n, 0);
        cgs_dstr_deinit(&d);
    }
}
