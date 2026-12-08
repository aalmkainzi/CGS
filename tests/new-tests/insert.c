#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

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
