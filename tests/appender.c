#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for appender
// ============================================================================

void test_appender() {
    TEST("cgs_appender: without commit");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("start");
        CGS_AppenderState state = {};
        CGS_MutStrRef appender = cgs_appender(&dstr, &state);
        cgs_append(appender, "lost");
        // Not committed - dstr should be unchanged
        ASSERT_TRUE(cgs_equal(&dstr, "start"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_appender: on empty CGS_DStr");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_AppenderState state = {};
        CGS_MutStrRef appender = cgs_appender(&dstr, &state);
        cgs_append(appender, "first");
        cgs_commit_appender(&dstr, appender);
        ASSERT_TRUE(cgs_equal(&dstr, "first"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_appender: multiple uses with same state");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("base");
        CGS_AppenderState state = {};
        
        CGS_MutStrRef app1 = cgs_appender(&dstr, &state);
        cgs_append(app1, "1");
        cgs_commit_appender(&dstr, app1);
        
        CGS_MutStrRef app2 = cgs_appender(&dstr, &state);
        cgs_append(app2, "2");
        cgs_commit_appender(&dstr, app2);
        
        ASSERT_TRUE(cgs_equal(&dstr, "base12"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_appender: causing buffer growth");;;
    {
        CGS_DStr dstr = cgs_dstr_init(5);
        cgs_append(&dstr, "x");
        CGS_AppenderState state = {};
        CGS_MutStrRef appender = cgs_appender(&dstr, &state);
        for (int i = 0; i < 100; i++) {
            cgs_append(appender, "y");
        }
        CGS_Error err = cgs_commit_appender(&dstr, appender);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 101);
        ASSERT_EQ(cgs_count(&dstr, 'y'), 100);
        ASSERT_TRUE(cgs_starts_with(&dstr, 'x'));
        cgs_dstr_deinit(&dstr);
    }

    // Before the commit, only a type that stores its length still has the old one.
    // The length of a char array is its strlen, and the appender writes directly into its buffer.
    FOR_EACH_GROWABLE("cgs_appender: every mutstr_t type", "hello",
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(dst, &state);
        ASSERT_EQ(cgs_len(app), 0);
        ASSERT_EQ(cgs_append(app, " wor").ec, CGS_OK);
        ASSERT_EQ(cgs_append(app, "ld").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(app, " world"));
        ASSERT_EQ(cgs_len(dst), _Generic(dst, char*: 11, unsigned char*: 11, default: 5));
        ASSERT_EQ(cgs_commit_appender(dst, app).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "hello world"));
        ASSERT_EQ(cgs_chars(dst)[11], '\0'));

    FOR_EACH_MUTSTR("cgs_appender: every mutstr_t type, committed with nothing written", "hello",
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(dst, &state);
        ASSERT_EQ(cgs_commit_appender(dst, app).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "hello")));

    TEST("cgs_appender: a char pointer has no unused space");
    {
        char buf[16] = "hello";
        char *p = buf;
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(p, &state);
        ASSERT_EQ(cgs_append(app, "x").ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(cgs_commit_appender(p, app).ec, CGS_OK);
        ASSERT_TRUE(strcmp(buf, "hello") == 0);
    }

    TEST("cgs_appender: fixed-capacity dst too small, what fits is committed");
    {
        GUARDED_STRBUF(sb, mem, 9, "hello");
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(&sb, &state);
        ASSERT_EQ(cgs_append(app, "0123456").ec, CGS_DST_TOO_SMALL);
        ASSERT_STR_EQ(app, "012");
        ASSERT_EQ(cgs_commit_appender(&sb, app).ec, CGS_OK);
        ASSERT_STR_EQ(&sb, "hello012");
        ASSERT_TRUE(guard_ok(mem, 9));
    }

    TEST("cgs_appender: only sees and changes what was written to it");
    {
        char buf[64] = "keep me ";
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(buf, &state);
        cgs_append(app, "b-b");
        cgs_insert(app, "a-", 0);
        ASSERT_EQ(cgs_replace(app, "-", "+").val, 2);
        cgs_toupper(app);
        ASSERT_EQ(cgs_find(app, "keep").err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_commit_appender(buf, app).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "keep me A+B+B");
    }

    TEST("cgs_appender: clearing it doesn't clear dst");
    {
        CGS_DStr d = cgs_dstr_init_from("hello");
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(&d, &state);
        cgs_sprintf(app, "%[]", 1);
        cgs_sprintf(app, "%[]", 2);
        ASSERT_STR_EQ(app, "2");
        cgs_commit_appender(&d, app);
        ASSERT_STR_EQ(&d, "hello2");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_appender: DStr from cgs_dstr_init()");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(&d, &state);
        ASSERT_EQ(cgs_len(app), 0);
        ASSERT_EQ(cgs_append(app, "hello").ec, CGS_OK);
        ASSERT_EQ(cgs_commit_appender(&d, app).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello");
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_appender: DStr that cannot grow returns CGS_ALLOC_ERROR");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("hello", &ta.base);
        cgs_dstr_shrink_to_fit(&d);
        ta.fail_after = 0;
        CGS_AppenderState state = {};
        CGS_MutStrRef app = cgs_appender(&d, &state);
        ASSERT_EQ(cgs_append(app, "x").ec, CGS_ALLOC_ERROR);
        ASSERT_EQ(cgs_commit_appender(&d, app).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "hello");
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }
}
