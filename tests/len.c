#include "test_common.h"
#define cgs_debug_break()


// Forward declaration for appender state

// ============================================================================
// Edge Case Tests for cgs_len
// ============================================================================

void test_len() {
    TEST("cgs_len: CGS_DStr from cgs_dstr_init(0)");;;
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

    FOR_EACH_ANYSTR("cgs_len: every anystr_t type", "hello",
        ASSERT_EQ(cgs_len(s), 5));

    FOR_EACH_ANYSTR("cgs_len: every anystr_t type, empty", "",
        ASSERT_EQ(cgs_len(s), 0));

    TEST("cgs_len: char array uses strlen, not its size");
    {
        char buf[32] = "abc";
        ASSERT_EQ(cgs_len(buf), 3);
    }

    TEST("cgs_len: StrView uses its own length, not strlen");
    {
        CGS_StrView v = cgs_strv("hello world", 6, 8);
        ASSERT_EQ(cgs_len(v), 2);
    }
}
