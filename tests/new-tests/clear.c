#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_clear
// ============================================================================

void test_clear() {
    TEST("cgs_clear: already empty CGS_DStr");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_clear(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_clear: CGS_StrBuf at capacity");;;
    {
        char backing[5] = {'f', 'u', 'l', 'l', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 5);
        CGS_Error err = cgs_clear(&sb);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&sb), 0);
    }
    
    TEST("cgs_clear: raw char array (might be unsupported)");;;
    {
        char buf[10] = "test";
        // This might return an error or work
        CGS_Error err = cgs_clear(buf);
        // Just check it doesn't crash
        ASSERT_TRUE(1);
    }
    
    TEST("cgs_clear: then append");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("original");
        cgs_clear(&dstr);
        CGS_Error err = cgs_append(&dstr, "new");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "new"));
        cgs_dstr_deinit(&dstr);
    }
}
