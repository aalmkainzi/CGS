#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_map_chars()
{
    TEST("cgs_map_chars: successful full iteration");;;
    {
        char buf[] = "hello";
        CGS_Error err = cgs_map_chars(buf, cb_toupper, NULL);
        
        ASSERT_EQ(err.ec, 0); // Success
        ASSERT_TRUE(cgs_equal(buf, "HELLO"));
    }
    
    TEST("cgs_map_chars: early exit with CGS_CALLBACK_EXIT");;;
    {
        char buf[] = "abc!def";
        int processed_count = 0;
        
        CGS_Error err = cgs_map_chars(buf, cb_exit_on_bang, &processed_count);
        
        // Verify early exit error code
        ASSERT_EQ(err.ec, CGS_CALLBACK_EXIT);
        // Verify we stopped at '!'
        ASSERT_EQ(processed_count, 3); 
    }
    
    TEST("cgs_map_chars: edge cases (empty strings)");;;
    {
        char buf[] = "";
        int processed_count = 0;
        
        CGS_Error err = cgs_map_chars(buf, cb_exit_on_bang, &processed_count);
        
        ASSERT_EQ(err.ec, 0);
        ASSERT_EQ(processed_count, 0);
    }
    
    TEST("cgs_map_chars: with CGS_DStr* and pointer types");;;
    {
        CGS_DStr ds = cgs_dstr_init_from("123!456");
        int count = 0;
        
        CGS_Error err = cgs_map_chars(&ds, cb_exit_on_bang, &count);
        
        ASSERT_EQ(err.ec, CGS_CALLBACK_EXIT);
        ASSERT_EQ(count, 3);
        
        cgs_dstr_deinit(&ds);
    }
}
