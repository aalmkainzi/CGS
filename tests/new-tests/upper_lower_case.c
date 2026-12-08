#include "test_common.h"
#define cgs_debug_break()


// ============================================================================
// Edge Case Tests for cgs_tolower / cgs_toupper
// ============================================================================

void test_upper_lower_case() {
    TEST("cgs_tolower: empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        cgs_tolower(&dstr);
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tolower: already lowercase");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("alllower");
        cgs_tolower(&dstr);
        ASSERT_TRUE(cgs_equal(&dstr, "alllower"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tolower: with numbers and symbols");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("Test123!@#");
        cgs_tolower(&dstr);
        ASSERT_TRUE(cgs_equal(&dstr, "test123!@#"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_toupper: empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        cgs_toupper(&dstr);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_toupper: already uppercase");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("ALLUPPER");
        cgs_toupper(&dstr);
        ASSERT_TRUE(cgs_equal(&dstr, "ALLUPPER"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_tolower: on read-only buffer (should fail)");;;
    {
        char buf[] = "TEST";
        cgs_tolower(buf);
        ASSERT_TRUE(cgs_equal(buf, "test"));
    }
}
