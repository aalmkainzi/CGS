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
    
    FOR_EACH_MUTSTR("cgs_tolower: every mutstr_t type", "AbC xYz 1!_@[`{",
        ASSERT_EQ(cgs_tolower(dst).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "abc xyz 1!_@[`{")));

    FOR_EACH_MUTSTR("cgs_toupper: every mutstr_t type", "AbC xYz 1!_@[`{",
        ASSERT_EQ(cgs_toupper(dst).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(dst, "ABC XYZ 1!_@[`{")));

    TEST("cgs_tolower, cgs_toupper: the whole alphabet");
    {
        char lower[] = "abcdefghijklmnopqrstuvwxyz";
        char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        cgs_toupper(lower);
        cgs_tolower(upper);
        ASSERT_STR_EQ(lower, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        ASSERT_STR_EQ(upper, "abcdefghijklmnopqrstuvwxyz");
    }

    TEST("cgs_tolower, cgs_toupper: high bytes are unchanged in the C locale");
    {
        char buf[] = "\xe9\xc9\xff";
        ASSERT_EQ(cgs_tolower(buf).ec, CGS_OK);
        ASSERT_EQ(cgs_toupper(buf).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "\xe9\xc9\xff");
    }

    TEST("cgs_tolower, cgs_toupper: return CGS_OK even if the allocator fails");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        ASSERT_EQ(cgs_tolower(&d).ec, CGS_OK);
        ASSERT_EQ(cgs_toupper(&d).ec, CGS_OK);
        cgs_dstr_deinit(&d);
    }
}
