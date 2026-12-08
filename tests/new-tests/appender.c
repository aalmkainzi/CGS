#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

// ============================================================================
// Edge Case Tests for appender
// ============================================================================

void test_appender() {
    TEST("cgs_appender: basic usage");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("start");
        CGS_AppenderState state = {};
        CGS_MutStrRef appender = cgs_appender(&dstr, &state);
        cgs_append(appender, "end");
        CGS_Error err = cgs_commit_appender(&dstr, appender);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "startend"));
        cgs_dstr_deinit(&dstr);
    }
    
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
    
    TEST("cgs_appender: multiple appends before commit");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("start");
        CGS_AppenderState state = {};
        CGS_MutStrRef appender = cgs_appender(&dstr, &state);
        cgs_append(appender, "a");
        cgs_append(appender, "b");
        cgs_append(appender, "c");
        cgs_commit_appender(&dstr, appender);
        ASSERT_TRUE(cgs_equal(&dstr, "startabc"));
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
    
    TEST("cgs_appender: commit without any appends");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("unchanged");
        CGS_AppenderState state = {};
        CGS_MutStrRef appender = cgs_appender(&dstr, &state);
        CGS_Error err = cgs_commit_appender(&dstr, appender);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "unchanged"));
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
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_ALLOC_ERROR);
        cgs_dstr_deinit(&dstr);
    }
}
