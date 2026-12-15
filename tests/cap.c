#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_cap
// ============================================================================

void test_cap() {
    TEST("cgs_cap: raw char array");;;
    {
        char buf[100];
        unsigned int cap = cgs_cap(buf);
        ASSERT_TRUE(cap == 100);
    }
    
    TEST("cgs_cap: CGS_StrBuf at exact capacity");;;
    {
        char backing[5] = {'t', 'e', 's', 't', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 5);
        ASSERT_EQ(cgs_cap(&sb), 5);
    }
}
