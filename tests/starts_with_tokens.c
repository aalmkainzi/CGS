#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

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
    
    TEST("cgs_starts_with_tokens: else if with separate boundary tokens");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("else \t if (x)", " \t", "else", " ", "if", " ");
        ASSERT_EQ(r.err.ec, CGS_OK);
        ASSERT_EQ(r.val, 9);
    }
    
    TEST("cgs_starts_with_tokens: else if with separate boundary tokens, no delim between");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("elseif (x)", " \t", "else", " ", "if", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 4);
    }
    
    TEST("cgs_starts_with_tokens: else if with separate boundary tokens, longer word");
    {
        CGS_Result(unsigned) r = cgs_starts_with_tokens("else iffy", " \t", "else", " ", "if", " ");
        ASSERT_EQ(r.err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(r.val, 7);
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

    FOR_EACH_ANYSTR("cgs_starts_with_tokens: every anystr_t type as src", "let  x",
        CGS_Result(unsigned) r = cgs_starts_with_tokens(s, " ", "let ", "x");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 6));

    FOR_EACH_ANYSTR("cgs_starts_with_tokens: every anystr_t type as charset", "_.",
        CGS_Result(unsigned) r = cgs_starts_with_tokens("a._b", s, "a", "b");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 4));

    FOR_EACH_ANYSTR("cgs_starts_with_tokens: every anystr_t type as a token", "ab",
        CGS_Result(unsigned) r = cgs_starts_with_tokens("ab ab", " ", s, s);
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == 5));
}
