#include "test_common.h"
#define cgs_debug_break()


// Forward declaration for appender state

// ============================================================================
// Edge Case Tests for cgs_len
// ============================================================================

void test_len() {
    TEST("cgs_len: empty string");;;
    {
        char buf[] = "";
        ASSERT_EQ(cgs_len(buf), 0);
    }
    
    TEST("cgs_len: single null terminator");;;
    {
        char buf[1] = {'\0'};
        ASSERT_EQ(cgs_len(buf), 0);
    }
    
    TEST("cgs_len: CGS_DStr with zero capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(0);
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_len: very long string");;;
    {
        // This tests if length calculation handles large strings
        CGS_DStr dstr = cgs_dstr_init(10000);
        for (int i = 0; i < 9999; i++) {
            cgs_putc(&dstr, 'a');
        }
        ASSERT_EQ(cgs_len(&dstr), 9999);
        cgs_dstr_deinit(&dstr);
    }
}
