#include "test_common.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>

/* ── spec-aware tostr types ───────────────────────────────────────
 * New tostr signature: CGS_Error (CGS_Writer *dst, T val, CGS_StrView spec)
 * The spec is the StrView between the parens in "%[(...)]" / "%[N(...)]".
 * ---------------------------------------------------------------- */

/* Tagged: echoes the spec it received, so tests can verify exactly
 * what StrView the parser captured (great for balanced brackets). */

/* SpecProbe: counts how often its tostr ran, and how often the spec it got was
 * the documented "no spec" value: NULL chars and length 0. */
typedef struct SpecProbe { int x; } SpecProbe;

static int spec_probe_calls  = 0;
static int spec_probe_absent = 0;

static CGS_Error spec_probe_tostr(CGS_Writer *dst, SpecProbe p, CGS_StrView spec)
{
    spec_probe_calls++;
    if (spec.chars == NULL && spec.len == 0)
        spec_probe_absent++;
    return cgs_appendf(dst, "p%[]", p.x);
}

#define CGS_ADD_TOSTR SpecProbe, spec_probe_tostr
#include "cgs.h"

#define SPEC_PROBE_RESET() (spec_probe_calls = 0, spec_probe_absent = 0)
/* the tostr ran, and every time without a spec */
#define ASSERT_SPEC_ABSENT() do { \
    ASSERT_TRUE(spec_probe_calls > 0); \
    ASSERT_EQ(spec_probe_absent, spec_probe_calls); \
} while (0)

