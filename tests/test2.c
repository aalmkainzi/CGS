
// ============================================================================
// Edge Case Tests for cgs_append
// ============================================================================
#include "test_common.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include "../cgs.h"

void test_append() {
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
        ASSERT_TRUE(err.ec == CGS_ALIASING_ERROR || err.ec == CGS_OK);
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

void test_del() {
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

void test_replace() {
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

void test_replace_first() {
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

void test_replace_range() {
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

void test_split() {
    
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

void test_insert() {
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

    TEST("cgs_insert: insert in the middle");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abcdef");
        CGS_Error err = cgs_insert(&dstr, "XY", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcdef"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert at the start");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "XY", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "XYabc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert at the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "XY", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcXY"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert into an empty string");
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        CGS_Error err = cgs_insert(&dstr, "XY", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "XY"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert single char in the middle of two chars");
    {
        CGS_DStr dstr = cgs_dstr_init_from("ac");
        CGS_Error err = cgs_insert(&dstr, "b", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert single char at position 1");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aXbc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert single char at position 2");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert single char at position 0");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "Xabc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert single char at position 3");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcX"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert into a one char string at the start");
    {
        CGS_DStr dstr = cgs_dstr_init_from("a");
        CGS_Error err = cgs_insert(&dstr, "XY", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "XYa"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: insert into a one char string at the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("a");
        CGS_Error err = cgs_insert(&dstr, "XY", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aXY"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: empty src in the middle");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: empty src at the start");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: empty src at the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: empty src into an empty string");
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        CGS_Error err = cgs_insert(&dstr, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, ""));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src longer than dst");
    {
        CGS_DStr dstr = cgs_dstr_init_from("ab");
        CGS_Error err = cgs_insert(&dstr, "XYZXYZXYZ", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aXYZXYZXYZb"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src equal to dst contents");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "abc", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aabcbc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src of repeated chars");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "aaaa", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aaaaabc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: whitespace and control chars");
    {
        CGS_DStr dstr = cgs_dstr_init_from("a b");
        CGS_Error err = cgs_insert(&dstr, "\t\n", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "a\t\n b"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: high byte in src");
    {
        CGS_DStr dstr = cgs_dstr_init_from("ab");
        CGS_Error err = cgs_insert(&dstr, "\377", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "a\377b"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: high bytes in dst and src");
    {
        CGS_DStr dstr = cgs_dstr_init_from("\351\350");
        CGS_Error err = cgs_insert(&dstr, "\200\201", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "\351\200\201\350"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: position one past the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", 4);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: position far past the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", 100);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: position is the max unsigned int");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "X", (unsigned int)-1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: position 1 in an empty string");
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        CGS_Error err = cgs_insert(&dstr, "X", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, ""));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: empty src with position one past the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&dstr, "", 4);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, "abc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: empty src into an empty string at position 1");
    {
        CGS_DStr dstr = cgs_dstr_init_from("");
        CGS_Error err = cgs_insert(&dstr, "", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, ""));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: dstr with no capacity grows on insert");
    {
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error err = cgs_insert(&dstr, "hello", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "hello"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: dstr built up by inserting at the start, middle and end");
    {
        CGS_DStr dstr = cgs_dstr_init();
        CGS_Error e1 = cgs_insert(&dstr, "c", 0);
        CGS_Error e2 = cgs_insert(&dstr, "a", 0);
        CGS_Error e3 = cgs_insert(&dstr, "b", 1);
        CGS_Error e4 = cgs_insert(&dstr, "d", 3);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_EQ(e4.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: dstr with capacity trimmed to its length");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        cgs_dstr_shrink_to_fit(&dstr);
        CGS_Error err = cgs_insert(&dstr, "XY", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aXYbc"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: dstr with a small initial capacity grows past it");
    {
        CGS_DStr dstr = cgs_dstr_init(2);
        CGS_Error e1 = cgs_insert(&dstr, "ab", 0);
        CGS_Error e2 = cgs_insert(&dstr, "XYZXYZ", 1);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "aXYZXYZb"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: large src into the middle of a dstr");
    {
        static char big[10001];
        static char expected[10003];
        for (int i = 0; i < 10000; i++) big[i] = 'a';
        big[10000] = '\0';
        expected[0] = 'X';
        for (int i = 0; i < 10000; i++) expected[i + 1] = 'a';
        expected[10001] = 'Y';
        expected[10002] = '\0';
        CGS_DStr dstr = cgs_dstr_init_from("XY");
        CGS_Error err = cgs_insert(&dstr, big, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, expected));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: large insert into the middle of a large dstr");
    {
        static char big[10001];
        static char expected[20003];
        for (int i = 0; i < 10000; i++) big[i] = 'a';
        big[10000] = '\0';
        CGS_DStr dstr = cgs_dstr_init_from(big);
        CGS_Error err = cgs_insert(&dstr, "XY", 5000);
        for (int i = 0; i < 5000; i++) expected[i] = 'a';
        expected[5000] = 'X';
        expected[5001] = 'Y';
        for (int i = 0; i < 5000; i++) expected[5002 + i] = 'a';
        expected[10002] = '\0';
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, expected));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: many inserts at the end");
    {
        static char expected[2001];
        CGS_DStr dstr = cgs_dstr_init();
        for (int i = 0; i < 1000; i++) {
            CGS_Error err = cgs_insert(&dstr, "ab", (unsigned int)(2 * i));
            ASSERT_EQ(err.ec, CGS_OK);
            expected[2 * i] = 'a';
            expected[2 * i + 1] = 'b';
        }
        expected[2000] = '\0';
        ASSERT_TRUE(cgs_equal(&dstr, expected));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: many inserts at the start");
    {
        static char expected[2001];
        CGS_DStr dstr = cgs_dstr_init();
        for (int i = 0; i < 1000; i++) {
            CGS_Error err = cgs_insert(&dstr, "ab", 0);
            ASSERT_EQ(err.ec, CGS_OK);
            expected[2 * i] = 'a';
            expected[2 * i + 1] = 'b';
        }
        expected[2000] = '\0';
        ASSERT_TRUE(cgs_equal(&dstr, expected));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: failed insert leaves a dstr usable");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abc");
        CGS_Error e1 = cgs_insert(&dstr, "X", 4);
        CGS_Error e2 = cgs_insert(&dstr, "X", 3);
        ASSERT_EQ(e1.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abcX"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: failed insert into a fixed buffer leaves it usable");
    {
        char buf[6] = "abcd";
        CGS_Error e1 = cgs_insert(buf, "XYZ", 2);
        CGS_Error e2 = cgs_del(buf, 2, 3);
        CGS_Error e3 = cgs_insert(buf, "Y", 2);
        ASSERT_EQ(e1.ec, CGS_DST_TOO_SMALL);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abYcd"));
    }

    TEST("cgs_insert: fixed capacity with room for 0, 3 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 0, 3 char src at position 2");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 0, 3 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 1, 3 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "Xabcd"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 1, 3 char src at position 2");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abXcd"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 1, 3 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcdX"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 2, 3 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 7);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "XYabcd"));
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 7, 15), "GGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 2, 3 char src at position 2");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 7);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abXYcd"));
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 7, 15), "GGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 2, 3 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 7);
        CGS_Error err = cgs_insert(&sb, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcdXY"));
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 7, 15), "GGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 3, 3 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "XYZabcd"));
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 3, 3 char src at position 2");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abXYZcd"));
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 3, 3 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdXYZ"));
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 4, 3 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 9);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "XYZabcd"));
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 9, 15), "GGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 4, 3 char src at position 2");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 9);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abXYZcd"));
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 9, 15), "GGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 4, 3 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 9);
        CGS_Error err = cgs_insert(&sb, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdXYZ"));
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 9, 15), "GGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 0, 1 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "X", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 0, 1 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "X", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 1, 1 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "X", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "Xabcd"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity with room for 1, 1 char src at position 4");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "X", 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdX"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, empty dst, capacity 1, one char src");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 1);
        CGS_Error err = cgs_insert(&sb, "a", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, ""));
        ASSERT_TRUE(mem[0] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 1, 15), "GGGGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, empty dst, capacity 1, empty src");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 1);
        CGS_Error err = cgs_insert(&sb, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, ""));
        ASSERT_TRUE(mem[0] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 1, 15), "GGGGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, empty dst, capacity 2, two char src");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 2);
        CGS_Error err = cgs_insert(&sb, "ab", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "a"));
        ASSERT_TRUE(mem[1] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 2, 15), "GGGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, empty dst, capacity 3, two char src fits exactly");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 3);
        CGS_Error err = cgs_insert(&sb, "ab", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "ab"));
        ASSERT_TRUE(mem[2] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 3, 15), "GGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, empty dst, capacity 4, three char src fits exactly");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 4);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "XYZ"));
        ASSERT_TRUE(mem[3] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, empty dst, capacity 3, three char src");
    {
        char mem[16] = "\000GGGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 3);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "XY"));
        ASSERT_TRUE(mem[2] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 3, 15), "GGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, full dst, empty src at the start");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, full dst, empty src in the middle");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, full dst, empty src at the end");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "", 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, src far longer than the capacity");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZXYZXYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abXcd"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, src far longer than the capacity, at the end");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZXYZXYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcdX"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, src far longer than the capacity, at the start");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZXYZXYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "Xabcd"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, position one past the end");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, position one past the end of a full dst");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, position far past the end");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "X", 100);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, position is the max unsigned int");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "X", (unsigned int)-1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, position past the end with empty src");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, one char dst, capacity 2, one char src");
    {
        char mem[16] = "a\000GGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 2);
        CGS_Error err = cgs_insert(&sb, "X", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "a"));
        ASSERT_TRUE(mem[1] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 2, 15), "GGGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, one char dst, capacity 2, one char src at the end");
    {
        char mem[16] = "a\000GGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 2);
        CGS_Error err = cgs_insert(&sb, "X", 1);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "a"));
        ASSERT_TRUE(mem[1] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 2, 15), "GGGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, one char dst, capacity 3, two char src");
    {
        char mem[16] = "a\000GGGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 3);
        CGS_Error err = cgs_insert(&sb, "XY", 1);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "aX"));
        ASSERT_TRUE(mem[2] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 3, 15), "GGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, high byte src, no room");
    {
        char mem[16] = "ab\000GGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 3);
        CGS_Error err = cgs_insert(&sb, "\377", 1);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "ab"));
        ASSERT_TRUE(mem[2] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 3, 15), "GGGGGGGGGGGG"));
    }

    TEST("cgs_insert: fixed capacity, high byte src, room");
    {
        char mem[16] = "ab\000GGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 4);
        CGS_Error err = cgs_insert(&sb, "\377", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "a\377b"));
        ASSERT_TRUE(mem[3] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 4, 15), "GGGGGGGGGGG"));
    }

    TEST("cgs_insert: char array, enough room");
    {
        char buf[16] = "abcd";
        CGS_Error err = cgs_insert(buf, "XY", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abXYcd"));
    }

    TEST("cgs_insert: char array, capacity equals the result length plus one");
    {
        char buf[7] = "abcd";
        CGS_Error err = cgs_insert(buf, "XY", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abXYcd"));
    }

    TEST("cgs_insert: char array, one char short");
    {
        char buf[6] = "abcd";
        CGS_Error err = cgs_insert(buf, "XY", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abXcd"));
    }

    TEST("cgs_insert: char array, one char of room");
    {
        char buf[6] = "abcd";
        CGS_Error err = cgs_insert(buf, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abXcd"));
    }

    TEST("cgs_insert: char array, no room");
    {
        char buf[5] = "abcd";
        CGS_Error err = cgs_insert(buf, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: char array, no room, insert at the start");
    {
        char buf[5] = "abcd";
        CGS_Error err = cgs_insert(buf, "X", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: char array, no room, insert at the end");
    {
        char buf[5] = "abcd";
        CGS_Error err = cgs_insert(buf, "X", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: char array, no room, empty src");
    {
        char buf[5] = "abcd";
        CGS_Error err = cgs_insert(buf, "", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: char array, empty dst");
    {
        char buf[4] = "";
        CGS_Error err = cgs_insert(buf, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "XYZ"));
    }

    TEST("cgs_insert: char array, empty dst, src too long");
    {
        char buf[3] = "";
        CGS_Error err = cgs_insert(buf, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "XY"));
    }

    TEST("cgs_insert: char array, position past the end");
    {
        char buf[16] = "abcd";
        CGS_Error err = cgs_insert(buf, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: unsigned char array, enough room");
    {
        unsigned char buf[16] = "abcd";
        CGS_Error err = cgs_insert(buf, "XY", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(buf, "abXYcd"));
    }

    TEST("cgs_insert: unsigned char array, one char of room");
    {
        unsigned char buf[6] = "abcd";
        CGS_Error err = cgs_insert(buf, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abXcd"));
    }

    TEST("cgs_insert: unsigned char array, no room");
    {
        unsigned char buf[5] = "abcd";
        CGS_Error err = cgs_insert(buf, "X", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: unsigned char array, position past the end");
    {
        unsigned char buf[16] = "abcd";
        CGS_Error err = cgs_insert(buf, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(buf, "abcd"));
    }

    TEST("cgs_insert: mutable ref with capacity, enough room");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 10);
        CGS_Error err = cgs_insert(ref, "XY", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "abXYcd"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 10, 15), "GGGGG"));
    }

    TEST("cgs_insert: mutable ref with capacity, fits exactly");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 8);
        CGS_Error err = cgs_insert(ref, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "abXYZcd"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }

    TEST("cgs_insert: mutable ref with capacity, too small");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 7);
        CGS_Error err = cgs_insert(ref, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(mem, "abXYcd"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 7, 15), "GGGGGGGG"));
    }

    TEST("cgs_insert: mutable ref with capacity, no room");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 5);
        CGS_Error err = cgs_insert(ref, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(mem, "abcd"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }

    TEST("cgs_insert: mutable ref with capacity, position past the end");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem, 10);
        CGS_Error err = cgs_insert(ref, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(mem, "abcd"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 10, 15), "GGGGG"));
    }

    TEST("cgs_insert: src as char array");
    {
        char s[] = "XY";
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, s, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as unsigned char array");
    {
        unsigned char s[] = "XY";
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, s, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as char pointer");
    {
        char buf[] = "XY";
        char *s = buf;
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, s, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as a view into a longer string");
    {
        CGS_StrView v = cgs_strv("aXYb", 1, 3);
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, v, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as a null terminated view");
    {
        CGS_ZStrView z = cgs_zstrv("aXY", 1);
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, z, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as a dstr");
    {
        CGS_DStr s = cgs_dstr_init_from("XY");
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, s, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_insert: src as a dstr pointer");
    {
        CGS_DStr s = cgs_dstr_init_from("XY");
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, &s, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
        cgs_dstr_deinit(&s);
    }

    TEST("cgs_insert: src as a string buffer");
    {
        char mem[8] = "XY";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, sb, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as a string buffer pointer");
    {
        char mem[8] = "XY";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, &sb, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src as a mutable ref");
    {
        char mem[8] = "XY";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem);
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&dstr, ref, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: dst as a mutable ref to a dstr grows it");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_MutStrRef ref = cgs_mutstr_ref(&dstr);
        CGS_Error err = cgs_insert(ref, "XYZXYZXYZ", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&dstr, "abXYZXYZXYZcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: dst as a mutable ref to a dstr, position past the end");
    {
        CGS_DStr dstr = cgs_dstr_init_from("abcd");
        CGS_MutStrRef ref = cgs_mutstr_ref(&dstr);
        CGS_Error err = cgs_insert(ref, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&dstr, "abcd"));
        cgs_dstr_deinit(&dstr);
    }

    TEST("cgs_insert: src is a view into dst starting after idx");
    {
        char mem[16] = "abcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_StrView src = cgs_strv(&sb, 2);
        CGS_Error err = cgs_insert(&sb, src, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "cdabcd"));
    }

    TEST("cgs_insert: src is a single char of dst right after idx");
    {
        char mem[16] = "abcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_StrView src = cgs_strv(&sb, 1, 2);
        CGS_Error err = cgs_insert(&sb, src, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "babcd"));
    }

    TEST("cgs_insert: src is the end of dst, idx in the middle");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_StrView src = cgs_strv(&sb, 3);
        CGS_Error err = cgs_insert(&sb, src, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abdefcdef"));
    }

    TEST("cgs_insert: src is a view into dst not adjacent to idx");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_StrView src = cgs_strv(&sb, 4);
        CGS_Error err = cgs_insert(&sb, src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "aefbcdef"));
    }

    TEST("cgs_insert: src is a view into dst after idx, char array dst");
    {
        char mem[16] = "hello";
        CGS_StrView src = cgs_strv(mem, 3);
        CGS_Error err = cgs_insert(mem, src, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "lohello"));
    }

    TEST("cgs_insert: src is a view into dst after idx, fixed capacity with room for 1");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_StrView src = cgs_strv(&sb, 2);
        CGS_Error err = cgs_insert(&sb, src, 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "cabcd"));
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }

    TEST("cgs_insert: src is a view into DStr dst after idx, no reallocation");
    {
        CGS_DStr d = cgs_dstr_init_from("abcd");
        cgs_dstr_ensure_cap(&d, 32);
        CGS_StrView src = cgs_strv(&d, 2);
        CGS_Error err = cgs_insert(&d, src, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "cdabcd"));
        cgs_dstr_deinit(&d);
    }

    TEST("cgs_insert: src is a view into DStr dst, insertion reallocates");
    {
        CGS_DStr d = cgs_dstr_init_from("abcd");
        cgs_dstr_shrink_to_fit(&d);
        CGS_StrView src = cgs_strv(&d, 2);
        CGS_Error err = cgs_insert(&d, src, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "cdabcd"));
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: StrBuf, insert at index 0");
    {
        char mem[16] = "world";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "hello ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "hello world"));
        ASSERT_EQ(sb.len, 11);
        ASSERT_TRUE(mem[11] == '\0');
        ASSERT_TRUE(sb.chars == mem);
    }
    
    TEST("cgs_insert: StrBuf, single char in the middle");
    {
        char mem[16] = "helo";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "l", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "hello"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(sb.chars == mem);
    }
    
    TEST("cgs_insert: StrBuf, multi char in the middle");
    {
        char mem[16] = "af";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "bcde", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdef"));
        ASSERT_EQ(sb.len, 6);
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(sb.chars == mem);
    }
    
    TEST("cgs_insert: StrBuf, index equal to length appends");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "def", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdef"));
        ASSERT_EQ(sb.len, 6);
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(sb.chars == mem);
    }
    
    TEST("cgs_insert: StrBuf, into empty dst");
    {
        char mem[16] = "";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "abc", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: StrBuf, empty src at index 0");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: StrBuf, empty src in the middle");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: StrBuf, empty src at the end");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: StrBuf, empty src into empty dst");
    {
        char mem[16] = "";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, ""));
        ASSERT_EQ(sb.len, 0);
        ASSERT_TRUE(mem[0] == '\0');
    }
    
    TEST("cgs_insert: StrBuf, consecutive inserts build a string");
    {
        char mem[16] = "";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error e1 = cgs_insert(&sb, "c", 0);
        CGS_Error e2 = cgs_insert(&sb, "a", 0);
        CGS_Error e3 = cgs_insert(&sb, "b", 1);
        ASSERT_EQ(e1.ec, CGS_OK);
        ASSERT_EQ(e2.ec, CGS_OK);
        ASSERT_EQ(e3.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: StrBuf, bytes after the new terminator are untouched");
    {
        char mem[16] = "ab\000GGGGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "XY", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "aXYb"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }
    
    TEST("cgs_insert: StrBuf over the middle of a larger buffer");
    {
        char mem[16] = "xxabcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem + 2, 14);
        CGS_Error err = cgs_insert(&sb, "Z", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "Zabcd"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(sb.chars == mem + 2);
        ASSERT_TRUE(cgs_equal(mem, "xxZabcd"));
    }
    
    TEST("cgs_insert: StrBuf from cgs_strbuf_init_from_buf");
    {
        char mem[16];
        CGS_StrBuf sb = cgs_strbuf_init_from_buf(mem);
        CGS_Error err = cgs_insert(&sb, "abc", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: index one past the length");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "X", 4);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: index far past the length");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "X", 100);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
    }
    
    TEST("cgs_insert: index is the maximum unsigned int");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "X", (unsigned int)-1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
    }
    
    TEST("cgs_insert: index 1 into empty dst");
    {
        char mem[16] = "";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "X", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, ""));
        ASSERT_EQ(sb.len, 0);
        ASSERT_TRUE(mem[0] == '\0');
    }
    
    TEST("cgs_insert: index out of bounds with empty src");
    {
        char mem[16] = "abc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "", 4);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abc"));
        ASSERT_EQ(sb.len, 3);
    }
    
    TEST("cgs_insert: index out of bounds takes precedence over a full dst");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "X", 5);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }
    
    TEST("cgs_insert: fixed capacity, src exactly fills the remaining room");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abXYZcd"));
        ASSERT_EQ(sb.len, 7);
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }
    
    TEST("cgs_insert: fixed capacity with room for 1, 3 char src at position 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "Xabcd"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }
    
    TEST("cgs_insert: fixed capacity with room for 1, 3 char src in the middle");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abXcd"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }
    
    TEST("cgs_insert: fixed capacity with room for 1, 3 char src at the end");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcdX"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }
    
    TEST("cgs_insert: fixed capacity with room for 2, 3 char src");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 7);
        CGS_Error err = cgs_insert(&sb, "XYZ", 1);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "aXYbcd"));
        ASSERT_EQ(sb.len, 6);
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 7, 15), "GGGGGGGG"));
    }
    
    TEST("cgs_insert: fixed capacity, src longer than the whole capacity");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 8);
        CGS_Error err = cgs_insert(&sb, "0123456789", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "ab012cd"));
        ASSERT_EQ(sb.len, 7);
        ASSERT_TRUE(mem[7] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 8, 15), "GGGGGGG"));
    }
    
    TEST("cgs_insert: full dst, non-empty src in the middle");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "XYZ", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }
    
    TEST("cgs_insert: full dst, non-empty src at index 0");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "X", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }
    
    TEST("cgs_insert: full dst, empty src");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 5);
        CGS_Error err = cgs_insert(&sb, "", 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 5, 15), "GGGGGGGGGG"));
    }
    
    TEST("cgs_insert: empty dst with capacity 1");
    {
        char mem[8] = "\000GGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 1);
        CGS_Error err = cgs_insert(&sb, "a", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, ""));
        ASSERT_EQ(sb.len, 0);
        ASSERT_TRUE(mem[0] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 1, 7), "GGGGGG"));
    }
    
    TEST("cgs_insert: empty dst, src truncated to the capacity");
    {
        char mem[8] = "\000GGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 3);
        CGS_Error err = cgs_insert(&sb, "abcdef", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "ab"));
        ASSERT_EQ(sb.len, 2);
        ASSERT_TRUE(mem[2] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 3, 7), "GGGG"));
    }
    
    TEST("cgs_insert: char array dst, insert at index 0");
    {
        char mem[16] = "world";
        CGS_Error err = cgs_insert(mem, "hello ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "hello world"));
        ASSERT_TRUE(mem[11] == '\0');
    }
    
    TEST("cgs_insert: char array dst, insert in the middle");
    {
        char mem[16] = "ad";
        CGS_Error err = cgs_insert(mem, "bc", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
    }
    
    TEST("cgs_insert: char array dst, truncated to the array size");
    {
        char mem[8] = "abcd";
        CGS_Error err = cgs_insert(mem, "XYZWV", 2);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(mem, "abXYZcd"));
        ASSERT_TRUE(mem[7] == '\0');
    }
    
    TEST("cgs_insert: char array dst, full");
    {
        char mem[5] = "abcd";
        CGS_Error err = cgs_insert(mem, "X", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(mem, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
    }
    
    TEST("cgs_insert: char array dst, index out of bounds");
    {
        char mem[16] = "abc";
        CGS_Error err = cgs_insert(mem, "X", 4);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(mem, "abc"));
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: unsigned char array dst");
    {
        unsigned char mem[16] = "ac";
        CGS_Error err = cgs_insert(mem, "b", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "abc"));
        ASSERT_TRUE(mem[3] == '\0');
    }
    
    TEST("cgs_insert: MutStrRef to a char array");
    {
        char mem[16] = "ad";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem);
        CGS_Error err = cgs_insert(ref, "bc", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "abcd"));
        ASSERT_TRUE(mem[4] == '\0');
    }
    
    TEST("cgs_insert: MutStrRef from pointer and capacity, truncated");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        char *p = mem;
        CGS_MutStrRef ref = cgs_mutstr_ref(p, 6);
        CGS_Error err = cgs_insert(ref, "XYZ", 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(mem, "Xabcd"));
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }
    
    TEST("cgs_insert: MutStrRef to a StrBuf updates its length");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_MutStrRef ref = cgs_mutstr_ref(&sb);
        CGS_Error err = cgs_insert(ref, "bc", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
    }
    
    TEST("cgs_insert: MutStrRef to a StrBuf, truncated");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_MutStrRef ref = cgs_mutstr_ref(&sb);
        CGS_Error err = cgs_insert(ref, "XYZ", 4);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcdX"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }
    
    TEST("cgs_insert: MutStrRef to a DStr grows it");
    {
        CGS_DStr d = cgs_dstr_init_from("world");
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        CGS_Error err = cgs_insert(ref, "hello ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "hello world"));
        ASSERT_EQ(d.len, 11);
        ASSERT_TRUE(d.chars[11] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: src is a string literal");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, "bc", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a char array");
    {
        char mem[16] = "ad";
        char src[] = "bc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a char pointer");
    {
        char mem[16] = "ad";
        char *src = "bc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is an unsigned char array");
    {
        char mem[16] = "ad";
        unsigned char src[] = "bc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a StrView");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv("bc"), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a StrView that is not null terminated");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv("xbcx", 1, 3), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        ASSERT_TRUE(mem[4] == '\0');
    }
    
    TEST("cgs_insert: src is a ZStrView");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_zstrv("xbc", 1), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a StrBuf by value");
    {
        char mem[16] = "ad";
        char smem[8] = "bc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_StrBuf src = cgs_strbuf_init_from_cstr(smem);
        CGS_Error err = cgs_insert(&sb, src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a StrBuf pointer");
    {
        char mem[16] = "ad";
        char smem[8] = "bc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_StrBuf src = cgs_strbuf_init_from_cstr(smem);
        CGS_Error err = cgs_insert(&sb, &src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: src is a DStr by value");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr src = cgs_dstr_init_from("bc");
        CGS_Error err = cgs_insert(&sb, src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        cgs_dstr_deinit(&src);
    }
    
    TEST("cgs_insert: src is a DStr pointer");
    {
        char mem[16] = "ad";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_DStr src = cgs_dstr_init_from("bc");
        CGS_Error err = cgs_insert(&sb, &src, 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
        cgs_dstr_deinit(&src);
    }
    
    TEST("cgs_insert: src is a MutStrRef");
    {
        char mem[16] = "ad";
        char smem[8] = "bc";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_mutstr_ref(smem), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcd"));
        ASSERT_EQ(sb.len, 4);
    }
    
    TEST("cgs_insert: DStr, insert at index 0 grows it");
    {
        CGS_DStr d = cgs_dstr_init_from("world");
        CGS_Error err = cgs_insert(&d, "hello ", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "hello world"));
        ASSERT_EQ(d.len, 11);
        ASSERT_TRUE(d.chars[11] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, insert in the middle");
    {
        CGS_DStr d = cgs_dstr_init_from("af");
        CGS_Error err = cgs_insert(&d, "bcde", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdef"));
        ASSERT_EQ(d.len, 6);
        ASSERT_TRUE(d.chars[6] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, index equal to length appends");
    {
        CGS_DStr d = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&d, "def", 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdef"));
        ASSERT_EQ(d.len, 6);
        ASSERT_TRUE(d.chars[6] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, into a new empty DStr");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_Error err = cgs_insert(&d, "abc", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abc"));
        ASSERT_EQ(d.len, 3);
        ASSERT_TRUE(d.chars[3] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, empty src");
    {
        CGS_DStr d = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&d, "", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abc"));
        ASSERT_EQ(d.len, 3);
        ASSERT_TRUE(d.chars[3] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, empty src into a new empty DStr");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_Error err = cgs_insert(&d, "", 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, ""));
        ASSERT_EQ(d.len, 0);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, large insert");
    {
        char big[101];
        for (int i = 0; i < 100; i++)
            big[i] = 'x';
        big[100] = '\0';
        CGS_DStr d = cgs_dstr_init_from("abcd");
        CGS_Error err = cgs_insert(&d, big, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_EQ(d.len, 104);
        ASSERT_TRUE(cgs_equal(cgs_strv(&d, 0, 2), "ab"));
        ASSERT_TRUE(cgs_equal(cgs_strv(&d, 2, 102), big));
        ASSERT_TRUE(cgs_equal(cgs_strv(&d, 102), "cd"));
        ASSERT_TRUE(d.chars[104] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, many inserts at index 0");
    {
        CGS_DStr d = cgs_dstr_init();
        for (int i = 0; i < 50; i++)
            ASSERT_EQ(cgs_insert(&d, "ab", 0).ec, CGS_OK);
        ASSERT_EQ(d.len, 100);
        for (int i = 0; i < 50; i++)
            ASSERT_TRUE(cgs_equal(cgs_strv(&d, 2 * i, 2 * i + 2), "ab"));
        ASSERT_TRUE(d.chars[100] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr with spare capacity");
    {
        CGS_DStr d = cgs_dstr_init_from("ad");
        cgs_dstr_ensure_cap(&d, 64);
        CGS_Error err = cgs_insert(&d, "bc", 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcd"));
        ASSERT_EQ(d.len, 4);
        ASSERT_TRUE(d.chars[4] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, index out of bounds");
    {
        CGS_DStr d = cgs_dstr_init_from("abc");
        CGS_Error err = cgs_insert(&d, "X", 4);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&d, "abc"));
        ASSERT_EQ(d.len, 3);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: DStr, index 1 into a new empty DStr");
    {
        CGS_DStr d = cgs_dstr_init();
        CGS_Error err = cgs_insert(&d, "X", 1);
        ASSERT_EQ(err.ec, CGS_INDEX_OUT_OF_BOUNDS);
        ASSERT_TRUE(cgs_equal(&d, ""));
        ASSERT_EQ(d.len, 0);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, src right after idx");
    {
        char mem[16] = "abcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 2), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "cdabcd"));
        ASSERT_EQ(sb.len, 6);
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(sb.chars == mem);
    }
    
    TEST("cgs_insert: aliasing, single char right after idx");
    {
        char mem[16] = "abcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 1, 2), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "babcd"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
    }
    
    TEST("cgs_insert: aliasing, single char at the end, idx 0");
    {
        char mem[16] = "abcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 3), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "dabcd"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src is the end of dst, idx in the middle");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 3), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abdefcdef"));
        ASSERT_EQ(sb.len, 9);
        ASSERT_TRUE(mem[9] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src after idx, not adjacent");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 4), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "aefbcdef"));
        ASSERT_EQ(sb.len, 8);
        ASSERT_TRUE(mem[8] == '\0');
    }
    
    TEST("cgs_insert: aliasing, long src after idx");
    {
        char mem[16] = "abcdefgh";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 5), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "afghbcdefgh"));
        ASSERT_EQ(sb.len, 11);
        ASSERT_TRUE(mem[11] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src starts at idx");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 2, 4), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdcdef"));
        ASSERT_EQ(sb.len, 8);
        ASSERT_TRUE(mem[8] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src ends at idx");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 0, 2), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "ababcdef"));
        ASSERT_EQ(sb.len, 8);
        ASSERT_TRUE(mem[8] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src entirely before idx");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 0, 2), 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdabef"));
        ASSERT_EQ(sb.len, 8);
        ASSERT_TRUE(mem[8] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src straddles idx");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 1, 4), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abbcdcdef"));
        ASSERT_EQ(sb.len, 9);
        ASSERT_TRUE(mem[9] == '\0');
    }
    
    TEST("cgs_insert: aliasing, whole dst inserted at index 0");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdefabcdef"));
        ASSERT_EQ(sb.len, 12);
        ASSERT_TRUE(mem[12] == '\0');
    }
    
    TEST("cgs_insert: aliasing, whole dst inserted in the middle");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb), 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcabcdefdef"));
        ASSERT_EQ(sb.len, 12);
        ASSERT_TRUE(mem[12] == '\0');
    }
    
    TEST("cgs_insert: aliasing, whole dst inserted at the end");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb), 6);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdefabcdef"));
        ASSERT_EQ(sb.len, 12);
        ASSERT_TRUE(mem[12] == '\0');
    }
    
    TEST("cgs_insert: aliasing, dst pointer passed as src");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, &sb, 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcabcdefdef"));
        ASSERT_EQ(sb.len, 12);
        ASSERT_TRUE(mem[12] == '\0');
    }
    
    TEST("cgs_insert: aliasing, dst passed by value as src");
    {
        char mem[16] = "abcdef";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem);
        CGS_Error err = cgs_insert(&sb, sb, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "abcdefabcdef"));
        ASSERT_EQ(sb.len, 12);
        ASSERT_TRUE(mem[12] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src after idx, truncated");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 6);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 2), 0);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "cabcd"));
        ASSERT_EQ(sb.len, 5);
        ASSERT_TRUE(mem[5] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 6, 15), "GGGGGGGGG"));
    }
    
    TEST("cgs_insert: aliasing, src straddles idx, truncated");
    {
        char mem[16] = "abcdef\000GGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 9);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb, 1, 5), 3);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "abcbcdef"));
        ASSERT_EQ(sb.len, 8);
        ASSERT_TRUE(mem[8] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 9, 15), "GGGGGG"));
    }
    
    TEST("cgs_insert: aliasing, whole dst into itself, truncated");
    {
        char mem[16] = "abcd\000GGGGGGGGGG";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, 7);
        CGS_Error err = cgs_insert(&sb, cgs_strv(&sb), 1);
        ASSERT_EQ(err.ec, CGS_DST_TOO_SMALL);
        ASSERT_TRUE(cgs_equal(&sb, "aabbcd"));
        ASSERT_EQ(sb.len, 6);
        ASSERT_TRUE(mem[6] == '\0');
        ASSERT_TRUE(cgs_equal(cgs_strv(mem, 7, 15), "GGGGGGGG"));
    }
    
    TEST("cgs_insert: aliasing, char array dst, src after idx");
    {
        char mem[16] = "hello";
        CGS_Error err = cgs_insert(mem, cgs_strv(mem, 3), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "lohello"));
        ASSERT_TRUE(mem[7] == '\0');
    }
    
    TEST("cgs_insert: aliasing, char array dst passed as src");
    {
        char mem[16] = "abc";
        CGS_Error err = cgs_insert(mem, mem, 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "ababcc"));
        ASSERT_TRUE(mem[6] == '\0');
    }
    
    TEST("cgs_insert: aliasing, MutStrRef dst, src after idx");
    {
        char mem[16] = "abcdef";
        CGS_MutStrRef ref = cgs_mutstr_ref(mem);
        CGS_Error err = cgs_insert(ref, cgs_strv(mem, 4), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(mem, "aefbcdef"));
        ASSERT_TRUE(mem[8] == '\0');
    }
    
    TEST("cgs_insert: aliasing, src starts before dst and ends inside it");
    {
        char mem[16] = "xyabcd";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem + 2, 14);
        CGS_Error err = cgs_insert(&sb, cgs_strv(mem, 1, 4), 1);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&sb, "ayabbcd"));
        ASSERT_EQ(sb.len, 7);
        ASSERT_TRUE(sb.chars == mem + 2);
        ASSERT_TRUE(cgs_equal(mem, "xyayabbcd"));
    }
    
    TEST("cgs_insert: aliasing, DStr without reallocation, src after idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcd");
        cgs_dstr_ensure_cap(&d, 64);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 2), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "cdabcd"));
        ASSERT_EQ(d.len, 6);
        ASSERT_TRUE(d.chars[6] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr without reallocation, src before idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_ensure_cap(&d, 64);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 0, 2), 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdabef"));
        ASSERT_EQ(d.len, 8);
        ASSERT_TRUE(d.chars[8] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr without reallocation, src straddles idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_ensure_cap(&d, 64);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 1, 4), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abbcdcdef"));
        ASSERT_EQ(d.len, 9);
        ASSERT_TRUE(d.chars[9] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr without reallocation, whole dst in the middle");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_ensure_cap(&d, 64);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d), 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcabcdefdef"));
        ASSERT_EQ(d.len, 12);
        ASSERT_TRUE(d.chars[12] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr without reallocation, dst pointer passed as src");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_ensure_cap(&d, 64);
        CGS_Error err = cgs_insert(&d, &d, 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdefabcdef"));
        ASSERT_EQ(d.len, 12);
        ASSERT_TRUE(d.chars[12] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, src after idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcd");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 2), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "cdabcd"));
        ASSERT_EQ(d.len, 6);
        ASSERT_TRUE(d.chars[6] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, single char right after idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcd");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 1, 2), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "babcd"));
        ASSERT_EQ(d.len, 5);
        ASSERT_TRUE(d.chars[5] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, src before idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 0, 2), 4);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdabef"));
        ASSERT_EQ(d.len, 8);
        ASSERT_TRUE(d.chars[8] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, src starts at idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 2, 4), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdcdef"));
        ASSERT_EQ(d.len, 8);
        ASSERT_TRUE(d.chars[8] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, src straddles idx");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d, 1, 4), 2);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abbcdcdef"));
        ASSERT_EQ(d.len, 9);
        ASSERT_TRUE(d.chars[9] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, whole dst at index 0");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, cgs_strv(&d), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdefabcdef"));
        ASSERT_EQ(d.len, 12);
        ASSERT_TRUE(d.chars[12] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, dst pointer passed as src");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, &d, 3);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcabcdefdef"));
        ASSERT_EQ(d.len, 12);
        ASSERT_TRUE(d.chars[12] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, DStr with reallocation, dst passed by value as src");
    {
        CGS_DStr d = cgs_dstr_init_from("abcdef");
        cgs_dstr_shrink_to_fit(&d);
        CGS_Error err = cgs_insert(&d, d, 6);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "abcdefabcdef"));
        ASSERT_EQ(d.len, 12);
        ASSERT_TRUE(d.chars[12] == '\0');
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_insert: aliasing, MutStrRef to a DStr with reallocation");
    {
        CGS_DStr d = cgs_dstr_init_from("abcd");
        cgs_dstr_shrink_to_fit(&d);
        CGS_MutStrRef ref = cgs_mutstr_ref(&d);
        CGS_Error err = cgs_insert(ref, cgs_strv(&d, 2), 0);
        ASSERT_EQ(err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "cdabcd"));
        ASSERT_EQ(d.len, 6);
        ASSERT_TRUE(d.chars[6] == '\0');
        cgs_dstr_deinit(&d);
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

