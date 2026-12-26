#include "test_common.h"
#include <stdio.h>
#include <string.h>

// ============================================================================
// cgs_charset
// ============================================================================

#define LETTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS  "0123456789"

#define CHARSET_IS_ZSTRV(x) _Generic((x), CGS_ZStrView: 1, default: 0)

/* Whether `set` has every character of `expected` and no other byte value. The order
 * is not checked, since the doc only calls it a set. */
static bool charset_has_exactly(CGS_ZStrView set, const char *expected)
{
    const char *chars = cgs_chars(set);
    bool ok = true;

    for (int c = 0; c <= 255; c++)
    {
        bool has  = memchr(chars, c, cgs_len(set)) != NULL;
        bool want = memchr(expected, c, strlen(expected)) != NULL;
        if (has != want)
        {
            fprintf(stderr, "    byte %d is %s\n", c, has ? "in the set, but should not be" : "missing");
            ok = false;
        }
    }
    return ok;
}

#define CHECK_CHARSET(kind, expected) \
do { \
    TEST("cgs_charset(" #kind "): has exactly the documented characters"); \
    ASSERT_TRUE(CHARSET_IS_ZSTRV(cgs_charset(kind))); \
    ASSERT_TRUE(charset_has_exactly(cgs_charset(kind), expected)); \
    ASSERT_EQ(cgs_chars(cgs_charset(kind))[cgs_len(cgs_charset(kind))], '\0'); \
} while (0)

static CGS_ZStrView digits_from_function(void)
{
    return cgs_charset(digit);
}

void test_charset() {
    /* ── contents ───────────────────────────────────────────────────────── */

    CHECK_CHARSET(ws,         " \f\t\v\r\n");
    CHECK_CHARSET(ws_no_lf,   " \f\t\v\r");
    CHECK_CHARSET(ws_no_crlf, " \f\t\v");
    CHECK_CHARSET(space_tab,  " \t");
    CHECK_CHARSET(digit,      DIGITS);
    CHECK_CHARSET(alpha,      LETTERS);
    CHECK_CHARSET(alnum,      LETTERS DIGITS);
    CHECK_CHARSET(ident,      LETTERS DIGITS "_");

    TEST("cgs_charset: still valid after the function that got it returns");
    {
        CGS_ZStrView set = digits_from_function();
        ASSERT_TRUE(charset_has_exactly(set, DIGITS));
    }

    /* ── as a charset argument ──────────────────────────────────────────── */

    TEST("cgs_charset: doc example, cgs_spn with ident");
    {
        CGS_StrView walk = cgs_strv("count_1 = 42");
        CGS_StrView name = cgs_spn(&walk, cgs_charset(ident));
        ASSERT_STR_EQ(name, "count_1");
        ASSERT_STR_EQ(walk, " = 42");
    }

    TEST("cgs_charset: doc example, cgs_skip_any with ws");
    {
        CGS_ZStrView s = cgs_skip_any(" \t\n hello", cgs_charset(ws));
        ASSERT_STR_EQ(s, "hello");
    }

    TEST("cgs_charset: cgs_spn with digit, alpha and alnum");
    {
        ASSERT_STR_EQ(cgs_spn("42px", cgs_charset(digit)), "42");
        ASSERT_STR_EQ(cgs_spn("Px42_", cgs_charset(alpha)), "Px");
        ASSERT_STR_EQ(cgs_spn("Px42_", cgs_charset(alnum)), "Px42");
    }

    TEST("cgs_charset: cgs_cspn stops at the first character of the set");
    {
        ASSERT_STR_EQ(cgs_cspn("key:\tvalue", cgs_charset(ws)), "key:");
        ASSERT_STR_EQ(cgs_cspn("item-7", cgs_charset(digit)), "item-");
    }

    TEST("cgs_charset: cgs_skip_any with each whitespace set stops where it should");
    {
        const char *src = " \t\v\f\r\n x";
        ASSERT_STR_EQ(cgs_skip_any(src, cgs_charset(ws)), "x");
        ASSERT_STR_EQ(cgs_skip_any(src, cgs_charset(ws_no_lf)), "\n x");
        ASSERT_STR_EQ(cgs_skip_any(src, cgs_charset(ws_no_crlf)), "\r\n x");
        ASSERT_STR_EQ(cgs_skip_any(src, cgs_charset(space_tab)), "\v\f\r\n x");
    }

    TEST("cgs_charset: as the delim_charset of cgs_starts_with_tokens");
    {
        CGS_Result(unsigned) a = cgs_starts_with_tokens("else \t if (x)", cgs_charset(space_tab), "else", " ", "if", " ");
        CGS_Result(unsigned) b = cgs_starts_with_tokens("else \n if (x)", cgs_charset(space_tab), "else", " ", "if", " ");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_EQ(a.val, 9);
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
    }

    TEST("cgs_charset: as the delim_charset of cgs_find_tokens");
    {
        const char *src = "SELECT * FROM t ORDER \n BY id";
        CGS_Result(CGS_StrView) a = cgs_find_tokens(src, cgs_charset(ws), "ORDER", "BY");
        CGS_Result(CGS_StrView) b = cgs_find_tokens(src, cgs_charset(ws_no_lf), "ORDER", "BY");
        ASSERT_EQ(a.err.ec, CGS_OK);
        ASSERT_STR_EQ(a.val, "ORDER \n BY");
        ASSERT_EQ(b.err.ec, CGS_NOT_FOUND);
    }
}