void test_fmt_spec(void)
{
    char buf[128];
    
    /* ════════════════════════════════════════════════════════════
     * Basic "%[(...)]" spec passing
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt spec: simple spec is passed to tostr");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[(hello)]", t);
        ASSERT_STR_EQ(buf, "id=7[hello]");
    }
    
    TEST("fmt spec: empty spec '%[()]' → spec has length 0");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[()]", t);
        ASSERT_STR_EQ(buf, "id=7");
    }
    
    TEST("fmt spec: '%[]' passes an empty spec (same as '%[()]')");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[]", t);
        ASSERT_STR_EQ(buf, "id=7");
    }
    
    TEST("fmt spec: spec with spaces and punctuation preserved verbatim");
    {
        Tagged t = {3};
        cgs_sprintf(buf, "%[(a b, c!)]", t);
        ASSERT_STR_EQ(buf, "id=3[a b, c!]");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Spec that changes behavior (Temp)
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt spec: Temp defaults to celsius with empty spec");
    {
        Temp t = {25.0};
        cgs_sprintf(buf, "%[]", t);
        ASSERT_STR_EQ(buf, "25.0C");
    }
    
    TEST("fmt spec: Temp '%[(C)]' → celsius");
    {
        Temp t = {25.0};
        cgs_sprintf(buf, "%[(C)]", t);
        ASSERT_STR_EQ(buf, "25.0C");
    }
    
    TEST("fmt spec: Temp '%[(F)]' → fahrenheit conversion");
    {
        Temp t = {25.0};
        cgs_sprintf(buf, "%[(F)]", t);
        ASSERT_STR_EQ(buf, "77.0F");
    }
    
    TEST("fmt spec: Temp 0C in fahrenheit → 32.0F");
    {
        Temp t = {0.0};
        cgs_sprintf(buf, "%[(F)]", t);
        ASSERT_STR_EQ(buf, "32.0F");
    }
    
    TEST("fmt spec: Temp 100C in fahrenheit → 212.0F");
    {
        Temp t = {100.0};
        cgs_sprintf(buf, "%[(F)]", t);
        ASSERT_STR_EQ(buf, "212.0F");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Balanced brackets inside the spec  ( () and [] )
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt spec balanced: nested parens '%[(a(b)c)]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[(a(b)c)]", t);
        ASSERT_STR_EQ(buf, "id=7[a(b)c]");
    }
    
    TEST("fmt spec balanced: single bracket pair '%[([x])]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[([x])]", t);
        ASSERT_STR_EQ(buf, "id=7[[x]]");
    }
    
    TEST("fmt spec balanced: empty parens inside '%[(())]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[(())]", t);
        ASSERT_STR_EQ(buf, "id=7[()]");
    }
    
    TEST("fmt spec balanced: empty brackets inside '%[([])]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[([])]", t);
        ASSERT_STR_EQ(buf, "id=7[[]]");
    }
    
    TEST("fmt spec balanced: brackets containing parens '%[([a(b)c]d)]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[([a(b)c]d)]", t);
        ASSERT_STR_EQ(buf, "id=7[[a(b)c]d]");
    }
    
    TEST("fmt spec balanced: deeply nested parens '%[(((x)))]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[(((x)))]", t);
        ASSERT_STR_EQ(buf, "id=7[((x))]");
    }
    
    TEST("fmt spec balanced: deeply nested brackets '%[([[y]])]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[([[y]])]", t);
        ASSERT_STR_EQ(buf, "id=7[[[y]]]");
    }
    
    TEST("fmt spec balanced: mixed call-like content '%[(f(1, 2)+g[3])]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[(f(1, 2)+g[3])]", t);
        ASSERT_STR_EQ(buf, "id=7[f(1, 2)+g[3]]");
    }
    
    TEST("fmt spec balanced: parens wrapping brackets wrapping parens '%[(([()]))]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[(([()]))]", t);
        ASSERT_STR_EQ(buf, "id=7[([()])]");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Positional argument syntax "%[N]"
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt positional: '%[0]' selects the first argument");
    {
        Tagged t = {5};
        cgs_sprintf(buf, "%[0]", t);
        ASSERT_STR_EQ(buf, "id=5");
    }
    
    TEST("fmt positional: reorder with '%[1]' and '%[0]'");
    {
        Tagged a = {1}, b = {2};
        cgs_sprintf(buf, "%[1] then %[0]", a, b);
        ASSERT_STR_EQ(buf, "id=2 then id=1");
    }
    
    TEST("fmt positional: repeat the same argument '%[0]%[0]%[0]'");
    {
        Tagged t = {9};
        cgs_sprintf(buf, "%[0]%[0]%[0]", t);
        ASSERT_STR_EQ(buf, "id=9id=9id=9");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Positional + spec "%[N(...)]"
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt positional+spec: '%[0(hi)]' passes spec to indexed arg");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[0(hi)]", t);
        ASSERT_STR_EQ(buf, "id=7[hi]");
    }
    
    TEST("fmt positional+spec: reorder temps with units");
    {
        Temp t1 = {25.0}, t2 = {0.0};
        /* arg0=t1, arg1=t2 → %[1(F)]→t2 in F, %[0(C)]→t1 in C */
        cgs_sprintf(buf, "%[1(F)] %[0(C)]", t1, t2);
        ASSERT_STR_EQ(buf, "32.0F 25.0C");
    }
    
    TEST("fmt positional+spec: same arg with two different specs");
    {
        Temp t = {100.0};
        cgs_sprintf(buf, "%[0(C)] = %[0(F)]", t);
        ASSERT_STR_EQ(buf, "100.0C = 212.0F");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Balanced brackets inside a positional spec
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt positional+spec balanced: '%[0(a(b)c)]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[0(a(b)c)]", t);
        ASSERT_STR_EQ(buf, "id=7[a(b)c]");
    }
    
    TEST("fmt positional+spec balanced: '%[0([nested])]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[0([nested])]", t);
        ASSERT_STR_EQ(buf, "id=7[[nested]]");
    }
    
    TEST("fmt positional+spec balanced: brackets and parens '%[0([p(q)]r)]'");
    {
        Tagged t = {7};
        cgs_sprintf(buf, "%[0([p(q)]r)]", t);
        ASSERT_STR_EQ(buf, "id=7[[p(q)]r]");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Mixing sequential '%[]' and sequential '%[(...)]'
     * (both auto-indexed; only positional '%[N]' may not be mixed in)
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt spec: mix '%[]' and '%[(...)]' sequentially");
    {
        Tagged tag = {7};
        Temp   tmp = {25.0};
        cgs_sprintf(buf, "%[] %[(F)]", tag, tmp);
        ASSERT_STR_EQ(buf, "id=7 77.0F");
    }
    
    TEST("fmt spec: two spec args in one call");
    {
        Temp a = {0.0}, b = {100.0};
        cgs_sprintf(buf, "%[(C)]|%[(F)]", a, b);
        ASSERT_STR_EQ(buf, "0.0C|212.0F");
    }
    
    TEST("fmt spec: spec args surrounded by literal text");
    {
        Tagged t = {42};
        cgs_sprintf(buf, "<<%[(tag)]>>", t);
        ASSERT_STR_EQ(buf, "<<id=42[tag]>>");
    }
    
    /* ════════════════════════════════════════════════════════════
     * Works through printf-family / other sinks
     * ════════════════════════════════════════════════════════════ */
    
    TEST("fmt spec: append_fmt into DStr with spec");
    {
        Temp t = {37.0};
        CGS_DStr d = cgs_dstr_init();
        cgs_appendf(&d, "body temp: %[(F)]", t);
        ASSERT_STR_EQ(&d, "body temp: 98.6F");
        cgs_dstr_deinit(&d);
    }
    
    TEST("fmt spec: length via unsigned int* counting writer");
    {
        /* "id=7[hello]" → 11 chars */
        Tagged t = {7};
        unsigned int n = 0;
        cgs_appendf(&n, "%[(hello)]", t);
        ASSERT_TRUE(n == 11);
    }

    /* ════════════════════════════════════════════════════════════
     * No spec: the tostr gets a view with NULL chars and length 0
     * ════════════════════════════════════════════════════════════ */

    TEST("fmt spec: '%[]' passes a spec with NULL chars and length 0");
    {
        SpecProbe p = {1};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_sprintf(buf, "%[]", p).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "p1");
        ASSERT_SPEC_ABSENT();
    }

    TEST("fmt spec: '%[0]' passes a spec with NULL chars and length 0");
    {
        SpecProbe p = {2};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_sprintf(buf, "%[0]%[0]", p).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "p2p2");
        ASSERT_SPEC_ABSENT();
    }

    TEST("fmt spec: '%[(x)]' then '%[]': the spec of one does not reach the next");
    {
        SpecProbe p = {3};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_sprintf(buf, "%[(x)]%[]", p, p).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "p3p3");
        ASSERT_TRUE(spec_probe_absent > 0);
        ASSERT_TRUE(spec_probe_absent < spec_probe_calls);
    }

    TEST("fmt spec: cgs_tostr and cgs_append_tostr pass a spec with NULL chars and length 0");
    {
        SpecProbe p = {4};
        CGS_DStr d = cgs_dstr_init();
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_tostr(&d, p).ec, CGS_OK);
        ASSERT_EQ(cgs_append_tostr(&d, p).ec, CGS_OK);
        ASSERT_EQ(cgs_appendln_tostr(&d, p).ec, CGS_OK);
        ASSERT_STR_EQ(&d, "p4p4p4\n");
        ASSERT_SPEC_ABSENT();
        cgs_dstr_deinit(&d);
    }

    TEST("fmt spec: cgs_tostr_many and cgs_append_tostr_many pass a spec with NULL chars and length 0");
    {
        SpecProbe a = {5}, b = {6};
        SPEC_PROBE_RESET();
        cgs_tostr_many(buf, a, "-", b);
        ASSERT_STR_EQ(buf, "p5-p6");
        cgs_append_tostr_many(buf, a);
        ASSERT_STR_EQ(buf, "p5-p6p5");
        ASSERT_SPEC_ABSENT();
    }

    TEST("fmt spec: cgs_tostr_len passes a spec with NULL chars and length 0");
    {
        SpecProbe p = {7};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_tostr_len(p), 2);
        ASSERT_SPEC_ABSENT();
    }

    TEST("fmt spec: cgs_arrfmt elements get a spec with NULL chars and length 0");
    {
        SpecProbe arr[3] = {{1}, {2}, {3}};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_sprintf(buf, "%[]", cgs_arrfmt(arr, 3)).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "{p1, p2, p3}");
        ASSERT_SPEC_ABSENT();
    }

    TEST("fmt spec: cgs_alignfmt passes a spec with NULL chars and length 0 to the wrapped object");
    {
        SpecProbe p = {8};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_sprintf(buf, "%[]", cgs_alignfmt(p, RIGHT, 4, '.')).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "..p8");
        ASSERT_SPEC_ABSENT();
    }

    TEST("fmt spec: cgs_repeatfmt passes a spec with NULL chars and length 0 to the wrapped object");
    {
        SpecProbe p = {9};
        SPEC_PROBE_RESET();
        ASSERT_EQ(cgs_sprintf(buf, "%[]", cgs_repeatfmt(p, 3)).ec, CGS_OK);
        ASSERT_STR_EQ(buf, "p9p9p9");
        ASSERT_SPEC_ABSENT();
    }
}