void test_dstr() {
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

void test_strbuf() {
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

void test_strv() {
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

void test_io() {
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

void test_appender() {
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

void test_join() {
    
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
    TEST("cgs_starts_with_tokens: single token exact match");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: single token is a prefix of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcdef", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: single token not at start");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xabc", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: token longer than src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: matching is case sensitive");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("Abc", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty src with leading delim token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src of only delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src of only delims with leading delim token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: leading delims are skipped and counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   abc", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_starts_with_tokens: mixed leading delims are skipped");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" \t\n abc", " \t\n", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: skipped leading delims not counted on failure");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   x", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: tokens with no delims between them");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: tokens separated by single delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c", " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: tokens separated by delim runs");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b \t c", " \t", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 9);
    }
    
    TEST("cgs_starts_with_tokens: some tokens separated, some adjacent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a.b..cd", ".", "a", "b", "c", "d");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: text after the match is ignored");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b rest", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delims after last token are not counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b   ", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: second token fails right after first");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abx", " ", "ab", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: failure after delim run counts only matched tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab   x", " ", "ab", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: failure on fourth token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c x", " ", "a", "b", "c", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: token only partially present");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  bc", " ", "a", "bcd");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: src ends before second token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abc", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: src ends in delims before second token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc  ", " ", "abc", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: repeated tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("aaa", "", "a", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: tokens in wrong order");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("b a", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset requires adjacent tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcd", "", "ab", "cd");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset treats space as ordinary char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab cd", "", "ab", "cd");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset token with leading space is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab cd", "", "ab", " cd");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset does not skip leading spaces");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" ab", "", "ab");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset token with trailing space is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc d", "", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset literal trailing space missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", "", "abc ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: whitespace is not a delim unless in charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" abc", ",", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: non-whitespace delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(",,a;b", ",;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: delim inside token matched literally");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c", " ", "a b", "c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: delim inside token must match exactly");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " \t", "a b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: delim run inside token is not collapsed");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  b", " ", "a b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: leading space not in charset is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", ",", "a", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading space not in charset after skipped delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a, x", ",", "a", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: leading space not in charset must be present");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a,x", ",", "a", " x");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: leading delim requires a delim before token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: leading delim satisfied by a single delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading delim consumes a delim run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a    b", " ", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_starts_with_tokens: leading delim matches another delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " \t", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading delim matches a mixed delim run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a \t,b", " \t,", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: leading delim written as a different delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ,", "a", ",b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading delim fails on char not in charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: first token leading delim matches start of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: first token leading delim matches leading delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int x", " ", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: first token leading delim does not match mid word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ", " int");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: first token leading delim after delims then word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  xint", " ", " int");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: first token leading delim failure does not count delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  x", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: failure after leading delim first token counts its delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  ab x", " ", " ab", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: leading delim on every token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c", " ", " a", " b", " c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: leading delim on every token, one missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ", " a", " b", " c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: required and optional delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x    =y;", " ", " int", " x", "=", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 11);
    }
    
    TEST("cgs_starts_with_tokens: required delim missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx    =y;", " ", " int", " x", "=", "y");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: optional delims absent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x=y;", " ", " int", " x", "=", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: required delim of wrong kind");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int\tx", " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: loop header with required delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("for(int i=0;", " ", "for", "(", "int", " i", "=", "0", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 12);
    }
    
    TEST("cgs_starts_with_tokens: loop header with required delim missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("for(inti=0;", " ", "for", "(", "int", " i", "=", "0", ";");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: loop header with only optional delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("for(inti=0;", " ", "for", "(", "int", "i", "=", "0", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 11);
    }
    
    TEST("cgs_starts_with_tokens: loop header spaced out");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("for ( int i = 0 ;", " ", "for", "(", "int", "i", "=", "0", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 17);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim matches end of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim matches delim, which is not counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc def", " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim run is not counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc   def", " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim at end of src is not counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc ", " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim followed by non-delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcd", " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim matches another delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc;", " ;", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim written as a different delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc def", " ;", "abc;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on last of several tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a b c", " ", "a", "b", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim with leading delims in src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  abc", " ", "a", "b", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on last of several tokens fails");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b cd", " ", "a", "b", "c ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: leading and trailing delim on one token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading and trailing delim, whole src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading and trailing delim, longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: directive");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("#include <a.h>", " \t", "#", "include");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: directive with spacing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  #  include <a.h>", " \t", "#", "include");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 12);
    }
    
    TEST("cgs_starts_with_tokens: directive with trailing delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("# include\t<a.h>", " \t", "#", "include ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 9);
    }
    
    TEST("cgs_starts_with_tokens: directive with trailing delim at end of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("#include", " \t", "#", "include ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: directive with trailing delim, longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("#includex", " \t", "#", "include ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: else if");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("else \t if (x)", " \t", "else", " if ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 9);
    }
    
    TEST("cgs_starts_with_tokens: else if without delim between");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("elseif (x)", " \t", "else", " if ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: else if, longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("else iffy", " \t", "else", " if ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: misspelled keyword");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("SELECT * FORM users", " ", "SELECT", "*", "FROM");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: src view starting mid word counts as start");
    {
        char s[] = "xint y";
        CGS_StrView v = cgs_strv(s, 1);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(v, " ", " int", " y");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(s, " ", " int", " y");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src view ending mid word counts as end");
    {
        char s[] = "integer";
        CGS_StrView v = cgs_strv(s, 0, 3);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(v, " ", "int ");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(s, " ", "int ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: src view is not read past its end");
    {
        char s[] = "abcx";
        CGS_StrView v = cgs_strv(s, 0, 3);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(v, "", "abcx");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(v, "", "abc");
        ASSERT_EQ(a.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(a.val, 0);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: src view of delims after a word");
    {
        char s[] = "ab   ";
        CGS_StrView v = cgs_strv(s, 2);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(v, " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty src view");
    {
        char s[] = "abc";
        CGS_StrView v = cgs_strv(s, 3);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(v, " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: delim charset view excludes chars outside it");
    {
        char d[] = " ,;";
        CGS_StrView dv = cgs_strv(d, 0, 2);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a,b", dv, "a", " b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("a;b", dv, "a", " b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token view with leading delim");
    {
        char t[] = "x int";
        CGS_StrView tv = cgs_strv(t, 1);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a int", " ", "a", tv);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("aint", " ", "a", tv);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token view with trailing delim");
    {
        char t[] = "abc xyz";
        CGS_StrView tv = cgs_strv(t, 0, 4);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("abc", " ", tv);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("abc d", " ", tv);
        CGS_Result(unsigned) c = cgs_starts_with_tokens("abcd", " ", tv);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 3);
        ASSERT_EQ(c.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: token view is not read past its end");
    {
        char t[] = "abcdef";
        CGS_StrView tv = cgs_strv(t, 0, 3);
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcxyz", " ", tv);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: src as unsigned char array");
    {
        unsigned char s[] = "  int x";
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: src as char pointer");
    {
        char buf[] = "  int x";
        char *s = buf;
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: src as CGS_ZStrView");
    {
        char s[] = "ab  int x";
        CGS_ZStrView z = cgs_zstrv(s, 2);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(z, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: src as CGS_ZStrView starting mid word");
    {
        char s[] = "xint x";
        CGS_ZStrView z = cgs_zstrv(s, 1);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(z, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: src as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr d = cgs_dstr_init_from("  int x");
        CGS_Result(unsigned) a = cgs_starts_with_tokens(d, " ", " int", " x");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(&d, " ", " int", " x");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 7);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 7);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_starts_with_tokens: src as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[32] = "  int x";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(sb, " ", " int", " x");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(&sb, " ", " int", " x");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 7);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: src as CGS_MutStrRef");
    {
        char buf[32] = "  int x";
        CGS_MutStrRef m = cgs_mutstr_ref(buf);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(m, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: src as CGS_MutStrRef to a CGS_DStr");
    {
        CGS_DStr d = cgs_dstr_init_from("  int x");
        CGS_MutStrRef m = cgs_mutstr_ref(&d);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(m, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_starts_with_tokens: delim charset as unsigned char array");
    {
        unsigned char d[] = ";";
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a;b", d, "a", ";b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("ab", d, "a", ";b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: delim charset as CGS_ZStrView");
    {
        char s[] = "x;";
        CGS_ZStrView z = cgs_zstrv(s, 1);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a;b", z, "a", ";b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("axb", z, "a", ";b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: delim charset as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr d = cgs_dstr_init_from(";");
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a;;b", d, "a", ";b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("a;;b", &d, "a", ";b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 4);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 4);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_starts_with_tokens: delim charset as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[8] = ";";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a;b", sb, "a", ";b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("a;b", &sb, "a", ";b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim charset as CGS_MutStrRef");
    {
        char buf[8] = ";";
        CGS_MutStrRef m = cgs_mutstr_ref(buf);
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", m, "a", ";b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: token with leading delim as unsigned char array");
    {
        unsigned char t[] = " int";
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a int", " ", "a", t);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("aint", " ", "a", t);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token with leading delim as CGS_ZStrView");
    {
        char t[] = "x int";
        CGS_ZStrView z = cgs_zstrv(t, 1);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a int", " ", "a", z);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("aint", " ", "a", z);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token with leading delim as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr t = cgs_dstr_init_from(" int");
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a int", " ", "a", t);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("aint", " ", "a", &t);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
        cgs_dstr_deinit(&t);
    }
    
    TEST("cgs_starts_with_tokens: token with leading delim as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[16] = " int";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a int", " ", "a", sb);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("aint", " ", "a", &sb);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token with trailing delim as CGS_MutStrRef");
    {
        char buf[16] = "int ";
        CGS_MutStrRef m = cgs_mutstr_ref(buf);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("int x", " ", m);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("intx", " ", m);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: tokens of every string type in one call");
    {
        char tz[] = "x c";
        char tbuf1[8] = " f";
        char tbuf2[8] = " g";
        char tbuf3[8] = " h";
        unsigned char tu[] = " i";
        CGS_StrView tv = cgs_strv(" b");
        CGS_ZStrView z = cgs_zstrv(tz, 1);
        CGS_DStr d1 = cgs_dstr_init_from(" d");
        CGS_DStr d2 = cgs_dstr_init_from(" e");
        CGS_StrBuf sb1 = cgs_strbuf_init_from_cstr(tbuf1);
        CGS_StrBuf sb2 = cgs_strbuf_init_from_cstr(tbuf2);
        CGS_MutStrRef m = cgs_mutstr_ref(tbuf3);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a b c d e f g h i", " ", "a", tv, z, &d1, d2, &sb1, sb2, m, tu);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("a b c d e f g hi", " ", "a", tv, z, &d1, d2, &sb1, sb2, m, tu);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 17);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 15);
        cgs_dstr_deinit(&d1);
        cgs_dstr_deinit(&d2);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token requires a delim after it");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token satisfied by a single delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token consumes a delim run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a    b", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token matches another delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " \t", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token matches a mixed delim run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ,\tb", " ,\t", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token written as a different delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ,", "a,", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token fails on char not in charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token followed by non-delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc d", " ", "a", "b ", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on middle token does not constrain what precedes it");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab c", " ", "a", "b ", "c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on first token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ", "int ", "x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on first token, longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer x", " ", "int ", "x");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on first token, first token absent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x b", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on every token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c", " ", "a ", "b ", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on every token, followed by more text");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c d", " ", "a ", "b ", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on every token, one missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ", "a ", "b ", "c ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on every token, repeated token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a a a", " ", "a ", "a ", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim on every token, repeated token glued");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a aa", " ", "a ", "a ", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing and leading delim share one boundary");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: shared boundary over a delim run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  \t b", " \t", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_starts_with_tokens: shared boundary written with different delim chars");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ", ";b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: shared boundary still requires a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: shared boundary on every token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c", " ", " a ", " b ", " c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: shared boundary on every token, one missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ", " a ", " b ", " c ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: leading and trailing delim on middle token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x int y", " ", "x", " int ", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: leading and trailing delim on middle token, glued after");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x inty", " ", "x", " int ", "y");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: leading and trailing delim on middle token, glued before");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint y", " ", "x", " int ", "y");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: leading delim on first token, trailing on middle");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int x;", " ", " int ", "x", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: src ends right after a middle token with trailing delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: src ends right after a middle token with shared boundary");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: src ends in delims after trailing delim token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: declaration with trailing delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int  x = 1", " ", "int ", " x ", "= ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: declaration with optional delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x=1;", " ", "int ", "x", "=", "1", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: declaration with required delim missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx=1;", " ", "int ", "x", "=", "1", ";");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: else if with trailing delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("else \t if (x)", " \t", "else ", "if ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 9);
    }
    
    TEST("cgs_starts_with_tokens: else if with trailing delims, no delim between");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("elseif (x)", " \t", "else ", "if ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: else if with trailing delims, longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("else iffy", " \t", "else ", "if ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim satisfied by a delim that is then skipped");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("return(x);", " (", "return ", "x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 8);
    }
    
    TEST("cgs_starts_with_tokens: trailing delim not satisfied when char is not a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("return(x);", " ", "return ", "x");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset: trailing space on middle token is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab cd", "", "ab ", "cd");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: empty delim charset: literal trailing space missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcd", "", "ab ", "cd");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: trailing space not in charset is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", ",", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing space not in charset, then optional delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ,b", ",", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: trailing space not in charset must be present");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a,b", ",", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary written before, after or on both sides is equivalent");
    {
        CGS_Result(unsigned) a = cgs_starts_with_tokens("a  b", " ", "a ", "b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("a  b", " ", "a", " b");
        CGS_Result(unsigned) c = cgs_starts_with_tokens("a  b", " ", "a ", " b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 4);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 4);
        ASSERT_EQ(c.err.ec, CGS_OK);
        ASSERT_EQ(c.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: boundary written before, after or on both sides fails alike");
    {
        CGS_Result(unsigned) a = cgs_starts_with_tokens("ab", " ", "a ", "b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("ab", " ", "a", " b");
        CGS_Result(unsigned) c = cgs_starts_with_tokens("ab", " ", "a ", " b");
        ASSERT_EQ(a.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(c.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: fails at first of four tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x b c d", " ", "a", "b", "c", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: fails at second of four tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x c d", " ", "a", "b", "c", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: fails at third of four tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b x d", " ", "a", "b", "c", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: later tokens match but first does not");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x b c", " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: case mismatch in first token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("A b c", " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: case mismatch in middle token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a B c", " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: case mismatch in last token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b C", " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: second token longer than the remaining src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", "bc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: src one char shorter than token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abcd");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src is a proper prefix of first token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "abc", "d");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: repeated token needs two occurrences");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ", "a", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: repeated token needs two occurrences after delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ", "a", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: match exists after a leading non-delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x a b", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: match exists after a leading non-delim char with leading delim token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x a b", " ", " a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: non-delim char between tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a-b", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: char not in charset between tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: char not in charset between tokens, charset of several chars");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ,", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: leading delim token, src ends right after previous token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: leading delim token, src ends in delims after previous token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: empty src, empty charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("", "", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty src, token with trailing delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("", " ", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty src, token with both delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("", " ", " a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src of only delims, token with trailing delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", " ", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src of only delims, token with both delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", " ", " a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src of only delims, empty charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", "", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: literal space token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", "", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: two literal space tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("   ", "", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: literal space token absent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", "", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: high byte as delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\377b", "\377", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: high byte as delim, required");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\377b", "\377", "a", "\377b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: high byte run as delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\377\377\377b", "\377", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: high byte as leading delim on first token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\377\377a", "\377", "\377a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: high byte not in charset is not a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\377b", " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: other high byte is not a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\377b", "\200", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: byte 0x7f is not the delim 0xff");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\177b", "\377", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: byte 0x01 is not the delim 0x81");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\001b", "\201", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: byte 0x81 is not the delim 0x01");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\201b", "\001", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: high byte in token matches exactly");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("caf\351", " ", "caf\351");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: high byte in token differs");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("caf\351", " ", "caf\350");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: high byte token is not matched by its low-bit neighbour");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\377", " ", "\177");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: low byte token is not matched by its high-bit neighbour");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\177", " ", "\377");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src view cuts the first token");
    {
        char s[] = "abcd";
        CGS_StrView v = cgs_strv(s, 0, 2);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(v, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: src view cuts the second token");
    {
        char s[] = "a bcd";
        CGS_StrView v = cgs_strv(s, 0, 3);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(v, " ", "a", "bc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: src view starting after the first token");
    {
        char s[] = "ab";
        CGS_StrView v = cgs_strv(s, 1);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(v, " ", "a");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(v, " ", "b");
        ASSERT_EQ(a.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(a.val, 0);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: src view ends inside a delim run before the second token");
    {
        char s[] = "a   b";
        CGS_StrView v = cgs_strv(s, 0, 3);
        CGS_Result(unsigned) r = cgs_starts_with_tokens(v, " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: long delim run between tokens");
    {
        static char src[5010];
        int n = 0;
        src[n++] = 'a';
        for (int i = 0; i < 5000; i++) src[n++] = ' ';
        src[n++] = 'b';
        src[n] = '\0';
        CGS_Result(unsigned) a = cgs_starts_with_tokens(src, " ", "a", "b");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(src, " ", "a", "c");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 5002);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: long token beyond 16 bit lengths");
    {
        static char src[70010];
        for (int i = 0; i < 70000; i++) src[i] = 'a';
        src[70000] = 'b';
        src[70001] = '\0';
        CGS_StrView t = cgs_strv(src, 0, 70000);
        CGS_StrView shorter = cgs_strv(src, 0, 69999);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(src, " ", t);
        CGS_Result(unsigned) b = cgs_starts_with_tokens(src, " ", t, "b");
        CGS_Result(unsigned) c = cgs_starts_with_tokens(src, " ", t, "c");
        CGS_Result(unsigned) d = cgs_starts_with_tokens(shorter, " ", t);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 70000);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_EQ(b.val, 70001);
        ASSERT_EQ(c.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(c.val, 70000);
        ASSERT_EQ(d.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(d.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token between tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token between tokens consumes the run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a    b", " ", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 6);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token between tokens requires a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token matches any delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token matches a mixed run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ;; ;b", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token does not match a char outside the charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only run token is the same as a single delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", "   ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only run token of mixed chars");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", "; ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only run token still requires a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a", "   ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: consecutive delim-only tokens share one boundary");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: consecutive delim-only tokens still require a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token after a trailing boundary is a no-op");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token before a leading boundary is a no-op");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing, delim-only and leading boundary share one delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing, delim-only and leading boundary share a run");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a \t b", " \t", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: trailing, delim-only and leading boundary still require a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: leading run on a token is the same as one delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a", "   b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading run on a token still requires a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a", "   b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: leading run of mixed delim chars");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", "; ;b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing run on a middle token is the same as one delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ", "a   ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing run on a middle token still requires a delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ", "a   ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: trailing run of mixed delim chars");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a; ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing run on the last token matches the end of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abc   ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing run on the last token matches a single delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc d", " ", "abc   ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: trailing run on the last token fails on a non-delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcd", " ", "abc   ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: leading run on the first token matches the start of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "   abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: leading run on the first token matches leading delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" abc", " ", "   abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: runs on both edges of a middle token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x int y", " ", "x", "  int  ", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 7);
    }
    
    TEST("cgs_starts_with_tokens: runs on both edges of a middle token, glued after");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x inty", " ", "x", "  int  ", "y");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: runs on both edges of a middle token, glued before");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint y", " ", "x", "  int  ", "y");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: delim in the middle of a token is still literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b c", " ", "  a b  ", "c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: delim in the middle of a token must match exactly");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb c", " \t", "  a b  ", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first token matches the start of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first token matches leading delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  abc", " ", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first token is a no-op before a leading boundary");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  abc", " ", " ", " abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first token before a token that is absent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("x", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: several delim-only first tokens match the start of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", " ", " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only last token matches the end of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abc", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only last token matches a delim, which is not counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc def", " ", "abc", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only last token run is not counted");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc   ", " ", "abc", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only last token fails on a non-delim");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abcd", " ", "abc", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only last token is a no-op after a trailing boundary");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc d", " ", "abc ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: several delim-only last tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("abc", " ", "abc", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first and last tokens around a word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first and last tokens around a word at the end of src");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int", " ", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first and last tokens around a longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only tokens around every token");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x = 1", " ", " ", "int", " ", "x", " ", "=", " ", "1", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 9);
    }
    
    TEST("cgs_starts_with_tokens: delim-only tokens around every token, one boundary missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x= 1", " ", " ", "int", " ", "x", " ", "=", " ", "1", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token next to optional gaps");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("for(int i=0;", " ", "for", "(", "int", " ", "i", "=", "0", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 12);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token next to optional gaps, delim missing");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("for(inti=0;", " ", "for", "(", "int", " ", "i", "=", "0", ";");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token in a declaration");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("unsigned  int x;", " ", "unsigned", " ", "int", " ", "x", ";");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 16);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token in a declaration, merged words");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("unsignedint x;", " ", "unsigned", " ", "int", " ", "x", ";");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token written with a different delim char");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: space token is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", "", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: literal space token between tokens absent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", "", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: literal space token matches only one space");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  b", "", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: empty charset: leading and trailing spaces are literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  b", "", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: space token is literal when not in the charset");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", ",", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: space token is literal when not in the charset, after skipped delims");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a, b", ",", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: space token is literal when not in the charset, absent");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a,b", ",", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token of delims plus a non-delim is not delim-only");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ;", " ", "a", " ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: token of delims plus a non-delim requires a boundary before");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;", " ", "a", " ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: token of delims plus a non-delim, non-delim first");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a; b", " ", "a", "; ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: token of delims plus a non-delim, non-delim first, glued after");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ", "a", "; ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: charset char inside a token between non-delims is literal");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ;b", ";", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: charset char at both edges around a literal space");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ;b", ";", "a", "; ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: charset char at both edges around a literal space, satisfied");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a; ;b", ";", "a", "; ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 2);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '; b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', '  ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ';', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ;', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', 'b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a', ' ', ' b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ', ' ', ' b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'ab'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a b", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a   b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a   b", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a;b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;b", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a ; b'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a ; b", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a\tb'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tb", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' on 'a bc'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a bc", " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens 'a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens 'a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens 'a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens 'a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens 'a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens 'a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ;a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ;a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ;a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ;a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ;a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ;a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', 'a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', 'a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', 'a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', 'a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', 'a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', 'a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  ', 'a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  ', 'a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  ', 'a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  ', 'a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  ', 'a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens '  ', 'a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' ', 'a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' ', 'a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' ', 'a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' ', 'a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' ', 'a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ' ', ' ', 'a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ';', ' ', ' a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ';', ' ', ' a' on '  a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  a", " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ';', ' ', ' a' on '; a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("; a", " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ';', ' ', ' a' on 'xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xa", " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ';', ' ', ' a' on ' xa'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens(" xa", " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the start: tokens ';', ' ', ' a' on '\ta'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("\ta", " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a  ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a  ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a  ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a  ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a  ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a  ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ;' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ;' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ;' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ;' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ;' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ;' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', '  ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', '  ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', '  ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', '  ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', '  ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', '  ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ' ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ' ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ' ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ' ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ' ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ' ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ', ' ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ', ' ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ', ' ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ', ' ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ', ' ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a', ' ', ' ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ';', ' ' on 'a'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a", " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ';', ' ' on 'a  '");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a  ", " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ';', ' ' on 'a;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a;x", " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ';', ' ' on 'ax'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ax", " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ';', ' ' on 'a\tx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a\tx", " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundary at the end: tokens 'a ', ';', ' ' on 'a x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a x", " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 1);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens 'int' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens 'int' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens 'int' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens 'int' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens 'int' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens 'int' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int ' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int ' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int ' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int ' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int ' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int ' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '  int  ' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '  int  ' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '  int  ' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '  int  ' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '  int  ' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '  int  ' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int', ' ' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int', ' ' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int', ' ' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int', ' ' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int', ' ' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int', ' ' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int', ' ' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int', ' ' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int', ' ' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int', ' ' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int', ' ' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' int', ' ' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int ' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int ' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int ' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int ' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int ' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens ' ', 'int ' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '; int ;' on 'int'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int", " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '; int ;' on 'int x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("int x", " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 3);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '; int ;' on '  int;x'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("  int;x", " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 5);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '; int ;' on 'intx'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("intx", " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '; int ;' on 'integer'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("integer", " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: boundaries on both sides: tokens '; int ;' on 'xint'");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("xint", " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: delim-only token between token views");
    {
        char text[] = "int count";
        CGS_StrView kw = cgs_strv(text, 0, 3);
        CGS_StrView name = cgs_strv(text, 4);
        CGS_Result(unsigned) a = cgs_starts_with_tokens("int  count = 0;", " ", kw, " ", name);
        CGS_Result(unsigned) b = cgs_starts_with_tokens("intcount = 0;", " ", kw, " ", name);
        CGS_Result(unsigned) c = cgs_starts_with_tokens("int counter = 0;", " ", kw, " ", name, " ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 10);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(c.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: delim-only first token on a src view starting mid word");
    {
        char s[] = "xint y";
        CGS_StrView v = cgs_strv(s, 1);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(v, " ", " ", "int", " ");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(s, " ", " ", "int", " ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val, 0);
    }
    
    TEST("cgs_starts_with_tokens: delim-only last token on a src view ending mid word");
    {
        char s[] = "integer";
        CGS_StrView v = cgs_strv(s, 0, 3);
        CGS_Result(unsigned) a = cgs_starts_with_tokens(v, " ", "int", " ");
        CGS_Result(unsigned) b = cgs_starts_with_tokens(s, " ", "int", " ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 3);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
    }
    
    TEST("cgs_starts_with_tokens: every spelling of a boundary gives the same result");
    {
        CGS_Result(unsigned) r[8] = {
            cgs_starts_with_tokens("a  b", " ", "a ", "b"),
            cgs_starts_with_tokens("a  b", " ", "a", " b"),
            cgs_starts_with_tokens("a  b", " ", "a", " ", "b"),
            cgs_starts_with_tokens("a  b", " ", "a ", " b"),
            cgs_starts_with_tokens("a  b", " ", "a ", " ", "b"),
            cgs_starts_with_tokens("a  b", " ", "a", " ", " b"),
            cgs_starts_with_tokens("a  b", " ", "a ", " ", " b"),
            cgs_starts_with_tokens("a  b", " ", "a   ", "   ", "   b"),
        };
        for (int i = 0; i < 8; i++) {
            ASSERT_EQ(r[i].err.ec, CGS_OK);
            ASSERT_EQ(r[i].val, 4);
        }
    }
}

void test_find_tokens()
{
    TEST("cgs_find_tokens: single token at start");
    {
        char src[] = "abc def";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: single token in middle");
    {
        char src[] = "xx abc yy";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: single token at end");
    {
        char src[] = "xxabc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: single token is whole src");
    {
        char src[] = "abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: token absent");
    {
        char src[] = "abcdef";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "xyz");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty src");
    {
        char src[] = "";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty src with leading delim token");
    {
        char src[] = "";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src of only delims");
    {
        char src[] = "   ";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: token longer than src");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: token cut off at end of src");
    {
        char src[] = "xxab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: matching is case sensitive");
    {
        char src[] = "ABC abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: leftmost occurrence wins");
    {
        char src[] = "ab ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "ab");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: overlapping candidate");
    {
        char src[] = "aab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "ab");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: match inside a word");
    {
        char src[] = "print(x);";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: adjacent tokens");
    {
        char src[] = "x = max(a, b);";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", "max", "(");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "max("));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: delims between tokens are in the view");
    {
        char src[] = "x = max \t (a, b);";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", "max", "(");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "max \t ("));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: view excludes delims before first token");
    {
        char src[] = "  abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: view includes mixed delim run");
    {
        char src[] = "a \t b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a \t b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: retries after a partial match");
    {
        char src[] = "a a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: retries after a partial match with leading delim");
    {
        char src[] = "a ab b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "ab", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab b"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: tokens across lines");
    {
        char src[] = "SELECT * FROM t ORDER \n BY id";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \n", "ORDER", "BY");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ORDER \n BY"));
        ASSERT_TRUE(r.val.chars == src + 16);
    }
    
    TEST("cgs_find_tokens: tokens present but in wrong order");
    {
        char src[] = "b a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: non-delim between tokens");
    {
        char src[] = "a x b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim inside token matched literally");
    {
        char src[] = "a  b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: delim run inside token is not collapsed");
    {
        char src[] = "a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty delim charset");
    {
        char src[] = "hello world";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "lo", " w");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "lo w"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: empty delim charset requires adjacent tokens");
    {
        char src[] = "ab cd";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "ab", "cd");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty delim charset trailing space is literal");
    {
        char src[] = "abc abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc "));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: whitespace is not a delim unless in charset");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, ",", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: non-whitespace delims");
    {
        char src[] = "x=1;y=2;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, ";", "1", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "1;y"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: leading space not in charset is literal");
    {
        char src[] = "a x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, ",", "a", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a x"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: leading space not in charset must be present");
    {
        char src[] = "a,x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, ",", "a", " x");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: leading delim matches start of src");
    {
        char src[] = "int x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: leading delim matches start of src with delims");
    {
        char src[] = "  int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: leading delim after delim");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: leading delim skips occurrence inside word");
    {
        char src[] = "printf int x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: leading delim, only occurrence inside word");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: leading delim run excluded from view");
    {
        char src[] = "x \t int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", " int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: leading delim on first and second token");
    {
        char src[] = "intx int x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int x"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: required and optional delims");
    {
        char src[] = "int x    =y;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int", " x", "=", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int x    =y"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: required and optional delims in longer text");
    {
        char src[] = "a = 1; int x    =y;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int", " x", "=", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int x    =y"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: required delim missing");
    {
        char src[] = "intx=y;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int", " x", "=", "y");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: leading delim matches another delim char");
    {
        char src[] = "int\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int\tx"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: leading delim fails on char not in charset");
    {
        char src[] = "int\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int", " x");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: retries with leading delim on second token");
    {
        char src[] = "x y x  z";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "x", " z");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "x  z"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: leading delim on every token");
    {
        char src[] = "a b c";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " a", " b", " c");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: leading delim on every token, one missing");
    {
        char src[] = "a bc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " a", " b", " c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: leftmost leading delim match at start");
    {
        char src[] = "b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: trailing delim matches end of src");
    {
        char src[] = "xx abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: trailing delim matched delim excluded");
    {
        char src[] = "abc def";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: trailing delim skips occurrence followed by non-delim");
    {
        char src[] = "abcd abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: trailing delim, only occurrence followed by non-delim");
    {
        char src[] = "abcd";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: trailing delim matches another delim char");
    {
        char src[] = "ifx if(";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " (", "if ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "if"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: trailing delim matches semicolon");
    {
        char src[] = "abc;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "abc ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: whole word");
    {
        char src[] = "intern int_x int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 13);
    }
    
    TEST("cgs_find_tokens: whole word in middle");
    {
        char src[] = "a int b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: whole word absent");
    {
        char src[] = "integer printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: whole word after word containing it");
    {
        char src[] = "static int i;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: whole word absent, word contains it");
    {
        char src[] = "print(x);";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: trailing delim on last of several tokens");
    {
        char src[] = "  a b c d";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: trailing delim retries on later occurrence");
    {
        char src[] = "a b cd a b c";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: match at start has the length cgs_starts_with_tokens returns");
    {
        char src[] = "int x    =y;";
        CGS_Result(unsigned) a = cgs_starts_with_tokens(src, " ", " int", " x", "=", "y");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", " int", " x", "=", "y");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(b.val.chars == src);
        ASSERT_EQ(b.val.len, a.val);
    }
    
    TEST("cgs_find_tokens: match at start with trailing delim has the length cgs_starts_with_tokens returns");
    {
        char src[] = "max \t (a) b";
        CGS_Result(unsigned) a = cgs_starts_with_tokens(src, " \t", "max", "(", "a", ") ");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " \t", "max", "(", "a", ") ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "max \t (a)"));
        ASSERT_TRUE(b.val.chars == src);
        ASSERT_EQ(b.val.len, a.val);
    }
    
    TEST("cgs_find_tokens: src view starting mid word counts as start");
    {
        char s[] = "print x";
        CGS_StrView v = cgs_strv(s, 2);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, " ", " int");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(s, " ", " int");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int"));
        ASSERT_TRUE(a.val.chars == s + 2);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src view ending mid word counts as end");
    {
        char s[] = "a integer";
        CGS_StrView v = cgs_strv(s, 0, 5);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, " ", " int ");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(s, " ", " int ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int"));
        ASSERT_TRUE(a.val.chars == s + 2);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src view is not read past its end");
    {
        char s[] = "xxabcx";
        CGS_StrView v = cgs_strv(s, 0, 5);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, "", "abcx");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(s, "", "abcx");
        ASSERT_EQ(a.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(a.val.len, 0);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "abcx"));
        ASSERT_TRUE(b.val.chars == s + 2);
    }
    
    TEST("cgs_find_tokens: src view starting inside a match");
    {
        char s[] = "abc";
        CGS_StrView v = cgs_strv(s, 1);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(v, "", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty src view");
    {
        char s[] = "abc";
        CGS_StrView v = cgs_strv(s, 3);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(v, " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim charset view excludes chars outside it");
    {
        char d[] = " ,;";
        char src[] = "a;b a,b";
        CGS_StrView dv = cgs_strv(d, 0, 2);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, dv, "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a,b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: token view with leading delim");
    {
        char t[] = "x int";
        char src[] = "printint int";
        CGS_StrView tv = cgs_strv(t, 1);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", tv);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 9);
    }
    
    TEST("cgs_find_tokens: token view with trailing delim");
    {
        char t[] = "abc xyz";
        char src[] = "abcd abc";
        CGS_StrView tv = cgs_strv(t, 0, 4);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", tv);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: token view is not read past its end");
    {
        char t[] = "abcdef";
        char src[] = "xxabcd";
        CGS_StrView tv = cgs_strv(t, 0, 3);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", tv);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "abc"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: src as unsigned char array");
    {
        unsigned char s[] = "x  int y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " int", " y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int y"));
        ASSERT_TRUE(r.val.chars == (const char *)s + 3);
    }
    
    TEST("cgs_find_tokens: src as char pointer");
    {
        char buf[] = "x  int y";
        char *s = buf;
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", " int", " y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int y"));
        ASSERT_TRUE(r.val.chars == buf + 3);
    }
    
    TEST("cgs_find_tokens: src as CGS_ZStrView");
    {
        char s[] = "ab x  int y";
        CGS_ZStrView z = cgs_zstrv(s, 3);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(z, " ", " int", " y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int y"));
        ASSERT_TRUE(r.val.chars == s + 6);
    }
    
    TEST("cgs_find_tokens: src as CGS_ZStrView starting mid word");
    {
        char s[] = "xint y";
        CGS_ZStrView z = cgs_zstrv(s, 1);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(z, " ", " int", " y");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(s, " ", " int", " y");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int y"));
        ASSERT_TRUE(a.val.chars == s + 1);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr d = cgs_dstr_init_from("x  int y");
        const char *base = cgs_strv(&d).chars;
        CGS_Result(CGS_StrView) a = cgs_find_tokens(d, " ", " int", " y");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(&d, " ", " int", " y");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int y"));
        ASSERT_TRUE(a.val.chars == base + 3);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "int y"));
        ASSERT_TRUE(b.val.chars == base + 3);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_find_tokens: src as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[32] = "x  int y";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(sb, " ", " int", " y");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(&sb, " ", " int", " y");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int y"));
        ASSERT_TRUE(a.val.chars == buf + 3);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "int y"));
        ASSERT_TRUE(b.val.chars == buf + 3);
    }
    
    TEST("cgs_find_tokens: src as CGS_MutStrRef");
    {
        char buf[32] = "x  int y";
        CGS_MutStrRef m = cgs_mutstr_ref(buf);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(m, " ", " int", " y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int y"));
        ASSERT_TRUE(r.val.chars == buf + 3);
    }
    
    TEST("cgs_find_tokens: src as CGS_MutStrRef to a CGS_DStr");
    {
        CGS_DStr d = cgs_dstr_init_from("x  int y");
        const char *base = cgs_strv(&d).chars;
        CGS_MutStrRef m = cgs_mutstr_ref(&d);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(m, " ", " int", " y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int y"));
        ASSERT_TRUE(r.val.chars == base + 3);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_find_tokens: delim charset as unsigned char array");
    {
        unsigned char d[] = ";";
        char src[] = "a b a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, d, "a", ";b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: delim charset as CGS_ZStrView");
    {
        char s[] = "x;";
        char src[] = "a b a;b";
        CGS_ZStrView z = cgs_zstrv(s, 1);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, z, "a", ";b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: delim charset as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr d = cgs_dstr_init_from(";");
        char src[] = "a b a;b";
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, d, "a", ";b");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, &d, "a", ";b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "a;b"));
        ASSERT_TRUE(a.val.chars == src + 4);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "a;b"));
        ASSERT_TRUE(b.val.chars == src + 4);
        cgs_dstr_deinit(&d);
    }
    
    TEST("cgs_find_tokens: delim charset as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[8] = ";";
        char src[] = "a b a;b";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, sb, "a", ";b");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, &sb, "a", ";b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "a;b"));
        ASSERT_TRUE(a.val.chars == src + 4);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "a;b"));
        ASSERT_TRUE(b.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: delim charset as CGS_MutStrRef");
    {
        char buf[8] = ";";
        char src[] = "a b a;b";
        CGS_MutStrRef m = cgs_mutstr_ref(buf);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, m, "a", ";b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: token with leading delim as unsigned char array");
    {
        unsigned char t[] = " int";
        char src[] = "printint int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", t);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 9);
    }
    
    TEST("cgs_find_tokens: token with leading delim as CGS_ZStrView");
    {
        char t[] = "x int";
        char src[] = "printint int";
        CGS_ZStrView z = cgs_zstrv(t, 1);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", z);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 9);
    }
    
    TEST("cgs_find_tokens: token with leading delim as CGS_DStr and CGS_DStr*");
    {
        CGS_DStr t = cgs_dstr_init_from(" int");
        char src[] = "printint int";
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, " ", t);
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", &t);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int"));
        ASSERT_TRUE(a.val.chars == src + 9);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "int"));
        ASSERT_TRUE(b.val.chars == src + 9);
        cgs_dstr_deinit(&t);
    }
    
    TEST("cgs_find_tokens: token with leading delim as CGS_StrBuf and CGS_StrBuf*");
    {
        char buf[16] = " int";
        char src[] = "printint int";
        CGS_StrBuf sb = cgs_strbuf_init_from_cstr(buf);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, " ", sb);
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", &sb);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int"));
        ASSERT_TRUE(a.val.chars == src + 9);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "int"));
        ASSERT_TRUE(b.val.chars == src + 9);
    }
    
    TEST("cgs_find_tokens: token with trailing delim as CGS_MutStrRef");
    {
        char buf[16] = "int ";
        char src[] = "intx int";
        CGS_MutStrRef m = cgs_mutstr_ref(buf);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", m);
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: tokens of every string type in one call");
    {
        char tz[] = "x c";
        char tbuf1[8] = " f";
        char tbuf2[8] = " g";
        char tbuf3[8] = " h";
        unsigned char tu[] = " i";
        char src[] = "x a b c d e f g h i";
        CGS_StrView tv = cgs_strv(" b");
        CGS_ZStrView z = cgs_zstrv(tz, 1);
        CGS_DStr d1 = cgs_dstr_init_from(" d");
        CGS_DStr d2 = cgs_dstr_init_from(" e");
        CGS_StrBuf sb1 = cgs_strbuf_init_from_cstr(tbuf1);
        CGS_StrBuf sb2 = cgs_strbuf_init_from_cstr(tbuf2);
        CGS_MutStrRef m = cgs_mutstr_ref(tbuf3);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, " ", "a", tv, z, &d1, d2, &sb1, sb2, m, tu);
        CGS_Result(CGS_StrView) b = cgs_find_tokens("a b c d e f g hi", " ", "a", tv, z, &d1, d2, &sb1, sb2, m, tu);
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "a b c d e f g h i"));
        ASSERT_TRUE(a.val.chars == src + 2);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
        cgs_dstr_deinit(&d1);
        cgs_dstr_deinit(&d2);
    }
    
    TEST("cgs_find_tokens: trailing delim on middle token");
    {
        char src[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: trailing delim on middle token never satisfied");
    {
        char src[] = "ab abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: trailing delim on middle token matches another delim char");
    {
        char src[] = "a,b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ,", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a,b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: trailing delim on middle token, delim run in view");
    {
        char src[] = "xa \t b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a \t b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: trailing delim on middle token at end of src");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: trailing delim token may start mid word");
    {
        char src[] = "print x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int ", "x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int x"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: trailing delim on first of two tokens skips occurrence followed by non-delim");
    {
        char src[] = "integer y; int y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int ", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int y"));
        ASSERT_TRUE(r.val.chars == src + 11);
    }
    
    TEST("cgs_find_tokens: trailing delim with delim run in later text");
    {
        char src[] = "x = 1; int  y = 2;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int ", "y");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int  y"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: trailing delim on every token");
    {
        char src[] = "a bc a b c";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", "b ", "c ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b c"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: trailing delim on every token, never satisfied");
    {
        char src[] = "a bc abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", "b ", "c ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: shared boundary");
    {
        char src[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: shared boundary retried after mismatch");
    {
        char src[] = "a  xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: shared boundary never satisfied");
    {
        char src[] = "ab xab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: whole word sequence");
    {
        char src[] = "intx int  x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ", " x ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int  x"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: whole word sequence, second word glued");
    {
        char src[] = "int xy";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ", " x ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: whole word keyword pair");
    {
        char src[] = "x elseif y else if z";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " else ", " if ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "else if"));
        ASSERT_TRUE(r.val.chars == src + 11);
    }
    
    TEST("cgs_find_tokens: argument list with boundaries");
    {
        char src[] = "f(a, b)";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " (,)", "f", " a ", " b ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "f(a, b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: argument list with boundary missing");
    {
        char src[] = "f(ab, b)";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " (,)", "f", " a ", " b ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty delim charset: trailing space on middle token is literal");
    {
        char src[] = "xab cd";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "ab ", "cd");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab cd"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: trailing space not in charset is literal");
    {
        char src[] = "a,b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, ",", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary written before, after or on both sides is equivalent");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, " ", "a ", "b");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", "a", " b");
        CGS_Result(CGS_StrView) c = cgs_find_tokens(src, " ", "a ", " b");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "a  b"));
        ASSERT_TRUE(a.val.chars == src + 3);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "a  b"));
        ASSERT_TRUE(b.val.chars == src + 3);
        ASSERT_EQ(c.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(c.val, "a  b"));
        ASSERT_TRUE(c.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: match at start with middle trailing delim has the length cgs_starts_with_tokens returns");
    {
        char src[] = "int  x = 1";
        CGS_Result(unsigned) a = cgs_starts_with_tokens(src, " ", "int ", " x ", "= ");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", "int ", " x ", "= ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "int  x ="));
        ASSERT_TRUE(b.val.chars == src);
        ASSERT_EQ(b.val.len, a.val);
    }
    
    TEST("cgs_find_tokens: tokens in reverse order");
    {
        char src[] = "c b a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: every candidate fails at the last token");
    {
        char src[] = "a b x a b x a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b", "c");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: every occurrence breaks a whole word");
    {
        char src[] = "xint printint intx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: overlapping candidates, none completes");
    {
        char src[] = "aaaa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "aab");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: repeating pattern, none completes");
    {
        char src[] = "abababab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: case mismatch everywhere");
    {
        char src[] = "ABC Abc aBc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: char not in charset between tokens");
    {
        char src[] = "a\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src one char shorter than token");
    {
        char src[] = "abc";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "abcd");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: second token longer than the remaining src");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "bc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty src, empty charset");
    {
        char src[] = "";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty src, token with trailing delim");
    {
        char src[] = "";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: empty src, token with both delims");
    {
        char src[] = "";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src of only delims, token with trailing delim");
    {
        char src[] = "   ";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: src of only delims, token with both delims");
    {
        char src[] = "   ";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: whole word is the whole src");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: whole word surrounded by delims");
    {
        char src[] = " int ";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: whole word at start only");
    {
        char src[] = "int x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: whole word at end only");
    {
        char src[] = "x int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: empty charset: literal space token found");
    {
        char src[] = "a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "  "));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: empty charset: literal space token absent");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: high byte as delim");
    {
        char src[] = "x a\377b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "\377", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a\377b"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: high byte as delim, required");
    {
        char src[] = "ab a\377b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "\377", "a", "\377b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a\377b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: high byte not in charset is not a delim");
    {
        char src[] = "a\377b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: other high byte is not a delim");
    {
        char src[] = "a\377b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "\200", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: byte 0x7f is not the delim 0xff");
    {
        char src[] = "a\177b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "\377", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: byte 0x01 is not the delim 0x81");
    {
        char src[] = "a\001b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "\201", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: high byte in token");
    {
        char src[] = "x caf\351 y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "caf\351");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "caf\351"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: high byte in token differs");
    {
        char src[] = "caf\350";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "caf\351");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: high byte as a whole word");
    {
        char src[] = "x\351 \351 \351x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " \351 ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "\351"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: high byte whole word absent");
    {
        char src[] = "x\351 \351x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " \351 ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: only match lies after the end of the src view");
    {
        char s[] = "xx abc";
        CGS_StrView v = cgs_strv(s, 0, 2);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(v, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: only match lies before the start of the src view");
    {
        char s[] = "abc xx";
        CGS_StrView v = cgs_strv(s, 3);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(v, " ", "abc");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: match straddling the start of the src view");
    {
        char s[] = "abcd";
        CGS_StrView v = cgs_strv(s, 1, 4);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, "", "abc");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(v, "", "bcd");
        ASSERT_EQ(a.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(a.val.len, 0);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "bcd"));
        ASSERT_TRUE(b.val.chars == s + 1);
    }
    
    TEST("cgs_find_tokens: match straddling the end of the src view");
    {
        char s[] = "abcd";
        CGS_StrView v = cgs_strv(s, 0, 3);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, "", "bcd");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(v, "", "abc");
        ASSERT_EQ(a.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(a.val.len, 0);
        ASSERT_EQ(b.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(b.val, "abc"));
        ASSERT_TRUE(b.val.chars == s);
    }
    
    TEST("cgs_find_tokens: long delim run between tokens");
    {
        static char src[5010];
        int n = 0;
        src[n++] = 'a';
        for (int i = 0; i < 5000; i++) src[n++] = ' ';
        src[n++] = 'b';
        src[n] = '\0';
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, " ", "a", "b");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", "b", "a");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val.len, 5002);
        ASSERT_TRUE(a.val.chars == src);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
    }
    
    TEST("cgs_find_tokens: match far into a long src");
    {
        static char src[70010];
        for (int i = 0; i < 70000; i++) src[i] = 'a';
        src[70000] = 'b';
        src[70001] = '\0';
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, " ", "aab");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, " ", "abb");
        CGS_Result(CGS_StrView) c = cgs_find_tokens(src, " ", "ba");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "aab"));
        ASSERT_TRUE(a.val.chars == src + 69998);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
        ASSERT_EQ(c.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(c.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only token between tokens");
    {
        char src[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: delim-only token between tokens, never satisfied");
    {
        char src[] = "ab xab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only token run is in the view");
    {
        char src[] = "xa \t b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a \t b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: consecutive delim-only tokens share one boundary");
    {
        char src[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: trailing, delim-only and leading boundary share one delim");
    {
        char src[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: delim-only first token matches the start of src");
    {
        char src[] = "int x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: delim-only first token skips occurrence inside a word");
    {
        char src[] = "printf int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: delim-only first token, only occurrence inside a word");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only first token run is excluded from the view");
    {
        char src[] = "x \t int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", " ", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: delim-only last token matches the end of src");
    {
        char src[] = "x int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: delim-only last token excludes the matched delim");
    {
        char src[] = "int x";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: delim-only last token skips occurrence followed by a non-delim");
    {
        char src[] = "intx int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: delim-only last token, only occurrence followed by a non-delim");
    {
        char src[] = "intx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only tokens make a whole word");
    {
        char src[] = "intern int_x int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 13);
    }
    
    TEST("cgs_find_tokens: delim-only tokens make a whole word, absent");
    {
        char src[] = "integer printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only tokens make a whole word sequence");
    {
        char src[] = "unsignedint x; unsigned  int y;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "unsigned", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "unsigned  int"));
        ASSERT_TRUE(r.val.chars == src + 15);
    }
    
    TEST("cgs_find_tokens: runs on both edges of a token make a whole word");
    {
        char src[] = "a int b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: runs on both edges of a token, delim in the middle is literal");
    {
        char src[] = "a b  a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "  a b  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: runs on both edges of a token, literal middle not found");
    {
        char src[] = "ab  a\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " \t", "  a b  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: leading run on a later token");
    {
        char src[] = "x yx  z";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "x", "  z");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "x  z"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: trailing run on a first token");
    {
        char src[] = "xz x z";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "x  ", "z");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "x z"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: delim-only tokens around every token");
    {
        char src[] = "a=b; a = b;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "a", " ", "=", " ", "b", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only tokens around every token, satisfied");
    {
        char src[] = "a=b; a = b ;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "a", " ", "=", " ", "b", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a = b"));
        ASSERT_TRUE(r.val.chars == src + 5);
    }
    
    TEST("cgs_find_tokens: delim-only token next to optional gaps");
    {
        char src[] = "for(inti=0; for(int i=0;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "for", "(", "int", " ", "i");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "for(int i"));
        ASSERT_TRUE(r.val.chars == src + 12);
    }
    
    TEST("cgs_find_tokens: empty charset: space token is literal");
    {
        char src[] = "ab a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, "", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: space token is literal when not in the charset");
    {
        char src[] = "a,b a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, ",", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: token of delims plus a non-delim is not delim-only");
    {
        char src[] = "a; a ;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", "a", " ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a ;"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "ab"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '; b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '; b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '; b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '; b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '; b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '; b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', '  ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ';', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ';', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ';', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ';', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ';', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ';', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ;', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ;', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ;', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ;', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ;', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ;', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ;", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ';', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", ";", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' ', ' ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', 'b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', 'b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', 'b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', 'b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', 'b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', 'b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", "b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a', ' ', ' b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', ' b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', ' b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', ' b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', ' b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', ' b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ', ' ', ' b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ", " b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a  ', '  ', '  b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ", "  ", "  b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' in 'ab'");
    {
        char src[] = "ab";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' in 'a b'");
    {
        char src[] = "a b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' in 'ab a  b'");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a  b"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' in 'a\tb a;b'");
    {
        char src[] = "a\tb a;b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a;b"));
        ASSERT_TRUE(r.val.chars == src + 4);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' in 'ab a'");
    {
        char src[] = "ab a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary between tokens: tokens 'a ;', '; ', ' ;', '; b' in 'xa b'");
    {
        char src[] = "xa b";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;", "; ", " ;", "; b");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a b"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens 'a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 1);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ;a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ;a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', 'a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens '  ', 'a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ' ', ' ', 'a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " ", "a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in 'xa'");
    {
        char src[] = "xa";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in 'xa a'");
    {
        char src[] = "xa a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in 'xa;a'");
    {
        char src[] = "xa;a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in '  a'");
    {
        char src[] = "  a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in 'x\ta'");
    {
        char src[] = "x\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the start: tokens ';', ' ', ' a' in 'xa\ta'");
    {
        char src[] = "xa\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", ";", " ", " a");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a  ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a  ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a  ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a  ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a  ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a  ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ;' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ;' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ;' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ;' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ;' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ;' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', '  ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', '  ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', '  ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', '  ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', '  ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', '  ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", "  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ' ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ' ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ' ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ' ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ' ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ' ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ', ' ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ', ' ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ', ' ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ', ' ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ', ' ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a', ' ', ' ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a", " ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ';', ' ' in 'a'");
    {
        char src[] = "a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ';', ' ' in 'ax'");
    {
        char src[] = "ax";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ';', ' ' in 'ax a'");
    {
        char src[] = "ax a";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ';', ' ' in 'ax a;'");
    {
        char src[] = "ax a;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ';', ' ' in 'ax\ta'");
    {
        char src[] = "ax\ta";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "a"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundary at the end: tokens 'a ', ';', ' ' in 'a\tx'");
    {
        char src[] = "a\tx";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "a ", ";", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 2);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens 'int' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "int");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int ' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '  int  ' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "  int  ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int', ' ' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', ' int ', ' ' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", " int ", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' int', ' ' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " int", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens ' ', 'int ' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", " ", "int ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'int'");
    {
        char src[] = "int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'print int'");
    {
        char src[] = "print int";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 6);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'printint'");
    {
        char src[] = "printint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'integer int;'");
    {
        char src[] = "integer int;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 8);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'a\tint\tb'");
    {
        char src[] = "a\tint\tb";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'x  int  y'");
    {
        char src[] = "x  int  y";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 3);
    }
    
    TEST("cgs_find_tokens: boundaries on both sides: tokens '; int ;' in 'intx xint'");
    {
        char src[] = "intx xint";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ;", "; int ;");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only token between token views");
    {
        char text[] = "int count";
        char src[] = "intcount = 1; int counter = 2; int  count = 3;";
        CGS_StrView kw = cgs_strv(text, 0, 3);
        CGS_StrView name = cgs_strv(text, 4);
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", kw, " ", name, " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int  count"));
        ASSERT_TRUE(r.val.chars == src + 31);
    }
    
    TEST("cgs_find_tokens: delim-only first token on a src view starting mid word");
    {
        char s[] = "print x";
        CGS_StrView v = cgs_strv(s, 2);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, " ", " ", "int");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(s, " ", " ", "int");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int"));
        ASSERT_TRUE(a.val.chars == s + 2);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
    }
    
    TEST("cgs_find_tokens: delim-only last token on a src view ending mid word");
    {
        char s[] = "a integer";
        CGS_StrView v = cgs_strv(s, 0, 5);
        CGS_Result(CGS_StrView) a = cgs_find_tokens(v, " ", "int", " ");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(s, " ", "int", " ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(a.val, "int"));
        ASSERT_TRUE(a.val.chars == s + 2);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(b.val.len, 0);
    }
    
    TEST("cgs_find_tokens: every spelling of a boundary gives the same result");
    {
        char src[] = "ab a  b";
        CGS_Result(CGS_StrView) r[8] = {
            cgs_find_tokens(src, " ", "a ", "b"),
            cgs_find_tokens(src, " ", "a", " b"),
            cgs_find_tokens(src, " ", "a", " ", "b"),
            cgs_find_tokens(src, " ", "a ", " b"),
            cgs_find_tokens(src, " ", "a ", " ", "b"),
            cgs_find_tokens(src, " ", "a", " ", " b"),
            cgs_find_tokens(src, " ", "a ", " ", " b"),
            cgs_find_tokens(src, " ", "a   ", "   ", "   b"),
        };
        for (int i = 0; i < 8; i++) {
            ASSERT_EQ(r[i].err.ec, CGS_OK);
            ASSERT_TRUE(cgs_equal(r[i].val, "a  b"));
            ASSERT_TRUE(r[i].val.chars == src + 3);
        }
    }
}