#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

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
    
    TEST("cgs_find_tokens: separate boundary tokens, whole word found");
    {
        char src[] = "static int i;";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(r.val, "int"));
        ASSERT_TRUE(r.val.chars == src + 7);
    }
    
    TEST("cgs_find_tokens: separate boundary tokens, word only inside another word");
    {
        char src[] = "print(x);";
        CGS_Result(CGS_StrView) r = cgs_find_tokens(src, " ", " ", "int", " ");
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

    FOR_EACH_ANYSTR("cgs_find_tokens: every anystr_t type as src", "= let  x;",
        CGS_Result(CGS_StrView) r = cgs_find_tokens(s, " ", "let ", "x");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_TRUE(r.val.chars == cgs_strv(s).chars + 2 && r.val.len == 6));

    FOR_EACH_ANYSTR("cgs_find_tokens: every anystr_t type as charset", "_.",
        CGS_Result(CGS_StrView) r = cgs_find_tokens("-a._b-", s, "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && cgs_equal(r.val, "a._b")));

    FOR_EACH_ANYSTR("cgs_find_tokens: every anystr_t type as a token", "ab",
        CGS_Result(CGS_StrView) r = cgs_find_tokens("-ab ab-", " ", s, s);
        ASSERT_TRUE(r.err.ec == CGS_OK && cgs_equal(r.val, "ab ab")));
}
