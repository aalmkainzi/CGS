
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include "cgs.h"

// Test counter
extern int test_counter;
extern int passed_count;

#define TEST(name) \
do { \
    fprintf(stderr, "Running test %d: %s\n", test_counter + 1, name); \
} while(0)

#define ASSERT_EQ(a, b) \
do { \
    test_counter++; \
    if ((a) == (b)) { \
        passed_count++; \
    } else { \
        fprintf(stderr, "  \033[31mFAILED\033[0m: Expected %d, got %d at line %d\n", (int)(b), (int)(a), __LINE__); \
    } \
} while(0)

#define ASSERT_TRUE(cond) \
do { \
    test_counter++; \
    if (cond) { \
        passed_count++; \
    } else { \
        fprintf(stderr, "  \033[31mFAILED\033[0m: Condition false at line %d\n", __LINE__); \
    } \
} while(0)

#define ASSERT_FALSE(cond) \
do { \
    test_counter++; \
    if (!(cond)) { \
        passed_count++; \
    } else { \
        fprintf(stderr, "  \033[31mFAILED\033[0m: Condition true at line %d\n", __LINE__); \
    } \
} while(0)

#define ASSERT_STR_EQ(a, b) \
ASSERT_TRUE(cgs_equal(a, b))

#define ASSERT_NULL(ptr) \
do { \
    test_counter++; \
    if ((ptr) == NULL) { \
        passed_count++; \
    } else { \
        fprintf(stderr, "  \033[31mFAILED\033[0m: Expected NULL at line %d\n", __LINE__); \
    } \
} while(0)

#define ASSERT_NOT_NULL(ptr) \
do { \
    test_counter++; \
    if ((ptr) != NULL) { \
        passed_count++; \
    } else { \
        fprintf(stderr, "  \033[31mFAILED\033[0m: Expected non-NULL at line %d\n", __LINE__); \
    } \
} while(0)

typedef struct CountCtx
{
    unsigned int total;
    unsigned int calls;
    char         last[64];
} CountCtx;

[[maybe_unused]]
static CGS_Error count_write(CGS_Writer *self, CGS_StrView data)
{
    CGS_CustomWriter *cw  = (CGS_CustomWriter *)self;
    CountCtx         *ctx = cw->ctx;
    
    ctx->total += data.len;
    ctx->calls += 1;
    
    unsigned int n = data.len < sizeof(ctx->last) - 1 ? data.len : sizeof(ctx->last) - 1;
    memcpy(ctx->last, data.chars, n);
    ctx->last[n] = '\0';
    
    return (CGS_Error){CGS_OK};
}

/* ── a custom writer that uppercases into a fixed buffer ────────── */

[[maybe_unused]]
typedef struct UpperCtx
{
    char         buf[128];
    unsigned int len;
} UpperCtx;

[[maybe_unused]]
static CGS_Error upper_write(CGS_Writer *self, CGS_StrView data)
{
    CGS_CustomWriter *cw  = (CGS_CustomWriter *)self;
    UpperCtx         *ctx = cw->ctx;
    
    for (unsigned int i = 0; i < data.len; i++)
    {
        if (ctx->len + 1 >= sizeof(ctx->buf))
            return (CGS_Error){CGS_DST_TOO_SMALL};
        char c = data.chars[i];
        ctx->buf[ctx->len++] = (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
    }
    ctx->buf[ctx->len] = '\0';
    return (CGS_Error){CGS_OK};
}

/* ── a custom writer that always fails ──────────────────────────── */

[[maybe_unused]]
static CGS_Error failing_write(CGS_Writer *self, CGS_StrView data)
{
    (void)self; (void)data;
    return (CGS_Error){CGS_IO_ERROR};
}

[[maybe_unused]]
typedef struct Tagged { int id; } Tagged;

[[maybe_unused]]
static CGS_Error tagged_tostr(CGS_Writer *dst, Tagged t, CGS_StrView spec)
{
    cgs_appendf(dst, "id=%?", t.id);
    if (spec.len > 0)
        cgs_appendf(dst, "[%?]", spec);
    return (CGS_Error){CGS_OK};
}

#define ADD_TOSTR (Tagged, tagged_tostr)
#include "cgs.h"

/* Temp: the spec selects the unit, so output changes with the spec. */
[[maybe_unused]]
typedef struct Temp { double celsius; } Temp;

[[maybe_unused]]
static CGS_Error temp_tostr(CGS_Writer *dst, Temp t, CGS_StrView spec)
{
    if (cgs_equal(spec, "F"))
        cgs_appendf(dst, "%?F", cgs_nfmt(t.celsius * 9.0 / 5.0 + 32.0, 'f', 1));
    else /* empty spec or "C" → celsius */
        cgs_appendf(dst, "%?C", cgs_nfmt(t.celsius, 'f', 1));
    return (CGS_Error){CGS_OK};
}

#define ADD_TOSTR (Temp, temp_tostr)
#include "cgs.h"

[[maybe_unused]]
static bool cb_toupper(char *c, [[maybe_unused]] void *arg) {
    if (*c >= 'a' && *c <= 'z') *c -= 32;
    return true;
}

[[maybe_unused]]
static bool cb_exit_on_bang(char *c, void *arg) {
    int *count = (int*)arg;
    if (*c == '!') return false;
    (*count)++;
    return true;
}

[[maybe_unused]]
typedef struct Point { int x, y; } Point;

[[maybe_unused]]
static CGS_Error point_tostr(CGS_Writer *dst, Point p, [[maybe_unused]] CGS_StrView opt)
{
    cgs_appendf(dst, "(%?, %?)", p.x, p.y);
    return (CGS_Error){CGS_OK};
}

#define ADD_TOSTR (Point, point_tostr)
#include "cgs.h"
