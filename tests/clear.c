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
    
    TEST("cgs_clear: then append");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("original");
        cgs_clear(&dstr);
        CGS_Error err = cgs_append(&dstr, "new");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "new"));
        cgs_dstr_deinit(&dstr);
    }

    FOR_EACH_MUTSTR("cgs_clear: every mutstr_t type", "hello",
        ASSERT_EQ(cgs_clear(dst).ec, CGS_OK);
        ASSERT_EQ(cgs_len(dst), 0);
        ASSERT_EQ(cgs_chars(dst)[0], '\0'));

    TEST("cgs_clear: capacity stays the same");
    {
        char mem[16] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 10);
        CGS_DStr d = cgs_dstr_init_from("hello");
        unsigned int cap = cgs_cap(&d);
        cgs_clear(&sb);
        cgs_clear(&d);
        ASSERT_EQ(cgs_cap(&sb), 10);
        ASSERT_EQ(cgs_cap(&d), cap);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_clear: returns CGS_OK even if the allocator fails");
    {
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr d = cgs_dstr_init_from("hello", &ta.base);
        CGS_DStr none = cgs_dstr_init(0, &ta.base);
        ta.fail_after = 0;
        ASSERT_EQ(cgs_clear(&d).ec, CGS_OK);
        ASSERT_EQ(cgs_clear(&none).ec, CGS_OK);
        ASSERT_EQ(cgs_len(&d), 0);
        ASSERT_EQ(cgs_len(&none), 0);
        cgs_dstr_deinit(&d);
        cgs_dstr_deinit(&none);
    }
}
