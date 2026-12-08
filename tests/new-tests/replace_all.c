#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

void test_replace_all()
{
    TEST("cgs_replace: standard multiple replacement");;;
    {
        CGS_DStr s = cgs_dstr_init_from("banana");
        auto res = cgs_replace(&s, "a", "o");
        // Result: "bonono", count: 3
        ASSERT_TRUE(res.val == 3 && cgs_equal(&s, "bonono"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: empty target (Injection behavior)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        // Standard behavior (Python/JS): Replace "" with "-"
        // This usually results in "-a-b-c-"
        auto res = cgs_replace(&s, "", "-");
        ASSERT_TRUE(cgs_equal(&s, "-a-b-c-"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: replacement contains target (No infinite loop)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("a");
        // Replacing "a" with "aa" should only happen once per original match
        auto res = cgs_replace(&s, "a", "aa");
        ASSERT_TRUE(res.val == 1 && cgs_equal(&s, "aa"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: non-overlapping counts");;;
    {
        CGS_DStr s = cgs_dstr_init_from("aaaaa"); 
        auto res = cgs_replace(&s, "aa", "b");
        // Result must be "bba", count must be 2
        ASSERT_TRUE(res.val == 2);
        ASSERT_TRUE(cgs_equal(&s, "bba"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: target longer than source");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        auto res = cgs_replace(&s, "abcd", "x");
        ASSERT_TRUE(res.val == 0 && cgs_equal(&s, "abc"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: multiple replacements with different lengths");;;
    {
        CGS_DStr s = cgs_dstr_init_from("1-2-3");
        // Growing the string: "1" -> "one"
        auto res = cgs_replace(&s, "-", "---");
        ASSERT_TRUE(cgs_equal(&s, "1---2---3"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace: fixed buffer too small");;;
    {
        char buf[5] = "abc"; // Small fixed buffer
        auto res = cgs_replace(buf, "b", "verylongstring");
        ASSERT_TRUE(res.err.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_replace_first: fixed buffer too small");;;
    {
        char buf[5] = "abc"; // Small fixed buffer
        CGS_Error res = cgs_replace_first(buf, "b", "verylongstring");
        ASSERT_TRUE(res.ec == CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_replace: target not found");;;
    {
        CGS_DStr s = cgs_dstr_init_from("hello");
        auto res = cgs_replace(&s, "world", "earth");
        ASSERT_TRUE(res.val == 0 && res.err.ec == CGS_NOT_FOUND);
        cgs_dstr_deinit(&s);
    }
}
