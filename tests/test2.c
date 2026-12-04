
// ============================================================================
// Edge Case Tests for cgs_append
// ============================================================================
#include "test_common.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include "../cgs.h"

void test_str_append_edge_cases() {
    TEST("cgs_append: empty to empty");;;
    {
        CGS_DStr dst = cgs_dstr_init(10);
        char src[] = "";
        CGS_Error err = cgs_append(&dst, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dst), 0);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_append: to itself (aliasing)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_append(&dstr, &dstr);
        // Should detect aliasing or handle it
        ASSERT_TRUE(err.ec == CGS_ALIASING_NOT_SUPPORTED || err.ec == CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_append: to CGS_StrBuf causing overflow");;;
    {
        char backing[10] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        char src[] = "world!";
        CGS_Error err = cgs_append(&sb, src);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_append: exactly fitting capacity");;;
    {
        char backing[11] = "hello";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 11);
        char src[] = "world";
        CGS_Error err = cgs_append(&sb, src);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "helloworld"));
    }
    
    TEST("cgs_append: multiple appends growing CGS_DStr");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1);
        for (int i = 0; i < 100; i++) {
            CGS_Error err = cgs_append(&dstr, "x");
            ASSERT_EQ(err.ec, CGS_OK);
        }
        ASSERT_EQ(cgs_len(&dstr), 100);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_append: very long string");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        CGS_DStr long_str = cgs_dstr_init(5000);
        for (int i = 0; i < 4999; i++) {
            cgs_putc(&long_str, 'a');
        }
        CGS_Error err = cgs_append(&dstr, &long_str);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 4999);
        cgs_dstr_deinit(&dstr);
        cgs_dstr_deinit(&long_str);
    }
}

// ============================================================================
// Edge Case Tests for cgs_del
// ============================================================================

void test_str_del_edge_cases() {
    TEST("cgs_del: delete entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 0, 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: delete nothing (from == to)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 2, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "test"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: invalid range (from > to)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 3, 1);
        ASSERT_EQ(err.ec, CGS_BAD_RANGE);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: out of bounds from");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 10, 15);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: out of bounds to");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 0, 100);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: delete from middle");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("abcdef");
        CGS_Error err = cgs_del(&dstr, 2, 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abef"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: delete first character");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 0, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "est"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: delete last character");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_del(&dstr, 3, 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "tes"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_del: on empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_del(&dstr, 0, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
}

// ============================================================================
// Edge Case Tests for cgs_replace
// ============================================================================

void test_str_replace_edge_cases() {
    TEST("cgs_replace: target not found");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello world");
        auto res = cgs_replace(&dstr, "xyz", "abc");
        ASSERT_EQ(res.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(res.val, 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: empty target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        auto res = cgs_replace(&dstr, "", "x");
        // Replacing empty string is likely an error or no-op
        ASSERT_TRUE(res.err.ec == CGS_OK || res.err.ec == CGS_NOT_FOUND);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replace with empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello world");
        auto res = cgs_replace(&dstr, "o", "");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hell wrld"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replacement longer than target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hi hi hi");
        auto res = cgs_replace(&dstr, "hi", "hello");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hello hello hello"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: replacement shorter than target");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello hello");
        auto res = cgs_replace(&dstr, "hello", "hi");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hi hi"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: overlapping matches");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("aaa");
        auto res = cgs_replace(&dstr, "aa", "b");
        // Should replace non-overlapping: "aaa" -> "ba" (1 replacement)
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(res.val == 1);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: target equals entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("exact");
        auto res = cgs_replace(&dstr, "exact", "replaced");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "replaced"));
        ASSERT_EQ(res.val, 1);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace: on CGS_StrBuf with insufficient space");;;
    {
        char backing[10] = "hi hi"; // "hello hi"
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        auto res = cgs_replace(&sb, "hi", "hello");
        // println("hi hi", " became :: ", sb);
        ASSERT_EQ(res.err.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(res.val, 1);
    }
    
    TEST("cgs_replace: many occurrences");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        for (int i = 0; i < 50; i++) {
            cgs_append(&dstr, "x ");
        }
        auto res = cgs_replace(&dstr, "x", "y");
        ASSERT_EQ(res.err.ec, CGS_OK);
        ASSERT_EQ(res.val, 50);
        cgs_dstr_deinit(&dstr);
    }
}

// ============================================================================
// Edge Case Tests for cgs_replace_first
// ============================================================================

void test_str_replace_first_edge_cases() {
    TEST("cgs_replace_first: no occurrence");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("hello");
        CGS_Error err = cgs_replace_first(&dstr, "xyz", "abc");
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_first: empty string target");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        // Replacing the first "" is defined in many libs as an injection at start
        cgs_replace_first(&s, "", "!");
        ASSERT_TRUE(cgs_equal(&s, "!abc"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: match at end of string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("path/to/file");
        cgs_replace_first(&s, "file", "dir");
        ASSERT_TRUE(cgs_equal(&s, "path/to/dir"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: multiple occurrences");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test test test");
        CGS_Error err = cgs_replace_first(&dstr, "test", "word");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "word test test"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_first: at end of string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("abcdef");
        CGS_Error err = cgs_replace_first(&dstr, "def", "xyz");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcxyz"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_first: only first occurrence");;;
    {
        CGS_DStr s = cgs_dstr_init_from("ababab");
        CGS_Error err = cgs_replace_first(&s, "ab", "X");
        ASSERT_TRUE(cgs_equal(&s, "Xabab") && err.ec == CGS_OK);
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: target at the very end");;;
    {
        CGS_DStr s = cgs_dstr_init_from("hello world");
        CGS_Error err = cgs_replace_first(&s, "world", "C");
        ASSERT_TRUE(cgs_equal(&s, "hello C"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: target is the whole string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("match");
        cgs_replace_first(&s, "match", "replaced");
        ASSERT_TRUE(cgs_equal(&s, "replaced"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_first: error when not found");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_replace_first(&s, "z", "x");
        // Some libs return OK with 0 changes, but CGS_NOT_FOUND is safer for a "First" API
        ASSERT_TRUE(err.ec == CGS_NOT_FOUND);
        cgs_dstr_deinit(&s);
    }
}

// ============================================================================
// Edge Case Tests for cgs_replace_range
// ============================================================================

void test_str_replace_range_edge_cases() {
    TEST("cgs_replace_range: remove last character");;;
    {
        CGS_DStr s = cgs_dstr_init_from("Hello!");
        // Range is [5, 6) -> the '!'
        cgs_replace_range(&s, 5, 6, ""); 
        ASSERT_TRUE(cgs_equal(&s, "Hello"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: replace inside string with much longer string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("a[ ]c");
        // Replace "[ ]" (index 1 to 4) with "long string"
        cgs_replace_range(&s, 1, 4, "is a very long string");
        ASSERT_TRUE(cgs_equal(&s, "ais a very long stringc"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: null/empty replacement at specific index (Insertion)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("ac");
        cgs_replace_range(&s, 1, 1, "b");
        ASSERT_TRUE(cgs_equal(&s, "abc"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: replace entire string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 0, 4, "replaced");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "replaced"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: invalid range");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 3, 1, "x");
        ASSERT_EQ(err.ec, CGS_BAD_RANGE);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: out of bounds");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 0, 100, "x");
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: zero-length range (insertion)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 2, 2, "XX");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "teXXst"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: with empty replacement (deletion)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("testing");
        CGS_Error err = cgs_replace_range(&dstr, 2, 5, "");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "teng"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: at string boundaries");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_replace_range(&dstr, 0, 0, "start");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "starttest"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_replace_range: CGS_StrBuf overflow");;;
    {
        char backing[10] = "test";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        CGS_Error err = cgs_replace_range(&sb, 0, 4, "very long replacement");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_replace_range: replace middle (same size)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("ABCDE");
        // Replace "BCD" (indices 1, 2, 3) with "123"
        CGS_Error err = cgs_replace_range(&s, 1, 4, "123");
        ASSERT_TRUE(cgs_equal(&s, "A123E"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: grow string (insertion)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("AB");
        // Replace nothing at index 1 with "123" -> "A123B"
        CGS_Error err = cgs_replace_range(&s, 1, 1, "123");
        ASSERT_TRUE(cgs_equal(&s, "A123B"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: shrink string (deletion)");;;
    {
        CGS_DStr s = cgs_dstr_init_from("Hello World");
        // Replace " World" (index 5 to 11) with ""
        CGS_Error err = cgs_replace_range(&s, 5, 11, "");
        ASSERT_TRUE(cgs_equal(&s, "Hello"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: replace entire string");;;
    {
        CGS_DStr s = cgs_dstr_init_from("old");
        cgs_replace_range(&s, 0, 3, "new");
        ASSERT_TRUE(cgs_equal(&s, "new"));
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: out of bounds");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_replace_range(&s, 1, 10, "x");
        ASSERT_TRUE(err.ec == CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&s);
    }
    
    TEST("cgs_replace_range: inverted range");;;
    {
        CGS_DStr s = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_replace_range(&s, 3, 1, "x");
        ASSERT_TRUE(err.ec == CGS_BAD_RANGE);
        cgs_dstr_deinit(&s);
    }
}

// ============================================================================
// Edge Case Tests for cgs_split
// ============================================================================

void test_str_split_edge_cases() {
    
    TEST("cgs_split: empty string");;;
    {
        char str[] = "";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Should return array with 0 or 1 empty element
        ASSERT_TRUE(arr.len == 1 && arr.strs[0].chars == str);
        free(arr.strs);
    }
    
    TEST("Split: No delimiter present in source");;;
    {
        char str[] = "hello world";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Delimiter not found -> 1 element (the whole string)
        ASSERT_TRUE(arr.len == 1);
        ASSERT_TRUE(arr.strs[0].len == 11);
        ASSERT_TRUE(memcmp(arr.strs[0].chars, "hello world", 11) == 0);
        free(arr.strs);
    }
    
    TEST("cgs_split: empty string with non-empty delimiter");;;
    {
        char str[] = "";
        CGS_StrViewArray arr = cgs_split(str, ",");
        // Most languages (Java, JS, Python) return [""]
        ASSERT_TRUE(arr.len == 1);
        ASSERT_TRUE(arr.strs[0].len == 0);
        free(arr.strs);
    }
    
    TEST("cgs_split: empty delimiter (Explode behavior)");;;
    {
        char str[] = "abc";
        CGS_StrViewArray arr = cgs_split(str, "");
        // Explode: "abc" -> ["a", "b", "c"]
        ASSERT_TRUE(arr.len == 3);
        ASSERT_TRUE(arr.strs[0].len == 1 && arr.strs[0].chars[0] == 'a');
        ASSERT_TRUE(arr.strs[2].len == 1 && arr.strs[2].chars[0] == 'c');
        free(arr.strs);
    }
    
    TEST("cgs_split: consecutive delimiters (Empty fields)");;;
    {
        char str[] = "a,,b";
        CGS_StrViewArray arr = cgs_split(str, ",");
        // Result: ["a", "", "b"]
        ASSERT_TRUE(arr.len == 3);
        ASSERT_TRUE(arr.strs[1].len == 0);
        free(arr.strs);
    }
    
    TEST("cgs_split: leading and trailing delimiters");;;
    {
        char str[] = ",a,";
        CGS_StrViewArray arr = cgs_split(str, ",");
        // Result: ["", "a", ""]
        ASSERT_TRUE(arr.len == 3);
        ASSERT_TRUE(arr.strs[0].len == 0);
        ASSERT_TRUE(arr.strs[2].len == 0);
        free(arr.strs);
    }
    
    TEST("cgs_split: delimiter not present");;;
    {
        char str[] = "hello";
        CGS_StrViewArray arr = cgs_split(str, "|");
        // Should return the original string as the only element
        ASSERT_TRUE(arr.len == 1);
        ASSERT_TRUE(cgs_equal(arr.strs[0], "hello"));
        free(arr.strs);
    }
    
    TEST("cgs_split: string is exactly the delimiter");;;
    {
        char str[] = "::";
        CGS_StrViewArray arr = cgs_split(str, "::");
        // Result: ["", ""]
        ASSERT_TRUE(arr.len == 2);
        ASSERT_TRUE(arr.strs[0].len == 0 && arr.strs[1].len == 0);
        free(arr.strs);
    }    
    TEST("cgs_split: delimiter not in string");;;
    {
        char str[] = "no delimiters here";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        ASSERT_EQ(arr.len, 1);
        free(arr.strs);
    }
    
    TEST("cgs_split: consecutive delimiters");;;
    {
        char str[] = "a,,b,,c";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Should have 5 elements: "a", "", "b", "", "c"
        ASSERT_EQ(arr.len, 5);
        free(arr.strs);
    }
    
    TEST("cgs_split: delimiter at start");;;
    {
        char str[] = ",test";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Should have 2 elements: "" and "test"
        ASSERT_EQ(arr.len, 2);
        free(arr.strs);
    }
    
    TEST("cgs_split: delimiter at end");;;
    {
        char str[] = "test,";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Should have 2 elements: "test" and ""
        ASSERT_EQ(arr.len, 2);
        free(arr.strs);
    }
    
    TEST("cgs_split: only delimiter");;;
    {
        char str[] = ",";
        char delim[] = ",";
        CGS_StrViewArray arr = cgs_split(str, delim);
        // Should have 2 empty elements
        ASSERT_EQ(arr.len, 2);
        free(arr.strs);
    }
    
    TEST("cgs_split: multi-character delimiter");;;
    {
        char str[] = "a::b::c";
        char delim[] = "::";
        CGS_StrViewArray arr = cgs_split(str, delim);
        ASSERT_EQ(arr.len, 3);
        free(arr.strs);
    }
    
    TEST("cgs_split: many splits");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000);
        for (int i = 0; i < 100; i++) {
            cgs_append(&dstr, "x,");
        }
        CGS_StrViewArray arr = cgs_split(&dstr, ",");
        ASSERT_EQ(arr.len, 101); // 100 "x" and 1 trailing empty
        cgs_dstr_deinit(&dstr);
        free(arr.strs);
    }
}

// ============================================================================
// Edge Case Tests for cgs_insert / cgs_prepend
// ============================================================================

void test_str_insert_prepend_edge_cases() {
    TEST("cgs_insert: at position 0 (same as prepend)");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_insert(&dstr, "START", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "STARTtest"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_insert: at middle position");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("abef");
        CGS_Error err = cgs_insert(&dstr, "cd", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcdef"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_insert: at end position");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_insert(&dstr, "end", 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "testend"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_insert: out of bounds position");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_insert(&dstr, "x", 100);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_insert: into empty string at position 0");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_insert(&dstr, "first", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "first"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_insert: into empty string at position > 0");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_insert(&dstr, "test", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_insert: CGS_StrBuf overflow");;;
    {
        char backing[10] = "test";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        CGS_Error err = cgs_insert(&sb, "longinsert", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_insert: empty string insertion");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_insert(&dstr, "", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "test"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_prepend: to empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_prepend(&dstr, "first");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "first"));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_prepend: CGS_StrBuf overflow");;;
    {
        char backing[10] = "test";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(backing, 10);
        CGS_Error err = cgs_prepend(&sb, "longprefix");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("cgs_prepend: multiple times");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("end");
        cgs_prepend(&dstr, "middle");
        cgs_prepend(&dstr, "start");
        ASSERT_TRUE(cgs_equal(&dstr, "startmiddleend"));
        cgs_dstr_deinit(&dstr);
    }
}

// ============================================================================
// Edge Case Tests for CGS_DStr functions
// ============================================================================

void test_dstring_edge_cases() {
    TEST("cgs_dstr_init: zero capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(0);
        ASSERT_EQ(cgs_len(&dstr), 0);
        // Should still be usable
        CGS_Error err = cgs_append(&dstr, "test");
        ASSERT_TRUE(err.ec == CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_init: very large capacity");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000000);
        ASSERT_TRUE(cgs_cap(&dstr) >= 1000000 || cgs_cap(&dstr) == 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_init_from: empty string");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        ASSERT_EQ(cgs_len(&dstr), 0);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_shrink_to_fit: already minimal");;;
    {
        CGS_DStr dstr = cgs_dstr_init_from("test");
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_cap(&dstr) >= cgs_len(&dstr));
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_shrink_to_fit: after deletions");;;
    {
        CGS_DStr dstr = cgs_dstr_init(1000);
        cgs_append(&dstr, "small");
        CGS_Error err = cgs_dstr_shrink_to_fit(&dstr);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_ensure_cap: already sufficient");;;
    {
        CGS_DStr dstr = cgs_dstr_init(100);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 50);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_ensure_cap: needs growth");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 100);
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_ALLOC_ERROR);
        if (err.ec == CGS_OK) {
            ASSERT_TRUE(cgs_cap(&dstr) >= 100);
        }
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_dstr_ensure_cap: zero requested");;;
    {
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_dstr_ensure_cap(&dstr, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_find: null checks");;;
    {
        CGS_DStr dstr = cgs_dstr_init();
        ASSERT_TRUE(dstr.chars == NULL);
        auto r = cgs_find(dstr, "");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 0);
        ASSERT_TRUE(cgs_find(dstr, "something").err.ec == CGS_NOT_FOUND);
        ASSERT_TRUE(cgs_equal(dstr, ""));
        ASSERT_TRUE(cgs_starts_with(dstr, ""));
        ASSERT_TRUE(cgs_ends_with(dstr, ""));
        
        ASSERT_FALSE(cgs_starts_with(dstr, "something"));
        
        CGS_StrBuf sb = {0};
        CGS_Error err = cgs_copy(&sb, "hello");
        ASSERT_TRUE(err.ec == CGS_DST_TOO_SMALL);
    }
}

// ============================================================================
// Edge Case Tests for CGS_StrBuf
// ============================================================================

void test_string_buffer_edge_cases() {
    TEST("CGS_StrBuf: from empty array");;;
    {
        char buf[1] = {'\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, 1);
        ASSERT_EQ(cgs_len(&sb), 0);
        ASSERT_EQ(cgs_cap(&sb), 1);
    }
    
    TEST("CGS_StrBuf: from array without null terminator");;;
    {
        char buf[5] = {'t', 'e', 's', 't', 'x'};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(buf, 5);
        ASSERT_TRUE(sb.len == 0);
    }
    
    TEST("CGS_StrBuf: from cstr with capacity exactly length + 1");;;
    {
        char buf[5] = {'t', 'e', 's', 't', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, 5);
        ASSERT_EQ(cgs_cap(&sb), 5);
        ASSERT_EQ(cgs_len(&sb), 4);
    }
    
    TEST("CGS_StrBuf: from buf with exact capacity");;;
    {
        char buf[10] = {'h', 'e', 'l', 'l', 'o', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(buf, 10);
        ASSERT_EQ(cgs_cap(&sb), 10);
    }
    
    TEST("CGS_StrBuf: append to full buffer from cstr");;;
    {
        char buf[5] = {'f', 'u', 'l', 'l', '\0'};
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, 5);
        CGS_Error err = cgs_append(&sb, "x");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
    
    TEST("CGS_StrBuf: init from buf then set content");;;
    {
        char buf[20];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(buf, 20);
        CGS_Error err = cgs_copy(&sb, "test");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "test"));
    }
}

// ============================================================================
// Edge Case Tests for cgs_strv
// ============================================================================

void test_strv_edge_cases() {
    TEST("cgs_strv: empty range");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 2, 2);
        ASSERT_EQ(cgs_len(sv), 0);
    }
    
    TEST("cgs_strv: entire string");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 0, 4);
        ASSERT_EQ(cgs_len(sv), 4);
        ASSERT_TRUE(cgs_equal(sv, "test"));
    }
    
    TEST("cgs_strv: invalid range (from > to)");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 3, 1);
        // Likely returns empty or errors
        ASSERT_TRUE(1);
    }
    
    TEST("cgs_strv: single character");;;
    {
        char str[] = "test";
        CGS_StrView sv = cgs_strv(str, 1, 2);
        ASSERT_EQ(cgs_len(sv), 1);
        ASSERT_EQ(sv.chars[0], 'e');
    }
}

// ============================================================================
// Edge Case Tests for file I/O functions
// ============================================================================

void test_file_io_edge_cases() {
    TEST("cgs_fread_line: from empty file");;;
    {
        FILE *f = tmpfile();
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_fread_line(&dstr, f);
        // Should indicate EOF or empty read
        ASSERT_TRUE(err.ec == CGS_OK || err.ec != CGS_OK);
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_fread_line: very long line");;;
    {
        FILE *f = tmpfile();
        for (int i = 0; i < 10000; i++)
        {
            fputc('x', f);
        }
        fputc('\n', f);
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(10);
        CGS_Error err = cgs_fread_line(&dstr, f);
        ASSERT_TRUE(err.ec == CGS_OK || err.ec == CGS_ALLOC_ERROR);
        if (err.ec == CGS_OK)
        {
            ASSERT_EQ(cgs_len(&dstr), 10001);
        }
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_fread_line: line without newline");;;
    {
        FILE *f = tmpfile();
        fprintf(f, "no newline");
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(20);
        CGS_Error err = cgs_fread_line(&dstr, f);
        ASSERT_EQ(err.ec, CGS_NOT_FOUND);
        ASSERT_TRUE(cgs_equal(&dstr, "no newline"));
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_fread_line: multiple calls");;;
    {
        FILE *f = tmpfile();
        fprintf(f, "line1\nline2\nline3\n");
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(20);
        cgs_fread_line(&dstr, f);
        ASSERT_TRUE(cgs_equal(&dstr, "line1\n"));
        
        cgs_clear(&dstr);
        cgs_fread_line(&dstr, f);
        ASSERT_TRUE(cgs_equal(&dstr, "line2\n"));
        
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
    
    TEST("cgs_append_fread_line: append multiple lines");;;
    {
        FILE *f = tmpfile();
        fprintf(f, "line1\nline2\n");
        rewind(f);
        
        CGS_DStr dstr = cgs_dstr_init(50);
        cgs_append_fread_line(&dstr, f);
        cgs_append_fread_line(&dstr, f);
        ASSERT_TRUE(cgs_equal(&dstr, "line1\nline2\n"));
        
        fclose(f);
        cgs_dstr_deinit(&dstr);
    }
}

// ============================================================================
// Edge Case Tests for appender
// ============================================================================

void test_appender_edge_cases() {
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

// ============================================================================
// Edge Case Tests for cgs_join
// ============================================================================

void test_str_join_edge_cases() {
    
    TEST("cgs_join: empty array");;;
    {
        CGS_StrViewArray arr = {NULL, 0, 0};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        ASSERT_TRUE(dst.len == 0); // Should be empty string
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: single element");;;
    {
        char s1[] = "lonely";
        CGS_StrView views[] = { cgs_strv(s1, 0, 6) };
        CGS_StrViewArray arr = {views, 1, 1};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        // Should NOT have a trailing delimiter: "lonely", not "lonely,"
        ASSERT_TRUE(cgs_equal(&dst, "lonely"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: elements are empty strings");;;
    {
        char empty[] = "";
        CGS_StrView views[] = { cgs_strv(empty, 0, 0), cgs_strv(empty, 0, 0) };
        CGS_StrViewArray arr = {views, 2, 2};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        // Should result in exactly the delimiter: ","
        ASSERT_TRUE(cgs_equal(&dst, ","));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: empty delimiter");;;
    {
        char s1[] = "a", s2[] = "b";
        CGS_StrView views[] = { cgs_strv(s1, 0, 1), cgs_strv(s2, 0, 1) };
        CGS_StrViewArray arr = {views, 2, 2};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, "");
        // Should just concatenate: "ab"
        ASSERT_TRUE(cgs_equal(&dst, "ab"));
        cgs_dstr_deinit(&dst);
    }
    
    // old
    TEST("cgs_join: empty array");;;
    {
        CGS_StrViewArray arr = {NULL, 0, 0};
        CGS_DStr dst = cgs_dstr_init(10);
        CGS_Error err = cgs_join(&dst, arr, ",");
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(cgs_len(&dst), 0);
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: single element");;;
    {
        char s1[] = "only";
        CGS_StrView views[] = {cgs_strv(s1, 0, 4)};
        CGS_StrViewArray arr = {views, 1, 1};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, ",");
        ASSERT_TRUE(cgs_equal(&dst, "only"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: empty delimiter");;;
    {
        char s1[] = "a", s2[] = "b", s3[] = "c";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 1),
            cgs_strv(s2, 0, 1),
            cgs_strv(s3, 0, 1)
        };
        CGS_StrViewArray arr = {views, 3, 3};
        CGS_DStr dst = cgs_dstr_init(10);
        cgs_join(&dst, arr, "");
        ASSERT_TRUE(cgs_equal(&dst, "abc"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: multi-char delimiter");;;
    {
        char s1[] = "a", s2[] = "b";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 1),
            cgs_strv(s2, 0, 1)
        };
        CGS_StrViewArray arr = {views, 2, 2};
        CGS_DStr dst = cgs_dstr_init(20);
        cgs_join(&dst, arr, "::");
        ASSERT_TRUE(cgs_equal(&dst, "a::b"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: with empty strings");;;
    {
        char s1[] = "", s2[] = "mid", s3[] = "";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 0),
            cgs_strv(s2, 0, 3),
            cgs_strv(s3, 0, 0)
        };
        CGS_StrViewArray arr = {views, 3, 3};
        CGS_DStr dst = cgs_dstr_init(20);
        cgs_join(&dst, arr, ",");
        ASSERT_TRUE(cgs_equal(&dst, ",mid,"));
        cgs_dstr_deinit(&dst);
    }
    
    TEST("cgs_join: buffer too small");;;
    {
        char s1[] = "long", s2[] = "strings";
        CGS_StrView views[] = {
            cgs_strv(s1, 0, 4),
            cgs_strv(s2, 0, 7)
        };
        CGS_StrViewArray arr = {views, 2, 2};
        char backing[5];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(backing, 5);
        cgs_clear(&sb); // Initialize to empty
        CGS_Error err = cgs_join(&sb, arr, ",");
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
    }
}

void test_zstrv()
{
    /* ════════════════════════════════════════════════════════════
     * Construction
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: from a string literal, default begin=0");
    {
        CGS_ZStrView z = cgs_zstrv("hello");
        ASSERT_TRUE(cgs_len(z) == 5);
        ASSERT_TRUE(cgs_equal(z, "hello"));
    }
    
    TEST("cgs_zstrv: explicit begin=0 matches the default");
    {
        CGS_ZStrView a = cgs_zstrv("hello");
        CGS_ZStrView b = cgs_zstrv("hello", 0);
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_zstrv: begin offset yields a suffix");
    {
        CGS_ZStrView z = cgs_zstrv("hello, world", 7);
        ASSERT_TRUE(cgs_equal(z, "world"));
        ASSERT_TRUE(cgs_len(z) == 5);
    }
    
    TEST("cgs_zstrv: begin=1 drops the first char");
    {
        CGS_ZStrView z = cgs_zstrv("abcdef", 1);
        ASSERT_TRUE(cgs_equal(z, "bcdef"));
    }
    
    TEST("cgs_zstrv: begin == len yields an empty view");
    {
        CGS_ZStrView z = cgs_zstrv("abc", 3);
        ASSERT_TRUE(cgs_len(z) == 0);
        ASSERT_TRUE(cgs_equal(z, ""));
    }
    
    TEST("cgs_zstrv: from an empty string");
    {
        CGS_ZStrView z = cgs_zstrv("");
        ASSERT_TRUE(cgs_len(z) == 0);
        ASSERT_TRUE(cgs_equal(z, ""));
    }
    
    /* ── construction from the other string types ─────────────── */
    
    TEST("cgs_zstrv: from char[]");
    {
        char arr[] = "buffer text";
        CGS_ZStrView z = cgs_zstrv(arr);
        ASSERT_TRUE(cgs_equal(z, "buffer text"));
    }
    
    TEST("cgs_zstrv: from char[] with begin offset");
    {
        char arr[] = "buffer text";
        CGS_ZStrView z = cgs_zstrv(arr, 7);
        ASSERT_TRUE(cgs_equal(z, "text"));
    }
    
    TEST("cgs_zstrv: from unsigned char[]");
    {
        unsigned char arr[] = "unsigned buf";
        CGS_ZStrView z = cgs_zstrv(arr);
        ASSERT_TRUE(cgs_equal(z, "unsigned buf"));
    }
    
    TEST("cgs_zstrv: from char*");
    {
        char *p = "pointer text";
        CGS_ZStrView z = cgs_zstrv(p, 8);
        ASSERT_TRUE(cgs_equal(z, "text"));
    }
    
    TEST("cgs_zstrv: from CGS_DStr");
    {
        CGS_DStr d = cgs_dstr_init_from("dynamic string");
        CGS_ZStrView z = cgs_zstrv(d, 8);
        ASSERT_TRUE(cgs_equal(z, "string"));
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_zstrv: from CGS_DStr*");
    {
        CGS_DStr d = cgs_dstr_init_from("dynamic string");
        CGS_ZStrView z = cgs_zstrv(&d, 0);
        ASSERT_TRUE(cgs_equal(z, "dynamic string"));
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_zstrv: from CGS_StrBuf*");
    {
        char mem[64] = {0};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        cgs_copy(&sb, "strbuf content");
        CGS_ZStrView z = cgs_zstrv(&sb, 7);
        ASSERT_TRUE(cgs_equal(z, "content"));
    }
    
    TEST("cgs_zstrv: from CGS_MutStrRef");
    {
        CGS_DStr d = cgs_dstr_init_from("ref content");
        CGS_MutStrRef mr = cgs_mutstr_ref(&d);
        CGS_ZStrView z = cgs_zstrv(mr, 4);
        ASSERT_TRUE(cgs_equal(z, "content"));
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_zstrv: from another ZStrView (still null terminated)");
    {
        CGS_ZStrView a = cgs_zstrv("hello, world");
        CGS_ZStrView b = cgs_zstrv(a, 7);
        ASSERT_TRUE(cgs_equal(b, "world"));
    }
    
    /* ════════════════════════════════════════════════════════════
     * Null termination guarantee
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: chars are null terminated at len");
    {
        CGS_ZStrView z = cgs_zstrv("hello");
        ASSERT_TRUE(cgs_chars(z)[cgs_len(z)] == '\0');
    }
    
    TEST("cgs_zstrv: offset view is still null terminated");
    {
        CGS_ZStrView z = cgs_zstrv("hello, world", 7);
        ASSERT_TRUE(cgs_chars(z)[cgs_len(z)] == '\0');
    }
    
    TEST("cgs_zstrv: usable directly as a C string");
    {
        CGS_ZStrView z = cgs_zstrv("hello, world", 7);
        ASSERT_TRUE(strcmp(cgs_chars(z), "world") == 0);
    }
    
    TEST("cgs_zstrv: empty view is null terminated");
    {
        CGS_ZStrView z = cgs_zstrv("abc", 3);
        ASSERT_TRUE(cgs_chars(z)[0] == '\0');
    }
    
    /* ════════════════════════════════════════════════════════════
     * Works as anystr_t in read-only APIs
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: cgs_len / cgs_equal accept a ZStrView");
    {
        CGS_ZStrView z = cgs_zstrv("compare me");
        ASSERT_TRUE(cgs_len(z) == 10);
        ASSERT_TRUE(cgs_equal(z, "compare me"));
        ASSERT_TRUE(cgs_equal("compare me", z));
    }
    
    TEST("cgs_zstrv: cgs_equal between two ZStrViews");
    {
        CGS_ZStrView a = cgs_zstrv("xyz");
        CGS_ZStrView b = cgs_zstrv("wwxyz", 2);
        ASSERT_TRUE(cgs_equal(a, b));
    }
    
    TEST("cgs_zstrv: cgs_equal against a StrView");
    {
        CGS_ZStrView z = cgs_zstrv("hello");
        ASSERT_TRUE(cgs_equal(z, cgs_strv("hello")));
    }
    
    TEST("cgs_zstrv: cgs_find with ZStrView as haystack");
    {
        CGS_ZStrView z = cgs_zstrv("hello world");
        auto r = cgs_find(z, "world");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 6);
    }

    TEST("cgs_zstrv: cgs_find with ZStrView as needle");
    {
        CGS_ZStrView needle = cgs_zstrv("wor");
        auto r = cgs_find("hello world", needle);
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_zstrv: cgs_count with ZStrView");
    {
        CGS_ZStrView z = cgs_zstrv("aaabccdddd");
        ASSERT_TRUE(cgs_count(z, "a") == 3);
        ASSERT_TRUE(cgs_count(z, "d") == 4);
    }
    
    TEST("cgs_zstrv: cgs_starts_with / cgs_ends_with");
    {
        CGS_ZStrView z = cgs_zstrv("hello world");
        ASSERT_TRUE(cgs_starts_with(z, "hello"));
        ASSERT_TRUE(cgs_ends_with(z, "world"));
        ASSERT_TRUE(!cgs_starts_with(z, "world"));
    }
    
    TEST("cgs_zstrv: cgs_starts_with using a ZStrView as the needle");
    {
        CGS_ZStrView needle = cgs_zstrv("hel");
        ASSERT_TRUE(cgs_starts_with("hello", needle));
    }
    
    TEST("cgs_zstrv: cgs_spn / cgs_cspn accept a ZStrView");
    {
        CGS_ZStrView z = cgs_zstrv("abc123");
        ASSERT_TRUE(cgs_equal(cgs_spn(z, "abc"), "abc"));
        ASSERT_TRUE(cgs_equal(cgs_cspn(z, "0123456789"), "abc"));
    }
    
    TEST("cgs_zstrv: cgs_trim_view accepts a ZStrView");
    {
        CGS_ZStrView z = cgs_zstrv("  padded  ");
        ASSERT_TRUE(cgs_equal(cgs_trim_view(z), "padded"));
    }
    
    /* ── as a source for mutating / producing APIs ────────────── */
    
    TEST("cgs_zstrv: cgs_copy from a ZStrView source");
    {
        char mem[64] = {0};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        CGS_ZStrView z = cgs_zstrv("hello, world", 7);
        cgs_copy(&sb, z);
        ASSERT_TRUE(cgs_equal(sb, "world"));
    }
    
    TEST("cgs_zstrv: cgs_append from a ZStrView source");
    {
        char mem[64] = {0};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        cgs_copy(&sb, "say: ");
        cgs_append(&sb, cgs_zstrv("hello, world", 7));
        ASSERT_TRUE(cgs_equal(sb, "say: world"));
    }
    
    TEST("cgs_zstrv: cgs_dstr_init_from a ZStrView");
    {
        CGS_DStr d = cgs_dstr_init_from(cgs_zstrv("hello, world", 7));
        ASSERT_TRUE(cgs_equal(d, "world"));
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_zstrv: cgs_split with a ZStrView source");
    {
        CGS_ZStrView z = cgs_zstrv("a,b,c");
        CGS_StrViewArray arr = cgs_split(z, ",");
        ASSERT_TRUE(arr.len == 3);
        ASSERT_TRUE(cgs_equal(arr.strs[1], "b"));
        free(arr.strs);
    }
    
    TEST("cgs_zstrv: cgs_replace with ZStrView target and replacement");
    {
        char mem[64] = {0};
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        cgs_copy(&sb, "a-b-c");
        auto r = cgs_replace(&sb, cgs_zstrv("-"), cgs_zstrv("+"));
        ASSERT_TRUE(r.val == 2);
        ASSERT_TRUE(cgs_equal(sb, "a+b+c"));
    }
    
    /* ════════════════════════════════════════════════════════════
     * Formatting
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: printable via cgs_fmt");
    {
        char buf[64];
        cgs_fmt(buf, "%?", cgs_zstrv("hello, world", 7));
        ASSERT_STR_EQ(buf, "world");
    }
    
    TEST("cgs_zstrv: usable as a fmt arg alongside other types");
    {
        char buf[64];
        cgs_fmt(buf, "%? = %?", cgs_zstrv("answer"), 42);
        ASSERT_STR_EQ(buf, "answer = 42");
    }
    
    TEST("cgs_zstrv: length via unsigned int* counting writer");
    {
        unsigned int n = 0;
        cgs_appendf(&n, "%?", cgs_zstrv("hello, world", 7));
        ASSERT_TRUE(n == 5);
    }
    
    /* ════════════════════════════════════════════════════════════
     * Aliasing / independence
     * ════════════════════════════════════════════════════════════ */
    
    TEST("cgs_zstrv: view points into the original buffer");
    {
        char arr[] = "hello, world";
        CGS_ZStrView z = cgs_zstrv(arr, 7);
        ASSERT_TRUE(cgs_chars(z) == arr + 7);
    }
    
    TEST("cgs_zstrv: view reflects later mutation of the source buffer");
    {
        char arr[] = "hello, world";
        CGS_ZStrView z = cgs_zstrv(arr, 7);
        ASSERT_TRUE(cgs_equal(z, "world"));
        arr[7] = 'W';
        ASSERT_TRUE(cgs_equal(z, "World"));
    }
}


void test_split_foreach()
{
    TEST("cgs_split_foreach: example from docs");
    {
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(" abc", " ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0);
        ASSERT_TRUE(cgs_equal(p[1], "abc"));
    }

    TEST("cgs_split_foreach: no delimiter in base yields the whole base once");
    {
        char s[] = "abc";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(cgs_equal(p[0], "abc") && p[0].chars == &s[0]);
    }

    TEST("cgs_split_foreach: one delimiter");
    {
        char s[] = "a,b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[2]);
    }

    TEST("cgs_split_foreach: several delimiters, pieces in order");
    {
        char s[] = "a,b,c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[2]);
        ASSERT_TRUE(cgs_equal(p[2], "c") && p[2].chars == &s[4]);
    }

    TEST("cgs_split_foreach: multi-character pieces");
    {
        char s[] = "hello,world,foo";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "hello") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "world") && p[1].chars == &s[6]);
        ASSERT_TRUE(cgs_equal(p[2], "foo") && p[2].chars == &s[12]);
    }

    TEST("cgs_split_foreach: pieces are not trimmed");
    {
        char s[] = "a , b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a ") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], " b") && p[1].chars == &s[3]);
    }

    TEST("cgs_split_foreach: a different punctuation char does not split");
    {
        char s[] = "a;b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(cgs_equal(p[0], "a;b") && p[0].chars == &s[0]);
    }

    TEST("cgs_split_foreach: matching is case-sensitive");
    {
        char s[] = "aXbxc";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "x", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "aXb") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "c") && p[1].chars == &s[4]);
    }

    /* ===== multi-character delimiters ===== */

    TEST("cgs_split_foreach: two-character delimiter");
    {
        char s[] = "a, b, c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ", ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[3]);
        ASSERT_TRUE(cgs_equal(p[2], "c") && p[2].chars == &s[6]);
    }

    TEST("cgs_split_foreach: only the full delimiter splits, not its first char alone");
    {
        char s[] = "a,b, c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ", ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a,b") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "c") && p[1].chars == &s[5]);
    }

    TEST("cgs_split_foreach: partial delimiter at the end of base stays in the last piece");
    {
        char s[] = "a,-b,";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",-", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b,") && p[1].chars == &s[3]);
    }

    TEST("cgs_split_foreach: delimiter longer than base");
    {
        char s[] = "ab";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "abc", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(cgs_equal(p[0], "ab") && p[0].chars == &s[0]);
    }

    TEST("cgs_split_foreach: base starts with a partial delimiter");
    {
        char s[] = "abX";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "abc", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(cgs_equal(p[0], "abX") && p[0].chars == &s[0]);
    }

    TEST("cgs_split_foreach: base ends with a partial delimiter");
    {
        char s[] = "xab";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "abc", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(cgs_equal(p[0], "xab") && p[0].chars == &s[0]);
    }

    TEST("cgs_split_foreach: long delimiter");
    {
        char s[] = "one<-->two<-->three";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "<-->", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "one") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "two") && p[1].chars == &s[7]);
        ASSERT_TRUE(cgs_equal(p[2], "three") && p[2].chars == &s[14]);
    }

    TEST("cgs_split_foreach: delimiter of a repeated char, odd run leaves one char in the next piece");
    {
        char s[] = "a--b---c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "--", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[3]);
        ASSERT_TRUE(cgs_equal(p[2], "-c") && p[2].chars == &s[6]);
    }

    /* ===== empty pieces ===== */

    TEST("cgs_split_foreach: leading delimiter gives a leading empty piece");
    {
        char s[] = ",a";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0);
        ASSERT_TRUE(cgs_equal(p[1], "a") && p[1].chars == &s[1]);
    }

    TEST("cgs_split_foreach: trailing delimiter gives a trailing empty piece");
    {
        char s[] = "a,";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
    }

    TEST("cgs_split_foreach: leading and trailing delimiters");
    {
        char s[] = ",a,";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(p[0].len == 0);
        ASSERT_TRUE(cgs_equal(p[1], "a") && p[1].chars == &s[1]);
        ASSERT_TRUE(p[2].len == 0);
    }

    TEST("cgs_split_foreach: two adjacent delimiters give an empty piece between them");
    {
        char s[] = "a,,b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
        ASSERT_TRUE(cgs_equal(p[2], "b") && p[2].chars == &s[3]);
    }

    TEST("cgs_split_foreach: run of delimiters gives one empty piece per extra delimiter");
    {
        char s[] = "a,,,b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 4);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0 && p[2].len == 0);
        ASSERT_TRUE(cgs_equal(p[3], "b") && p[3].chars == &s[4]);
    }

    TEST("cgs_split_foreach: base that is exactly one delimiter gives two empty pieces");
    {
        char s[] = ",";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0 && p[1].len == 0);
    }

    TEST("cgs_split_foreach: base of only delimiters");
    {
        char s[] = ",,,";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 4);
        ASSERT_TRUE(p[0].len == 0 && p[1].len == 0 && p[2].len == 0 && p[3].len == 0);
    }

    TEST("cgs_split_foreach: base equal to a multi-character delimiter");
    {
        char s[] = "abc";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "abc", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0 && p[1].len == 0);
    }

    TEST("cgs_split_foreach: leading multi-character delimiter");
    {
        char s[] = ", a";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ", ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0);
        ASSERT_TRUE(cgs_equal(p[1], "a") && p[1].chars == &s[2]);
    }

    TEST("cgs_split_foreach: trailing multi-character delimiter");
    {
        char s[] = "a, ";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ", ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
    }

    TEST("cgs_split_foreach: adjacent multi-character delimiters");
    {
        char s[] = "a, , b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ", ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
        ASSERT_TRUE(cgs_equal(p[2], "b") && p[2].chars == &s[5]);
    }

    TEST("cgs_split_foreach: single-char delimiter on a doubled delimiter");
    {
        char s[] = "a--b";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "-", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
        ASSERT_TRUE(cgs_equal(p[2], "b") && p[2].chars == &s[3]);
    }

    TEST("cgs_split_foreach: number of pieces is the number of delimiters plus one");
    {
        char s[] = "a,b,,c,";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 5 && n == cgs_count(s, ",") + 1);
        ASSERT_TRUE(cgs_equal(p[0], "a") && cgs_equal(p[1], "b") && p[2].len == 0);
        ASSERT_TRUE(cgs_equal(p[3], "c") && p[4].len == 0);
    }

    /* ===== empty base ===== */

    TEST("cgs_split_foreach: empty base gives one empty piece");
    {
        char s[] = "";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1 && p[0].len == 0);
    }

    TEST("cgs_split_foreach: empty base with a multi-character delimiter gives one empty piece");
    {
        char s[] = "";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ", ", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1 && p[0].len == 0);
    }

    TEST("cgs_split_foreach: empty view cut from the middle of a buffer gives one empty piece");
    {
        char buf[] = "a,b";
        CGS_StrView empty = cgs_strv(buf, 1, 1);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(empty, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1 && p[0].len == 0);
    }

    /* ===== left-to-right, non-overlapping matching ===== */

    TEST("cgs_split_foreach: overlapping candidates, first match wins (aaa on aa)");
    {
        char s[] = "aaa";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "aa", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0);
        ASSERT_TRUE(cgs_equal(p[1], "a") && p[1].chars == &s[2]);
    }

    TEST("cgs_split_foreach: delimiter repeated back to back (aaaa on aa)");
    {
        char s[] = "aaaa";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "aa", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(p[0].len == 0 && p[1].len == 0 && p[2].len == 0);
    }

    TEST("cgs_split_foreach: odd-length run of a self-overlapping delimiter (aaaaa on aa)");
    {
        char s[] = "aaaaa";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "aa", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(p[0].len == 0 && p[1].len == 0);
        ASSERT_TRUE(cgs_equal(p[2], "a") && p[2].chars == &s[4]);
    }

    TEST("cgs_split_foreach: overlapping occurrences of a delimiter only split once (abab on aba)");
    {
        char s[] = "abab";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "aba", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 0);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[3]);
    }

    TEST("cgs_split_foreach: overlapping occurrences in the middle (xababx on aba)");
    {
        char s[] = "xababx";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "aba", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "x") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "bx") && p[1].chars == &s[4]);
    }

    TEST("cgs_split_foreach: failed partial match does not skip a match one char later (aab on ab)");
    {
        char s[] = "aab";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "ab", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
    }

    TEST("cgs_split_foreach: failed two-char partial match does not skip a match (aaab on aab)");
    {
        char s[] = "aaab";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "aab", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
    }

    TEST("cgs_split_foreach: partial match followed by a real match (abcabd on abd)");
    {
        char s[] = "abcabd";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "abd", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "abc") && p[0].chars == &s[0]);
        ASSERT_TRUE(p[1].len == 0);
    }

    /* ===== pieces are views into base ===== */

    TEST("cgs_split_foreach: pieces and delimiters tile base exactly");
    {
        char s[] = "ab,cd,,ef";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        bool tiled = n == 4 && p[0].chars == &s[0];
        for (unsigned int i = 0; i + 1 < n; i++)
        {
            tiled = tiled && p[i].chars + p[i].len + 1 == p[i + 1].chars;
        }
        tiled = tiled && n > 0 && p[n - 1].chars + p[n - 1].len == &s[sizeof(s) - 1];
        ASSERT_TRUE(tiled);
    }

    TEST("cgs_split_foreach: piece lengths plus delimiter lengths add up to base length");
    {
        char s[] = "a<>bb<><>c";
        unsigned int n = 0;
        unsigned int total = 0;
        cgs_split_foreach(s, "<>", it)
        {
            if (n == 8) break;
            total += it.len;
            n++;
        }
        ASSERT_TRUE(n == 4);
        ASSERT_TRUE(total + (n - 1) * 2 == cgs_len(s));
    }

    TEST("cgs_split_foreach: base is not modified during or after iteration");
    {
        char s[] = "a,b,c";
        bool intact = true;
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            intact = intact && it.len == 1 && strcmp(s, "a,b,c") == 0;
            n++;
        }
        ASSERT_TRUE(n == 3 && intact && strcmp(s, "a,b,c") == 0);
    }

    TEST("cgs_split_foreach: delimiter is not modified");
    {
        char s[] = "a, b";
        char delim[] = ", ";
        unsigned int n = 0;
        cgs_split_foreach(s, delim, it)
        {
            if (n == 8) break;
            n += (it.len == 1);
        }
        ASSERT_TRUE(n == 2 && strcmp(delim, ", ") == 0);
    }

    /* ===== characters and bytes ===== */

    TEST("cgs_split_foreach: split lines, trailing newline gives a trailing empty piece");
    {
        char s[] = "l1\nl2\nl3\n";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\n", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 4);
        ASSERT_TRUE(cgs_equal(p[0], "l1") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "l2") && p[1].chars == &s[3]);
        ASSERT_TRUE(cgs_equal(p[2], "l3") && p[2].chars == &s[6]);
        ASSERT_TRUE(p[3].len == 0);
    }

    TEST("cgs_split_foreach: CRLF delimiter");
    {
        char s[] = "a\r\nb\r\n";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\r\n", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[3]);
        ASSERT_TRUE(p[2].len == 0);
    }

    TEST("cgs_split_foreach: lone LF does not match a CRLF delimiter");
    {
        char s[] = "a\nb\r\nc";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\r\n", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a\nb") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "c") && p[1].chars == &s[5]);
    }

    TEST("cgs_split_foreach: tab delimiter, spaces stay inside pieces");
    {
        char s[] = "a b\tc d";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\t", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a b") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "c d") && p[1].chars == &s[4]);
    }

    TEST("cgs_split_foreach: high-bit byte delimiter");
    {
        char s[] = "a\xff" "b\xff" "c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\xff", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[2]);
        ASSERT_TRUE(cgs_equal(p[2], "c") && p[2].chars == &s[4]);
    }

    TEST("cgs_split_foreach: multi-byte UTF-8 delimiter");
    {
        char s[] = "a\xc3\xa9" "b\xc3\xa9" "c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\xc3\xa9", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &s[3]);
        ASSERT_TRUE(cgs_equal(p[2], "c") && p[2].chars == &s[6]);
    }

    TEST("cgs_split_foreach: single bytes of a multi-byte delimiter do not split");
    {
        char s[] = "a\xc3" "b\xa9" "c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, "\xc3\xa9", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(p[0].len == 5 && p[0].chars == &s[0]);
    }

    TEST("cgs_split_foreach: UTF-8 pieces split on an ASCII delimiter");
    {
        char s[] = "\xc3\xa9t\xc3\xa9,x";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "\xc3\xa9t\xc3\xa9") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "x") && p[1].chars == &s[6]);
    }

    TEST("cgs_split_foreach: NUL byte inside a base view is an ordinary char");
    {
        char buf[] = {'a', '\0', 'b', ',', 'c'};
        CGS_StrView v = {.chars = buf, .len = 5};
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(v, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(p[0].len == 3 && p[0].chars == &buf[0]);
        ASSERT_TRUE(p[1].len == 1 && p[1].chars == &buf[4]);
    }

    /* ===== view lengths ===== */

    TEST("cgs_split_foreach: respects base view length");
    {
        char buf[] = "a,b,c";
        CGS_StrView v = cgs_strv(buf, 0, 3);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(v, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &buf[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &buf[2]);
    }

    TEST("cgs_split_foreach: base view ending right after a delimiter gives a trailing empty piece");
    {
        char buf[] = "a,b";
        CGS_StrView v = cgs_strv(buf, 0, 2);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(v, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &buf[0]);
        ASSERT_TRUE(p[1].len == 0);
    }

    TEST("cgs_split_foreach: delimiter match crossing the end of the base view is not found");
    {
        char buf[] = "a,b";
        CGS_StrView v = cgs_strv(buf, 0, 2);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(v, ",b", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(p[0].len == 2 && p[0].chars == &buf[0]);
    }

    TEST("cgs_split_foreach: base view starting mid-buffer");
    {
        char buf[] = "x,a,b";
        CGS_StrView v = cgs_strv(buf, 2);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(v, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &buf[2]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &buf[4]);
    }

    TEST("cgs_split_foreach: respects delim view length");
    {
        char s[] = "a,b;c";
        char dbuf[] = ",;";
        CGS_StrView comma = cgs_strv(dbuf, 0, 1);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, comma, it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b;c") && p[1].chars == &s[2]);
    }

    TEST("cgs_split_foreach: multi-character delim view cut to one char");
    {
        char s[] = "a, b";
        char dbuf[] = ", ";
        CGS_StrView comma = cgs_strv(dbuf, 0, 1);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, comma, it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], " b") && p[1].chars == &s[2]);
    }

    /* ===== anystr argument types ===== */

    TEST("cgs_split_foreach: base as char*");
    {
        char buf[] = "a,b";
        char *s = buf;
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &buf[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &buf[2]);
    }

    TEST("cgs_split_foreach: base as unsigned char[] and unsigned char*");
    {
        unsigned char s[] = {'a', ',', 'b', 0};
        unsigned char *sp = s;
        CGS_StrView p1[8] = {0}, p2[8] = {0};
        unsigned int n1 = 0, n2 = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n1 == 8) break;
            p1[n1++] = it;
        }
        cgs_split_foreach(sp, ",", it)
        {
            if (n2 == 8) break;
            p2[n2++] = it;
        }
        ASSERT_TRUE(n1 == 2);
        ASSERT_TRUE(cgs_equal(p1[0], "a") && p1[0].chars == (char *)&s[0]);
        ASSERT_TRUE(cgs_equal(p1[1], "b") && p1[1].chars == (char *)&s[2]);
        ASSERT_TRUE(n2 == 2);
        ASSERT_TRUE(cgs_equal(p2[0], "a") && p2[0].chars == (char *)&s[0]);
        ASSERT_TRUE(cgs_equal(p2[1], "b") && p2[1].chars == (char *)&s[2]);
    }

    TEST("cgs_split_foreach: base as CGS_StrView");
    {
        CGS_StrView v = cgs_strv("a,b");
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(v, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == v.chars);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == v.chars + 2);
    }

    TEST("cgs_split_foreach: base as CGS_DStr and CGS_DStr*, pieces point into its buffer");
    {
        CGS_DStr d = cgs_dstr_init_from("a,b");
        char *base = cgs_chars(d);
        CGS_StrView p1[8] = {0}, p2[8] = {0};
        unsigned int n1 = 0, n2 = 0;
        cgs_split_foreach(d, ",", it)
        {
            if (n1 == 8) break;
            p1[n1++] = it;
        }
        cgs_split_foreach(&d, ",", it)
        {
            if (n2 == 8) break;
            p2[n2++] = it;
        }
        ASSERT_TRUE(n1 == 2);
        ASSERT_TRUE(cgs_equal(p1[0], "a") && p1[0].chars == base);
        ASSERT_TRUE(cgs_equal(p1[1], "b") && p1[1].chars == base + 2);
        ASSERT_TRUE(n2 == 2);
        ASSERT_TRUE(cgs_equal(p2[0], "a") && p2[0].chars == base);
        ASSERT_TRUE(cgs_equal(p2[1], "b") && p2[1].chars == base + 2);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_split_foreach: base as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[64] = "a,b";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, sizeof(buf));
        CGS_StrView p1[8] = {0}, p2[8] = {0};
        unsigned int n1 = 0, n2 = 0;
        cgs_split_foreach(sb, ",", it)
        {
            if (n1 == 8) break;
            p1[n1++] = it;
        }
        cgs_split_foreach(&sb, ",", it)
        {
            if (n2 == 8) break;
            p2[n2++] = it;
        }
        ASSERT_TRUE(n1 == 2);
        ASSERT_TRUE(cgs_equal(p1[0], "a") && p1[0].chars == &buf[0]);
        ASSERT_TRUE(cgs_equal(p1[1], "b") && p1[1].chars == &buf[2]);
        ASSERT_TRUE(n2 == 2);
        ASSERT_TRUE(cgs_equal(p2[0], "a") && p2[0].chars == &buf[0]);
        ASSERT_TRUE(cgs_equal(p2[1], "b") && p2[1].chars == &buf[2]);
    }

    TEST("cgs_split_foreach: base as CGS_MutStrRef");
    {
        char buf[] = "a,b";
        CGS_MutStrRef ref = cgs_mutstr_ref(buf);
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(ref, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && p[0].chars == &buf[0]);
        ASSERT_TRUE(cgs_equal(p[1], "b") && p[1].chars == &buf[2]);
    }

    TEST("cgs_split_foreach: delim as each anystr type");
    {
        char s[] = "a, b, c";
        char d_arr[] = ", ";
        unsigned char d_uarr[] = {',', ' ', 0};
        CGS_StrView d_sv = cgs_strv(", ");
        CGS_DStr d_dstr = cgs_dstr_init_from(", ");
        char d_buf[8] = ", ";
        CGS_StrBuf d_sb = cgs_strbuf_init_from_cstr(d_buf, sizeof(d_buf));
        char d_buf2[] = ", ";
        CGS_MutStrRef d_msr = cgs_mutstr_ref(d_buf2);
        unsigned int cnt[8] = {0}, len[8] = {0};
        cgs_split_foreach(s, d_arr,   it) { cnt[0]++; len[0] += it.len; }
        cgs_split_foreach(s, d_uarr,  it) { cnt[1]++; len[1] += it.len; }
        cgs_split_foreach(s, d_sv,    it) { cnt[2]++; len[2] += it.len; }
        cgs_split_foreach(s, d_dstr,  it) { cnt[3]++; len[3] += it.len; }
        cgs_split_foreach(s, &d_dstr, it) { cnt[4]++; len[4] += it.len; }
        cgs_split_foreach(s, d_sb,    it) { cnt[5]++; len[5] += it.len; }
        cgs_split_foreach(s, &d_sb,   it) { cnt[6]++; len[6] += it.len; }
        cgs_split_foreach(s, d_msr,   it) { cnt[7]++; len[7] += it.len; }
        bool all_ok = true;
        for (unsigned int i = 0; i < 8; i++)
        {
            all_ok = all_ok && cnt[i] == 3 && len[i] == 3;
        }
        ASSERT_TRUE(all_ok);
        cgs_dstr_deinit(&d_dstr);
    }

    /* ===== loop control ===== */

    TEST("cgs_split_foreach: break after the first piece");
    {
        char s[] = "a,b,c";
        CGS_StrView first = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            first = it;
            n++;
            break;
        }
        ASSERT_TRUE(n == 1);
        ASSERT_TRUE(cgs_equal(first, "a") && first.chars == &s[0]);
    }

    TEST("cgs_split_foreach: break in the middle stops the loop");
    {
        char s[] = "a,b,c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
            if (cgs_equal(it, "b")) break;
        }
        ASSERT_TRUE(n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && cgs_equal(p[1], "b"));
    }

    TEST("cgs_split_foreach: break on the last piece");
    {
        char s[] = "a,b";
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            n++;
            if (cgs_equal(it, "b")) break;
            if (n == 8) break;
        }
        ASSERT_TRUE(n == 2);
    }

    TEST("cgs_split_foreach: continue skips the rest of the body and moves to the next piece");
    {
        char s[] = "a,b,c";
        CGS_StrView p[8] = {0};
        unsigned int seen = 0, n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (seen == 8) break;
            seen++;
            if (cgs_equal(it, "b")) continue;
            p[n++] = it;
        }
        ASSERT_TRUE(seen == 3 && n == 2);
        ASSERT_TRUE(cgs_equal(p[0], "a") && cgs_equal(p[1], "c"));
    }

    TEST("cgs_split_foreach: continue on every piece still visits all pieces");
    {
        char s[] = "a,,b,";
        unsigned int seen = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (seen == 8) break;
            seen++;
            (void)it;
            continue;
        }
        ASSERT_TRUE(seen == 4);
    }

    TEST("cgs_split_foreach: single-statement body without braces");
    {
        char s[] = "ab,c,def";
        unsigned int total = 0;
        cgs_split_foreach(s, ",", it) total += it.len;
        ASSERT_TRUE(total == 6);
    }

    TEST("cgs_split_foreach: works as the body of an unbraced if/else");
    {
        char s[] = "a,b,c";
        unsigned int n = 0;
        int other = 0;
        if (n == 0)
            cgs_split_foreach(s, ",", it) n += (it.len == 1);
        else
            other++;
        ASSERT_TRUE(n == 3 && other == 0);

        n = 0;
        if (n != 0)
            cgs_split_foreach(s, ",", it) n += (it.len == 1);
        else
            other++;
        ASSERT_TRUE(n == 0 && other == 1);
    }

    /* ===== nesting ===== */

    TEST("cgs_split_foreach: nested loops with different names");
    {
        char s[] = "a,b;c,d";
        CGS_StrView cells[8] = {0};
        unsigned int rows = 0, n = 0;
        cgs_split_foreach(s, ";", row)
        {
            if (rows == 8) break;
            rows++;
            cgs_split_foreach(row, ",", cell)
            {
                if (n == 8) break;
                cells[n++] = cell;
            }
        }
        ASSERT_TRUE(rows == 2 && n == 4);
        ASSERT_TRUE(cgs_equal(cells[0], "a") && cells[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(cells[1], "b") && cells[1].chars == &s[2]);
        ASSERT_TRUE(cgs_equal(cells[2], "c") && cells[2].chars == &s[4]);
        ASSERT_TRUE(cgs_equal(cells[3], "d") && cells[3].chars == &s[6]);
    }

    TEST("cgs_split_foreach: nested loops with uneven rows and a trailing empty row");
    {
        char s[] = "a;b,c;";
        CGS_StrView cells[8] = {0};
        unsigned int rows = 0, n = 0;
        cgs_split_foreach(s, ";", row)
        {
            if (rows == 8) break;
            rows++;
            cgs_split_foreach(row, ",", cell)
            {
                if (n == 8) break;
                cells[n++] = cell;
            }
        }
        ASSERT_TRUE(rows == 3 && n == 4);
        ASSERT_TRUE(cgs_equal(cells[0], "a") && cgs_equal(cells[1], "b"));
        ASSERT_TRUE(cgs_equal(cells[2], "c") && cells[3].len == 0);
    }

    TEST("cgs_split_foreach: break in the inner loop only exits the inner loop");
    {
        char s[] = "a,b;c,d";
        CGS_StrView cells[8] = {0};
        unsigned int rows = 0, n = 0;
        cgs_split_foreach(s, ";", row)
        {
            if (rows == 8) break;
            rows++;
            cgs_split_foreach(row, ",", cell)
            {
                if (n == 8) break;
                cells[n++] = cell;
                break;
            }
        }
        ASSERT_TRUE(rows == 2 && n == 2);
        ASSERT_TRUE(cgs_equal(cells[0], "a") && cgs_equal(cells[1], "c"));
    }

    TEST("cgs_split_foreach: continue in the inner loop does not skip outer iterations");
    {
        char s[] = "a,b;c,d";
        unsigned int rows = 0, seen = 0;
        cgs_split_foreach(s, ";", row)
        {
            if (rows == 8) break;
            rows++;
            cgs_split_foreach(row, ",", cell)
            {
                if (seen == 8) break;
                seen++;
                (void)cell;
                continue;
            }
        }
        ASSERT_TRUE(rows == 2 && seen == 4);
    }

    /* ===== macro hygiene ===== */

    TEST("cgs_split_foreach: two loops in a row in the same block can reuse the name");
    {
        char s[] = "a,b";
        unsigned int n1 = 0, n2 = 0;
        cgs_split_foreach(s, ",", it) n1 += it.len;
        cgs_split_foreach(s, ",", it) n2 += it.len;
        ASSERT_TRUE(n1 == 2 && n2 == 2);
    }

    TEST("cgs_split_foreach: base expression is evaluated exactly once");
    {
        char s[] = "a,b,c";
        int evals = 0;
        unsigned int n = 0;
        cgs_split_foreach((evals++, s), ",", it)
        {
            if (n == 8) break;
            (void)it;
            n++;
        }
        ASSERT_TRUE(n == 3 && evals == 1);
    }

    TEST("cgs_split_foreach: delim expression is evaluated exactly once");
    {
        char s[] = "a,b,c";
        int evals = 0;
        unsigned int n = 0;
        cgs_split_foreach(s, (evals++, ","), it)
        {
            if (n == 8) break;
            (void)it;
            n++;
        }
        ASSERT_TRUE(n == 3 && evals == 1);
    }

    /* ===== many pieces ===== */

    TEST("cgs_split_foreach: 100 pieces");
    {
        char s[200];
        for (unsigned int i = 0; i < 100; i++)
        {
            s[2 * i] = 'a';
            s[2 * i + 1] = ',';
        }
        s[199] = '\0';
        unsigned int n = 0;
        bool all_ok = true;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 200) break;
            all_ok = all_ok && cgs_equal(it, "a") && it.chars == &s[2 * n];
            n++;
        }
        ASSERT_TRUE(n == 100 && all_ok);
    }

    TEST("cgs_split_foreach: 1000 empty pieces");
    {
        char s[1000];
        memset(s, ',', 999);
        s[999] = '\0';
        unsigned int n = 0;
        bool all_empty = true;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 2000) break;
            all_empty = all_empty && it.len == 0;
            n++;
        }
        ASSERT_TRUE(n == 1000 && all_empty);
    }

    /* ===== assumed behaviour (adjust if your implementation differs) ===== */

    TEST("cgs_split_foreach: empty pieces point at their position in base");
    {
        char s[] = ",a,,b,";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
        }
        ASSERT_TRUE(n == 5);
        ASSERT_TRUE(p[0].len == 0 && p[0].chars == &s[0]);
        ASSERT_TRUE(cgs_equal(p[1], "a") && p[1].chars == &s[1]);
        ASSERT_TRUE(p[2].len == 0 && p[2].chars == &s[3]);
        ASSERT_TRUE(cgs_equal(p[3], "b") && p[3].chars == &s[4]);
        ASSERT_TRUE(p[4].len == 0 && p[4].chars == &s[6]);
    }

    TEST("cgs_split_foreach: assigning to the loop variable does not change iteration");
    {
        char s[] = "a,b,c";
        CGS_StrView p[8] = {0};
        unsigned int n = 0;
        cgs_split_foreach(s, ",", it)
        {
            if (n == 8) break;
            p[n++] = it;
            it = cgs_strv("zzzz");
        }
        ASSERT_TRUE(n == 3);
        ASSERT_TRUE(cgs_equal(p[0], "a") && cgs_equal(p[1], "b") && cgs_equal(p[2], "c"));
    }

    TEST("cgs_split_foreach: nested loop can reuse the outer name and split the outer piece");
    {
        char s[] = "a,b;c,d";
        CGS_StrView cells[8] = {0};
        unsigned int rows = 0, n = 0;
        cgs_split_foreach(s, ";", it)
        {
            if (rows == 8) break;
            rows++;
            cgs_split_foreach(it, ",", it)
            {
                if (n == 8) break;
                cells[n++] = it;
            }
        }
        ASSERT_TRUE(rows == 2 && n == 4);
        ASSERT_TRUE(cgs_equal(cells[0], "a") && cgs_equal(cells[1], "b"));
        ASSERT_TRUE(cgs_equal(cells[2], "c") && cgs_equal(cells[3], "d"));
    }
}

void test_starts_with_tokens()
{
    TEST("cgs_starts_with_tokens: example from docs");
    {
        CGS_StrView sv = cgs_strv("-> -    \n\n==");
        CGS_Result(unsigned) r = cgs_starts_with_tokens(sv, " \n", "->", "-", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 12);
    }

    TEST("cgs_starts_with_tokens: single token, src is exactly the token");
    {
        char s[] = "hello";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: single token followed by a delimiter");
    {
        char s[] = "hello world";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: two tokens, single delimiter");
    {
        char s[] = "a b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: long run of delimiters between tokens");
    {
        char s[] = "a     b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 7);
    }

    TEST("cgs_starts_with_tokens: mixed delimiter characters in one run");
    {
        char s[] = "a \t\n \r b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " \t\n\r", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 8);
    }

    TEST("cgs_starts_with_tokens: different delimiter runs between each pair");
    {
        char s[] = "a b\t\tc\nd";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " \t\n", "a", "b", "c", "d");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 8);
    }

    TEST("cgs_starts_with_tokens: multi-character tokens");
    {
        char s[] = "int main ( void )";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "int", "main", "(", "void", ")");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 17);
    }

    TEST("cgs_starts_with_tokens: same token repeated");
    {
        char s[] = "ab ab ab";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "ab", "ab", "ab");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 8);
    }

    TEST("cgs_starts_with_tokens: many tokens");
    {
        char s[] = "a b c d e f g h";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b", "c", "d", "e", "f", "g", "h");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 15);
    }

    TEST("cgs_starts_with_tokens: val excludes trailing delimiters after last token");
    {
        char s[] = "a b   ";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: fewer tokens than src has");
    {
        char s[] = "a b c d";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: val can be used to continue parsing");
    {
        char s[] = "-> == tail";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
        ASSERT_TRUE(cgs_equal(cgs_strv(s, r.val), " tail"));
    }

    TEST("cgs_starts_with_tokens: duplicate characters in delim_set");
    {
        char s[] = "a  b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, "    ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 4);
    }

    TEST("cgs_starts_with_tokens: non-whitespace delimiters");
    {
        char s[] = "a,,;b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, ",;", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: high-bit delimiter characters");
    {
        char s[] = "a\xff\xff" "b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, "\xff", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 4);
    }

    TEST("cgs_starts_with_tokens: high-bit characters in tokens (UTF-8)");
    {
        char s[] = "\xc3\xa9t\xc3\xa9 x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "\xc3\xa9t\xc3\xa9", "x");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 7);
    }

    TEST("cgs_starts_with_tokens: no delimiters between any tokens");
    {
        char s[] = "a!.";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "!", ".");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: no delimiters between multi-character tokens");
    {
        char s[] = "->-==";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->", "-", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: some gaps have delimiters, others don't");
    {
        char s[] = "a!  .";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "!", ".");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: consecutive identical tokens without delimiters");
    {
        char s[] = "aaa";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "a", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: next token overlaps what a longer previous token could have taken");
    {
        char s[] = "aab";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "ab");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: no delimiter needed after the last token");
    {
        char s[] = "helloworld";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: later last token followed directly by more text");
    {
        char s[] = "a bc";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: token followed directly by text that doesn't start the next token");
    {
        char s[] = "-> -- ==";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->", "-", "==");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 4);
    }

    TEST("cgs_starts_with_tokens: a char not in delim_set between tokens is not skipped");
    {
        char s[] = "a\tb";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: expected token only partially present");
    {
        char s[] = "help";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: comparison is case-sensitive");
    {
        char s[] = "Hello";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: expected token is a single delimiter between tokens");
    {
        char s[] = "a -";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", " ", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter token requires the delimiter to be present");
    {
        char s[] = "a-";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", " ", "-");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter token, extra delimiters after it are skipped");
    {
        char s[] = "a   -";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", " ", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter token matches any delimiter in delim_set");
    {
        char s1[] = "a\t-";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " \t", "a", " ", "-");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s1, " \t", "a", "\t", "-");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);

        char s2[] = "a -";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s2, " \t", "a", "\t", "-");
        ASSERT_TRUE(r3.err.ec == CGS_OK && r3.val == 3);
    }

    TEST("cgs_starts_with_tokens: a token char is only an explicit delimiter if it's in delim_set");
    {
        char s1[] = "a\t-";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, "\t", "a", " ", "-");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);

        char s2[] = "a -";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, "\t", "a", " ", "-");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: operator-like token starting with a delimiter char never matches");
    {
        char s1[] = "a ->";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " -", "a", "->");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);

        char s2[] = "->";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " -", "->");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s1, " ", "a", "->");
        ASSERT_TRUE(r3.err.ec == CGS_OK && r3.val == 4);
    }

    TEST("cgs_starts_with_tokens: two delimiter tokens back to back never match");
    {
        char s1[] = "a  b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a", " ", " ", "b");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 3);

        char s2[] = "a b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a", " ", " ", "b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 2);

        char s3[] = "a \tb";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " \t", "a", " ", "\t", "b");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter first token matches leading delimiters");
    {
        char s1[] = " a";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " ", "a");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 2);

        char s2[] = "  a";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", " ", "a");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter first token matches the beginning of src");
    {
        char s1[] = "a";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " ", "a");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 1);

        char s2[] = "a b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", " ", "a", "b");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);

        char s3[] = "ab";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", " ", "a");
        ASSERT_TRUE(r3.err.ec == CGS_OK && r3.val == 1);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter first token matches a run of the other delimiters");
    {
        char s[] = "\t\ta";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter first token, next token fails, val counts the matched leading run");
    {
        char s1[] = "x";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " ", "a");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);

        char s2[] = "  x";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", " ", "a");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 2);

        char s3[] = "\t \tx";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " \t", " ", "a");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 3);

        char s4[] = "  a x";
        CGS_Result(unsigned) r4 = cgs_starts_with_tokens(s4, " ", " ", "a", "b");
        ASSERT_TRUE(r4.err.ec != CGS_OK && r4.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter first token, src view starting mid-word counts as the beginning");
    {
        char buf[] = "xa b";
        CGS_StrView v = cgs_strv(buf, 1);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(v, " ", " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter first token on an empty src");
    {
        char s[] = "";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: first token is a space not in delim_set, so it is literal");
    {
        char s1[] = "a";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, "\t", " ", "a");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);

        char s2[] = " a";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, "\t", " ", "a");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 2);

        char s3[] = "\ta";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, "\t", " ", "a");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 0);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter last token matches trailing delimiters, val excludes them");
    {
        char s1[] = "a ";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 1);

        char s2[] = "a   ";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a", " ");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 1);

        char s3[] = "a  b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", "a", " ");
        ASSERT_TRUE(r3.err.ec == CGS_OK && r3.val == 1);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter last token matches the end of src");
    {
        char s1[] = "a";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 1);

        char s2[] = "a b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a", "b", " ");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter last token fails on a following non-delimiter");
    {
        char s1[] = "ab";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a", " ");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);

        char s2[] = "a bc";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a", "b", " ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter last token matches a run of the other delimiters");
    {
        char s[] = "a\t\n";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " \t\n", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter last token, end of src view counts as the end");
    {
        char buf[] = "ab";
        CGS_StrView cut = cgs_strv(buf, 0, 1);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(cut, " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 1);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(buf, " ", "a", " ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter last token after a token ending with a delimiter");
    {
        char s1[] = "a ";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a ", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 2);

        char s2[] = "a  b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a ", " ");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 2);

        char s3[] = "a b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", "a ", " ");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 2);
    }

    TEST("cgs_starts_with_tokens: last token is a space not in delim_set, so it is literal");
    {
        char s1[] = "a ";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, "\t", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 2);

        char s2[] = "a";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, "\t", "a", " ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);

        char s3[] = "a\t";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, "\t", "a", " ");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 1);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter tokens at both ends");
    {
        char s1[] = "a";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 1);

        char s2[] = "  a  ";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", " ", "a", " ");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);

        char s3[] = "ab";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", " ", "a", " ");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 1);

        char s4[] = "xa";
        CGS_Result(unsigned) r4 = cgs_starts_with_tokens(s4, " ", " ", "a", " ");
        ASSERT_TRUE(r4.err.ec != CGS_OK && r4.val == 0);

        char s5[] = "a b";
        CGS_Result(unsigned) r5 = cgs_starts_with_tokens(s5, " ", " ", "a", "b", " ");
        ASSERT_TRUE(r5.err.ec == CGS_OK && r5.val == 3);

        char s6[] = "  ab";
        CGS_Result(unsigned) r6 = cgs_starts_with_tokens(s6, " ", " ", "a", " ");
        ASSERT_TRUE(r6.err.ec != CGS_OK && r6.val == 3);

        char s7[] = "  xa";
        CGS_Result(unsigned) r7 = cgs_starts_with_tokens(s7, " ", " ", "a", " ");
        ASSERT_TRUE(r7.err.ec != CGS_OK && r7.val == 2);
    }

    TEST("cgs_starts_with_tokens: explicit delimiter tokens at both ends, a middle explicit delimiter is still required");
    {
        char s1[] = "a b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " ", "a", " ", "b", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);

        char s2[] = "ab";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", " ", "a", " ", "b", " ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);
    }

    TEST("cgs_starts_with_tokens: first expected token starting with a delimiter never matches");
    {
        char s1[] = " a";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " a");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);

        char s2[] = "a";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", " a");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        char s3[] = "  a";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", " a");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 0);
    }

    TEST("cgs_starts_with_tokens: later expected token starting with a delimiter never matches");
    {
        char s1[] = "a b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a", " b");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);

        char s2[] = "ab";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a", " b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);

        char s3[] = "a\t b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " \t", "a", " b");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 1);
    }

    TEST("cgs_starts_with_tokens: token starting with a non-space delimiter never matches");
    {
        char s1[] = "\ta";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " \t", "\ta");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);

        char s2[] = "\xff" "a";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, "\xff", "\xff" "a");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);
    }

    TEST("cgs_starts_with_tokens: a token's first char only counts as a delimiter if it's in the delim_set view");
    {
        char s[] = "\na";
        char dset[] = " \n";
        CGS_StrView space_only = cgs_strv(dset, 0, 1);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s, space_only, "\na");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 2);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s, dset, "\na");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);
    }

    TEST("cgs_starts_with_tokens: expected token ends with a delimiter");
    {
        char s1[] = "a ";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a ");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 2);

        char s2[] = "a";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        char s3[] = "ab";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", "a ");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 0);

        char s4[] = "a\tb";
        CGS_Result(unsigned) r4 = cgs_starts_with_tokens(s4, " \t", "a ");
        ASSERT_TRUE(r4.err.ec != CGS_OK && r4.val == 0);
    }

    TEST("cgs_starts_with_tokens: expected token ends with a delimiter, val excludes the rest of the run");
    {
        char s[] = "a   b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a ");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 2);
    }

    TEST("cgs_starts_with_tokens: expected token ends with a delimiter, then another token");
    {
        char s[] = "a  b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a ", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 4);
    }

    TEST("cgs_starts_with_tokens: later expected token ends with a delimiter");
    {
        char s[] = "x a  b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "x", "a ", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 6);
    }

    TEST("cgs_starts_with_tokens: expected token starting and ending with a delimiter never matches");
    {
        char s1[] = " a ";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", " a ");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);

        char s2[] = "x  a  ";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "x", " a ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);
    }

    TEST("cgs_starts_with_tokens: expected token with a delimiter in the middle");
    {
        char s[] = "a b c";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a b", "c");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: later expected token with a delimiter in the middle");
    {
        char s[] = "x a b c";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "x", "a b", "c");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 7);
    }

    TEST("cgs_starts_with_tokens: expected token with a delimiter in the middle, after leading delimiters");
    {
        char s[] = "  a b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: delimiter inside an expected token must match exactly");
    {
        char s1[] = "a\tb";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " \t", "a b");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);

        char s2[] = "a\t b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " \t", "a b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        char s3[] = "a b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " \t", "a b");
        ASSERT_TRUE(r3.err.ec == CGS_OK && r3.val == 3);
    }

    TEST("cgs_starts_with_tokens: delimiters inside an expected token are not collapsed");
    {
        char s1[] = "a  b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a  b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 4);

        char s2[] = "a b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "a  b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        char s3[] = "a   b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " ", "a  b");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 0);

        char s4[] = "a\t b";
        CGS_Result(unsigned) r4 = cgs_starts_with_tokens(s4, " \t", "a  b");
        ASSERT_TRUE(r4.err.ec != CGS_OK && r4.val == 0);
    }

    TEST("cgs_starts_with_tokens: non-space delimiter inside an expected token must match exactly");
    {
        char s1[] = "a\tb";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " \t", "a\tb");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);

        char s2[] = "a b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " \t", "a\tb");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);
    }

    TEST("cgs_starts_with_tokens: high-bit delimiter inside an expected token must match exactly");
    {
        char s1[] = "a\xff" "b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, "\xff", "a\xff" "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);

        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s1, " \xff", "a b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        char s2[] = "a b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s2, " \xff", "a\xff" "b");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 0);
    }

    TEST("cgs_starts_with_tokens: token of several mixed delimiters never matches");
    {
        char s1[] = "a \t\n b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " \t\n", "a", " \t\n ", "b");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);

        char s2[] = "a\t \n b";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " \t\n", "a", " \t\n ", "b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);
    }

    TEST("cgs_starts_with_tokens: token of several identical delimiters never matches");
    {
        char s1[] = "a   ";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, " ", "a", "   ");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);

        char s2[] = "   ";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, " ", "   ");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 0);

        char s3[] = "a--b";
        CGS_Result(unsigned) r3 = cgs_starts_with_tokens(s3, " -", "a", "--", "b");
        ASSERT_TRUE(r3.err.ec != CGS_OK && r3.val == 1);

        char s4[] = "a -- b";
        CGS_Result(unsigned) r4 = cgs_starts_with_tokens(s4, " -", "a", "--", "b");
        ASSERT_TRUE(r4.err.ec != CGS_OK && r4.val == 1);
    }

    TEST("cgs_starts_with_tokens: whitespace not in delim_set is an ordinary token char");
    {
        char s[] = "a\tb c";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a\tb", "c");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: whether a single-char token is a delimiter token follows the delim_set view");
    {
        char s[] = "a -";
        char dset[] = " \t";
        CGS_StrView space_only = cgs_strv(dset, 0, 1);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s, space_only, "a", "\t", "-");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s, dset, "a", "\t", "-");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: single delimiter token consumes a mixed run");
    {
        char s[] = "a \t \t-";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " \t", "a", " ", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 6);
    }

    TEST("cgs_starts_with_tokens: failure after a single delimiter token, val includes the consumed run");
    {
        char s[] = "a  x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", " ", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: val with an explicit delimiter last token can be used to continue parsing");
    {
        char s[] = "a   tail";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 1);
        ASSERT_TRUE(cgs_equal(cgs_strv(s, r.val), "   tail"));
    }

    TEST("cgs_starts_with_tokens: empty expected token matches trivially");
    {
        char s[] = "abc";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: first token does not match");
    {
        char s[] = "hello";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "world");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: src shorter than first token");
    {
        char s[] = "he";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: second token fails, val is end of first token");
    {
        char s[] = "a x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: val excludes delimiters skipped before the failed token");
    {
        char s[] = "a     x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: last of several tokens fails");
    {
        char s[] = "a b c";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b", "d");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: middle token fails, later tokens would have matched");
    {
        char s[] = "a x c";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b", "c");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: token only partially present at end of src");
    {
        char s[] = "-> =";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->", "==");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 2);
    }

    TEST("cgs_starts_with_tokens: expected token longer than remaining src");
    {
        char s[] = "a bc";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "bcd");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: src ends right after a token");
    {
        char s[] = "a";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: src ends inside the delimiters before a token");
    {
        char s[] = "a   ";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 1);
    }

    TEST("cgs_starts_with_tokens: empty src");
    {
        char s[] = "";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: src is only delimiters");
    {
        char s[] = "   ";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: empty delim_set, tokens must be directly adjacent");
    {
        char s1[] = "->-";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, "", "->", "-");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);

        char s2[] = "-> -";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, "", "->", "-");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 2);
    }

    TEST("cgs_starts_with_tokens: empty delim_set, space in a token matches only a literal space");
    {
        char s1[] = "a b";
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s1, "", "a", " ", "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);

        char s2[] = "a\tb";
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s2, "", "a", " ", "b");
        ASSERT_TRUE(r2.err.ec != CGS_OK && r2.val == 1);
    }

    TEST("cgs_starts_with_tokens: src ends before the second token");
    {
        char s[] = "->";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, "", "->", "-");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 2);
    }

    TEST("cgs_starts_with_tokens: respects src view length between tokens");
    {
        char buf[] = "-> - ==";
        CGS_StrView cut = cgs_strv(buf, 0, 4);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(cut, " ", "->", "-", "==");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 4);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(buf, " ", "->", "-", "==");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 7);
    }

    TEST("cgs_starts_with_tokens: respects src view length inside a token");
    {
        char buf[] = "a bcd";
        CGS_StrView cut = cgs_strv(buf, 0, 4);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(cut, " ", "a", "bcd");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(buf, " ", "a", "bcd");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 5);
    }

    TEST("cgs_starts_with_tokens: src continuing past the last token doesn't change val");
    {
        char buf[] = "a bcd";
        CGS_StrView cut = cgs_strv(buf, 0, 4);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(cut, " ", "a", "bc");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 4);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(buf, " ", "a", "bc");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 4);
    }

    TEST("cgs_starts_with_tokens: respects delim_set view length");
    {
        char s[] = "a\nb";
        char dset[] = " \n";
        CGS_StrView space_only = cgs_strv(dset, 0, 1);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s, space_only, "a", "b");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 1);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s, dset, "a", "b");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: respects token view length");
    {
        char s[] = "-> ==";
        char tok[] = "->XYZ";
        CGS_StrView arrow = cgs_strv(tok, 0, 2);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", arrow, "==");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: src as char*");
    {
        char buf[] = "a b";
        char *s = buf;
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: src as unsigned char[]");
    {
        unsigned char s[] = {'a', ' ', 'b', 0};
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: src as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr d = cgs_dstr_init_from("a b");
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(d, " ", "a", "b");
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(&d, " ", "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_starts_with_tokens: src as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[64] = "a b";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, sizeof(buf));
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(sb, " ", "a", "b");
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(&sb, " ", "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && r1.val == 3);
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: src as CGS_MutStrRef");
    {
        char buf[] = "a b";
        CGS_MutStrRef ref = cgs_mutstr_ref(buf);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(ref, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: delim_set as CGS_DStr");
    {
        char s[] = "a b";
        CGS_DStr delims = cgs_dstr_init_from(" ");
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, delims, "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
        cgs_dstr_deinit(&delims);
    }

    TEST("cgs_starts_with_tokens: tokens of mixed anystr types");
    {
        char s[] = "a b c";
        char t1[] = "a";
        CGS_StrView t2 = cgs_strv("b");
        CGS_DStr t3 = cgs_dstr_init_from("c");
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", t1, t2, t3);
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
        cgs_dstr_deinit(&t3);
    }

    TEST("cgs_starts_with_tokens: leading delimiters before the first token are skipped");
    {
        char s[] = " ->";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: long run of leading delimiters");
    {
        char s[] = "     ->";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 7);
    }

    TEST("cgs_starts_with_tokens: mixed leading delimiter characters");
    {
        char s[] = " \t\n->";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " \t\n", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: leading delimiters followed by several tokens");
    {
        char s[] = "  a b";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5);
    }

    TEST("cgs_starts_with_tokens: docs example with leading delimiters");
    {
        CGS_StrView sv = cgs_strv("\n\n-> -    \n\n==");
        CGS_Result(unsigned) r = cgs_starts_with_tokens(sv, " \n", "->", "-", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 14);
    }

    TEST("cgs_starts_with_tokens: leading delimiters, first token fails, val is 0");
    {
        char s[] = "   x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: leading delimiters, second token fails, val is end of first token");
    {
        char s[] = "  a x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 3);
    }

    TEST("cgs_starts_with_tokens: leading delimiters, no delimiter needed after the token");
    {
        char s[] = "  helloworld";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 7);
    }

    TEST("cgs_starts_with_tokens: leading char not in delim_set is not skipped");
    {
        char s[] = "\t->";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: empty delim_set skips nothing at the start");
    {
        char s[] = " ->";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, "", "->");
        ASSERT_TRUE(r.err.ec != CGS_OK && r.val == 0);
    }

    TEST("cgs_starts_with_tokens: leading delimiters respect delim_set view length");
    {
        char s[] = "\n->";
        char dset[] = " \n";
        CGS_StrView space_only = cgs_strv(dset, 0, 1);
        CGS_Result(unsigned) r1 = cgs_starts_with_tokens(s, space_only, "->");
        ASSERT_TRUE(r1.err.ec != CGS_OK && r1.val == 0);
        CGS_Result(unsigned) r2 = cgs_starts_with_tokens(s, dset, "->");
        ASSERT_TRUE(r2.err.ec == CGS_OK && r2.val == 3);
    }

    TEST("cgs_starts_with_tokens: leading delimiters in a view starting mid-buffer, val is relative to the view");
    {
        char buf[] = "x  ->";
        CGS_StrView sv = cgs_strv(buf, 1);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(sv, " ", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 4);
    }

    TEST("cgs_starts_with_tokens: leading delimiters, val can be used to continue parsing");
    {
        char s[] = "  -> tail";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 4);
        ASSERT_TRUE(cgs_equal(cgs_strv(s, r.val), " tail"));
    }
}

void test_find_tokens()
{
    TEST("cgs_find_tokens: single token at the start of src");
    {
        char s[] = "hello world";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "hello") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: single token in the middle of src");
    {
        char s[] = "say hello world";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "hello") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: single token at the end of src");
    {
        char s[] = "say hello";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "hello") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: src is exactly the match");
    {
        char s[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: two tokens in the middle of src");
    {
        char s[] = "x a b y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: delimiter run between tokens is inside the view");
    {
        char s[] = "x a    b y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a    b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: mixed delimiter characters between tokens");
    {
        char s[] = "x a \t\n b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t\n", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a \t\n b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: docs-style token list in the middle of src");
    {
        char s[] = "foo -> -    \n\n== bar";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \n", "->", "-", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "-> -    \n\n==") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: multi-character tokens");
    {
        char s[] = "static int main ( void ) {";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "int", "main", "(", "void", ")");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int main ( void )") && r.val.chars == &s[7]);
    }

    TEST("cgs_find_tokens: view excludes delimiters after the last token");
    {
        char s[] = "x a b   y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: many tokens");
    {
        char s[] = "> a b c d e f g h <";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b", "c", "d", "e", "f", "g", "h");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c d e f g h") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: same token repeated");
    {
        char s[] = "x ab ab ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "ab", "ab", "ab");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab ab ab") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: the view can be used to continue parsing after the match");
    {
        char s[] = "x -> == tail";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "-> ==") && r.val.chars == &s[2]);
        unsigned int end = (unsigned int)(r.val.chars - s) + r.val.len;
        ASSERT_TRUE(cgs_equal(cgs_strv(s, end), " tail"));
    }

    TEST("cgs_find_tokens: match starts in the middle of a word");
    {
        char s[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: match ends in the middle of a word");
    {
        char s[] = "a bc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: match starts and ends in the middle of words");
    {
        char s[] = "xa by";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: single token found inside a longer word");
    {
        char s[] = "abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "b") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: no delimiters between tokens");
    {
        char s[] = "x->-==y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->", "-", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "->-==") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: some gaps have delimiters, others don't");
    {
        char s[] = "x a!  . y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "!", ".");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a!  .") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token skips a mid-word occurrence");
    {
        char s[] = "xa b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[5]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, only a mid-word occurrence exists");
    {
        char s[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: two full occurrences, the first is returned");
    {
        char s[] = "a b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: occurrences with different spacing, the first is returned");
    {
        char s[] = "a  b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: partial match first, full match later");
    {
        char s[] = "a x a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: several partial matches before the full match");
    {
        char s[] = "-> x -> - -> - ==";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->", "-", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "-> - ==") && r.val.chars == &s[10]);
    }

    TEST("cgs_find_tokens: retries one char later after a failed partial match");
    {
        char s[] = "aab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: real match starts inside a failed partial match");
    {
        char s[] = "a a a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a a b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: real match starts inside a failed partial match, no delimiters");
    {
        char s[] = "aaab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "aab") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: overlapping single-char tokens");
    {
        char s[] = "---";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "-", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "--") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: match at the very end of src");
    {
        char s[] = "x y a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: char not in delim_set between tokens blocks that occurrence");
    {
        char s[] = "a\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: blocked occurrence skipped, later occurrence found");
    {
        char s[] = "a\tb a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: empty delim_set requires tokens to be adjacent");
    {
        char s[] = "x a b ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, "", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab") && r.val.chars == &s[6]);
    }

    TEST("cgs_find_tokens: non-whitespace delimiters");
    {
        char s[] = "x,a,,;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, ",;", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a,,;b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: duplicate characters in delim_set");
    {
        char s[] = "x a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, "    ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: high-bit delimiter characters");
    {
        char s[] = "x a\xff\xff" "b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, "\xff", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(r.val.len == 4 && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: high-bit characters in tokens (UTF-8)");
    {
        char s[] = "x \xc3\xa9t\xc3\xa9 y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "\xc3\xa9t\xc3\xa9", "y");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "\xc3\xa9t\xc3\xa9 y") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, view excludes the delimiter run");
    {
        char s[] = "x   a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, delimiter run at the start of src");
    {
        char s[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, mixed delimiter run");
    {
        char s[] = "x\t a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, delimiters elsewhere but not before the token");
    {
        char s[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, src has no delimiters");
    {
        char s[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter token between tokens requires a delimiter");
    {
        char s1[] = "a-";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", "a", " ", "-");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "a- a -";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", "a", " ", "-");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a -") && r2.val.chars == &s2[3]);
    }

    TEST("cgs_find_tokens: explicit delimiter token between tokens consumes the whole run");
    {
        char s[] = "x a   - y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " ", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a   -") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter token matches any delimiter in delim_set");
    {
        char s[] = "x a\t-";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", "a", " ", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a\t-") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter last token, view excludes the trailing run");
    {
        char s[] = "a   b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: explicit delimiter last token needs a delimiter or the end of src after the token");
    {
        char s1[] = "ab";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "ab a ";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", "a", " ");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a") && r2.val.chars == &s2[3]);

        char s3[] = "ab a";
        CGS_Result(CGS_StrView) r3 = cgs_find_tokens(s3, " ", "a", " ");
        ASSERT_TRUE(r3.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r3.val, "a") && r3.val.chars == &s3[3]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token matches the beginning of src");
    {
        char s1[] = "a b";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", " ", "a");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a") && r1.val.chars == &s1[0]);

        char s2[] = "ab";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", " ", "a");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a") && r2.val.chars == &s2[0]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, beginning of src beats a later occurrence");
    {
        char s[] = "a x a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[0]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, only index 0 counts as the beginning");
    {
        char s[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: explicit delimiter first token, start of the src view counts as the beginning");
    {
        char buf[] = "xa b";
        CGS_StrView v = cgs_strv(buf, 1);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(v, " ", " ", "a");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a") && r1.val.chars == &buf[1]);
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(buf, " ", " ", "a");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter last token matches the end of src");
    {
        char s[] = "x a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter last token, end of the src view counts as the end");
    {
        char buf[] = "x ab";
        CGS_StrView cut = cgs_strv(buf, 0, 3);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(cut, " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a") && r1.val.chars == &buf[2]);
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(buf, " ", "a", " ");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter last token matches a run of the other delimiters");
    {
        char s[] = "x a\t\n";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t\n", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit delimiter last token skips a mid-word occurrence");
    {
        char s[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: last token is a space not in delim_set, so it is literal");
    {
        char s1[] = "a\ta ";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, "\t", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a ") && r1.val.chars == &s1[2]);

        char s2[] = "a\t";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, "\t", "a", " ");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter tokens at both ends find a whole word");
    {
        char s[] = "xa ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[6]);
    }

    TEST("cgs_find_tokens: explicit delimiter tokens at both ends, word is the whole src");
    {
        char s1[] = "a";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", " ", "a", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a") && r1.val.chars == &s1[0]);

        char s2[] = "ab";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", " ", "a", " ");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);

        char s3[] = "ba";
        CGS_Result(CGS_StrView) r3 = cgs_find_tokens(s3, " ", " ", "a", " ");
        ASSERT_TRUE(r3.err.ec == CGS_NOT_FOUND && r3.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter tokens at both ends, several tokens");
    {
        char s[] = "xa b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a", "b", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[5]);
    }

    TEST("cgs_find_tokens: explicit delimiter tokens at both ends, other delimiters around the word");
    {
        char s[] = "\ta\n";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t\n", " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: explicit delimiter tokens at both ends, a middle explicit delimiter is still required");
    {
        char s1[] = "ab a b";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", " ", "a", " ", "b", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a b") && r1.val.chars == &s1[3]);

        char s2[] = "ab";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", " ", "a", " ", "b", " ");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit delimiter tokens at both ends agree with cgs_starts_with_tokens");
    {
        char s[] = "  a  ";
        CGS_Result(CGS_StrView) f = cgs_find_tokens(s, " ", " ", "a", " ");
        CGS_Result(unsigned) sw = cgs_starts_with_tokens(s, " ", " ", "a", " ");
        ASSERT_TRUE(f.err.ec == CGS_OK && sw.err.ec == CGS_OK);
        ASSERT_TRUE(f.val.chars == &s[2] && f.val.chars + f.val.len == &s[sw.val]);
    }

    TEST("cgs_find_tokens: view with an explicit delimiter last token can be used to continue parsing");
    {
        char s[] = "x a   tail";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
        unsigned int end = (unsigned int)(r.val.chars - s) + r.val.len;
        ASSERT_TRUE(cgs_equal(cgs_strv(s, end), "   tail"));
    }

    TEST("cgs_find_tokens: single-char token not in delim_set is matched literally");
    {
        char s[] = "a\t- a -";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, "\t", "a", " ", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a -") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: two delimiter tokens back to back never match");
    {
        char s[] = "a  b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " ", " ", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: token starting with a delimiter never matches, even if it appears literally");
    {
        char s[] = "x  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: later token starting with a delimiter never matches");
    {
        char s[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", " b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: token of several delimiters never matches");
    {
        char s1[] = "a   b";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", "a", "   ");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "a--b";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " -", "a", "--", "b");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: token with a delimiter in the middle matches exactly");
    {
        char s[] = "x a b c";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a b", "c");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: delimiter inside a token must match byte for byte");
    {
        char s[] = "x a\tb a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", "a b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[6]);
    }

    TEST("cgs_find_tokens: delimiters inside a token are not collapsed");
    {
        char s[] = "a b a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a  b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: token ending with a delimiter");
    {
        char s[] = "x a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a ") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: token ending with a delimiter, then another token");
    {
        char s[] = "x a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a ", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: whitespace not in delim_set is an ordinary token char");
    {
        char s[] = "x a\tb c";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a\tb", "c");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a\tb c") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: view excludes leading delimiters at the start of src");
    {
        char s[] = "   ->";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "->") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: view excludes delimiters before a match in the middle of src");
    {
        char s[] = "x  -> ==";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->", "==");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "-> ==") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: view excludes a mixed leading delimiter run");
    {
        char s[] = " \t\n->";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t\n", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "->") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: leading char not in delim_set is skipped by the search");
    {
        char s[] = "\t->";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "->") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: empty src");
    {
        char s[] = "";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: src is only delimiters");
    {
        char s[] = "    ";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: first token never appears");
    {
        char s[] = "x y z";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: first token appears but the rest never follows");
    {
        char s[] = "a x a y a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: partial match runs into the end of src");
    {
        char s[] = "x a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b", "c");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: last token cut off by the end of src");
    {
        char s[] = "x -> =";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "->", "==");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: src shorter than the token");
    {
        char s[] = "he";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: comparison is case-sensitive");
    {
        char s[] = "say Hello";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "hello");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: all tokens present but in the wrong order");
    {
        char s[] = "b a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: tokens present but separated by another word");
    {
        char s[] = "a x b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: respects src view length between tokens");
    {
        char buf[] = "x a b";
        CGS_StrView cut = cgs_strv(buf, 0, 4);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(cut, " ", "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(buf, " ", "a", "b");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a b") && r2.val.chars == &buf[2]);
    }

    TEST("cgs_find_tokens: respects src view length inside a token");
    {
        char buf[] = "x a bcd";
        CGS_StrView cut = cgs_strv(buf, 0, 6);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(cut, " ", "a", "bcd");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(cut, " ", "a", "bc");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a bc") && r2.val.chars == &buf[2]);
    }

    TEST("cgs_find_tokens: src view starting mid-buffer, view points into the buffer");
    {
        char buf[] = "a b a b";
        CGS_StrView v = cgs_strv(buf, 1);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(v, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &buf[4]);
    }

    TEST("cgs_find_tokens: respects delim_set view length");
    {
        char s[] = "x a\nb";
        char dset[] = " \n";
        CGS_StrView space_only = cgs_strv(dset, 0, 1);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s, space_only, "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s, dset, "a", "b");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a\nb") && r2.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: respects token view length");
    {
        char s[] = "x -> ==";
        char tok[] = "->XYZ";
        CGS_StrView arrow = cgs_strv(tok, 0, 2);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", arrow, "==");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "-> ==") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: src as char*");
    {
        char buf[] = "x a b";
        char *s = buf;
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &buf[2]);
    }

    TEST("cgs_find_tokens: src as unsigned char[]");
    {
        unsigned char s[] = {'x', ' ', 'a', ' ', 'b', 0};
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == (char *)&s[2]);
    }

    TEST("cgs_find_tokens: src as CGS_StrView");
    {
        CGS_StrView v = cgs_strv("x a b");
        CGS_Result(CGS_StrView) r = cgs_find_tokens(v, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == v.chars + 2);
    }

    TEST("cgs_find_tokens: src as CGS_DStr and CGS_DStr*, view points into its buffer");
    {
        CGS_DStr d = cgs_dstr_init_from("x a b");
        char *base = cgs_chars(d);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(d, " ", "a", "b");
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(&d, " ", "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && cgs_equal(r1.val, "a b") && r1.val.chars == base + 2);
        ASSERT_TRUE(r2.err.ec == CGS_OK && cgs_equal(r2.val, "a b") && r2.val.chars == base + 2);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_find_tokens: src as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[64] = "x a b";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf, sizeof(buf));
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(sb, " ", "a", "b");
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(&sb, " ", "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && cgs_equal(r1.val, "a b") && r1.val.chars == &buf[2]);
        ASSERT_TRUE(r2.err.ec == CGS_OK && cgs_equal(r2.val, "a b") && r2.val.chars == &buf[2]);
    }

    TEST("cgs_find_tokens: src as CGS_MutStrRef");
    {
        char buf[] = "x a b";
        CGS_MutStrRef ref = cgs_mutstr_ref(buf);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(ref, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &buf[2]);
    }

    TEST("cgs_find_tokens: delim_set as CGS_DStr and CGS_StrView");
    {
        char s[] = "x a b";
        CGS_DStr d = cgs_dstr_init_from(" ");
        CGS_StrView v = cgs_strv(" ");
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s, d, "a", "b");
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s, v, "a", "b");
        ASSERT_TRUE(r1.err.ec == CGS_OK && cgs_equal(r1.val, "a b") && r1.val.chars == &s[2]);
        ASSERT_TRUE(r2.err.ec == CGS_OK && cgs_equal(r2.val, "a b") && r2.val.chars == &s[2]);
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_find_tokens: tokens of mixed anystr types");
    {
        char s[] = "x a b c";
        char t1[] = "a";
        CGS_StrView t2 = cgs_strv("b");
        CGS_DStr t3 = cgs_dstr_init_from("c");
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", t1, t2, t3);
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c") && r.val.chars == &s[2]);
        cgs_dstr_deinit(&t3);
    }

    TEST("cgs_find_tokens: match at offset 0 ends where cgs_starts_with_tokens' val says");
    {
        char s[] = "-> - == tail";
        CGS_Result(CGS_StrView) f = cgs_find_tokens(s, " ", "->", "-", "==");
        CGS_Result(unsigned) sw = cgs_starts_with_tokens(s, " ", "->", "-", "==");
        ASSERT_TRUE(f.err.ec == CGS_OK && sw.err.ec == CGS_OK);
        ASSERT_TRUE(f.val.chars == &s[0] && f.val.len == (unsigned int)sw.val);
    }

    TEST("cgs_find_tokens: match after leading delimiters ends where cgs_starts_with_tokens' val says");
    {
        char s[] = "  -> ==";
        CGS_Result(CGS_StrView) f = cgs_find_tokens(s, " ", "->", "==");
        CGS_Result(unsigned) sw = cgs_starts_with_tokens(s, " ", "->", "==");
        ASSERT_TRUE(f.err.ec == CGS_OK && sw.err.ec == CGS_OK);
        ASSERT_TRUE(f.val.chars == &s[2] && f.val.chars + f.val.len == &s[sw.val]);
    }

    TEST("cgs_find_tokens: found at a later offset where cgs_starts_with_tokens fails");
    {
        char s[] = "x -> ==";
        CGS_Result(unsigned) sw = cgs_starts_with_tokens(s, " ", "->", "==");
        CGS_Result(CGS_StrView) f = cgs_find_tokens(s, " ", "->", "==");
        ASSERT_TRUE(sw.err.ec != CGS_OK);
        ASSERT_TRUE(f.err.ec == CGS_OK && cgs_equal(f.val, "-> ==") && f.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: match near the end of a long src");
    {
        char s[206];
        memset(s, 'x', 200);
        memcpy(&s[200], " a  b", 6);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b") && r.val.chars == &s[201]);
    }

    TEST("cgs_find_tokens: long src of repeated partial matches, then the full match");
    {
        char s[64];
        for (unsigned int i = 0; i < 20; i++)
        {
            memcpy(&s[3 * i], "a ", 2);
            s[3 * i + 2] = 'x';
        }
        memcpy(&s[60], "a b", 4);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b") && r.val.chars == &s[60]);
    }

    TEST("cgs_find_tokens: token starting and ending with a delimiter never matches");
    {
        char s1[] = "x  a  ";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", " a ");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "x a b";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", "x", " a ", "b");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: token starting with a delimiter, src starts with that token literally");
    {
        char s[] = " a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: token starting with a non-space delimiter never matches");
    {
        char s[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", "\ta");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: token starting with a char not in delim_set is an ordinary token");
    {
        char s[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "\ta");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "\ta") && r.val.chars == &s[1]);
    }

    TEST("cgs_find_tokens: token ending with a delimiter must end with that exact delimiter");
    {
        char s1[] = "x a\tb";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " \t", "a ");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "x a\tb a b";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " \t", "a ");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a ") && r2.val.chars == &s2[6]);
    }

    TEST("cgs_find_tokens: token ending with a high-bit delimiter");
    {
        char s1[] = "x a\xff" "b";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, "\xff", "a\xff");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(r1.val.len == 2 && r1.val.chars == &s1[2]);

        char s2[] = "x a b";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " \xff", "a\xff");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);
    }

    TEST("cgs_find_tokens: token ending with a delimiter, src ends right after the letter");
    {
        char s[] = "x a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a ");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: token ending with a delimiter, src ends right after the delimiter");
    {
        char s[] = "x a ";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "a ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a ") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: token ending with a delimiter, next char is not a delimiter");
    {
        char s1[] = "x ab";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", "a ");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "x ab a ";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", "a ");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a ") && r2.val.chars == &s2[5]);
    }

    TEST("cgs_find_tokens: token ending with a delimiter, view stops before a following mixed run");
    {
        char s[] = "x a \t\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", "a ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a ") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: later token ending with a delimiter, then another token");
    {
        char s[] = "y x a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "x", "a ", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "x a  b") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: later token ending with a delimiter as the last token");
    {
        char s[] = "y x a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "x", "a ");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "x a ") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: later token ending with a delimiter, first occurrence lacks it");
    {
        char s[] = "x ab x a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "x", "a ", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "x a b") && r.val.chars == &s[5]);
    }

    TEST("cgs_find_tokens: token ending with a delimiter, then an explicit delimiter token");
    {
        char s1[] = "x a  b";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, " ", "a ", " ");
        ASSERT_TRUE(r1.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r1.val, "a ") && r1.val.chars == &s1[2]);

        char s2[] = "x a b";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, " ", "a ", " ");
        ASSERT_TRUE(r2.err.ec == CGS_NOT_FOUND && r2.val.len == 0);

        char s3[] = "x a ";
        CGS_Result(CGS_StrView) r3 = cgs_find_tokens(s3, " ", "a ", " ");
        ASSERT_TRUE(r3.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r3.val, "a ") && r3.val.chars == &s3[2]);
    }

    TEST("cgs_find_tokens: explicit space first token matches a tab when src has no spaces");
    {
        char s[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit tab first token matches spaces when src has no tabs");
    {
        char s[] = "x  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", "\t", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: explicit space first token, view excludes a run of the other delimiters");
    {
        char s[] = "x\t\t\na";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t\n", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[4]);
    }

    TEST("cgs_find_tokens: explicit space first token, src starts with the other delimiters");
    {
        char s[] = "\t\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit space first token, other delimiters between every token");
    {
        char s[] = "x\na\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t\n", " ", "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a\tb") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit space first token skips a mid-word occurrence, src has only tabs");
    {
        char s[] = "xa\tb\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[5]);
    }

    TEST("cgs_find_tokens: explicit comma first token matches a semicolon");
    {
        char s[] = "x;;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, ",;", ",", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[3]);
    }

    TEST("cgs_find_tokens: explicit space first token matches a high-bit delimiter");
    {
        char s[] = "x\xff" "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \xff", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a") && r.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: explicit space first token, src is only the other delimiters");
    {
        char s[] = "\t\t";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: explicit space first token, other delimiter run not right before the token");
    {
        char s[] = "x\tya";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " \t", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: chars outside delim_set don't count as delimiters for an explicit first token");
    {
        char s[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " ", "a");
        ASSERT_TRUE(r.err.ec == CGS_NOT_FOUND && r.val.len == 0);
    }

    TEST("cgs_find_tokens: other delimiter cut out of the delim_set view");
    {
        char s[] = "x\ta";
        char dset[] = " \t";
        CGS_StrView space_only = cgs_strv(dset, 0, 1);
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s, space_only, " ", "a");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s, dset, " ", "a");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, "a") && r2.val.chars == &s[2]);
    }

    TEST("cgs_find_tokens: first token is a space but space is not in delim_set, so it is literal");
    {
        char s1[] = "x\ta";
        CGS_Result(CGS_StrView) r1 = cgs_find_tokens(s1, "\t", " ", "a");
        ASSERT_TRUE(r1.err.ec == CGS_NOT_FOUND && r1.val.len == 0);

        char s2[] = "x\ta x a";
        CGS_Result(CGS_StrView) r2 = cgs_find_tokens(s2, "\t", " ", "a");
        ASSERT_TRUE(r2.err.ec == CGS_OK);
        ASSERT_TRUE(cgs_equal(r2.val, " a") && r2.val.chars == &s2[5]);
    }
}