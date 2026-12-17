
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "cgs.h"

// test_number counts TEST()s; test_counter and passed_count count assertions
extern int         test_number;
extern int         test_counter;
extern int         passed_count;
extern bool        test_print_all;      // -a / -all: print every test, not just failed ones
extern bool        test_exit_early;     // -e / -early: exit at the first failure
extern const char *test_current_name;
extern bool        test_header_printed;

#define TEST_PRINT_HEADER_() \
do { \
    if (!test_header_printed) { \
        fprintf(stderr, "Running test %d: %s\n", test_number, test_current_name); \
        test_header_printed = true; \
    } \
} while(0)

#define TEST(name) \
do { \
    test_number++; \
    test_current_name   = (name); \
    test_header_printed = false; \
    if (test_print_all) \
        TEST_PRINT_HEADER_(); \
} while(0)

#define TEST_FAIL_(...) \
do { \
    TEST_PRINT_HEADER_(); \
    fprintf(stderr, "  \033[31mFAILED\033[0m: " __VA_ARGS__); \
    fprintf(stderr, " at %s:%d\n", __FILE__, __LINE__); \
    if (test_exit_early) { \
        fflush(stderr); \
        exit(1); \
    } \
} while(0)

#define ASSERT_EQ(a, b) \
do { \
    test_counter++; \
    if ((a) == (b)) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Expected %d, got %d", (int)(b), (int)(a)); \
    } \
} while(0)

#define ASSERT_TRUE(cond) \
do { \
    test_counter++; \
    if (cond) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Condition false"); \
    } \
} while(0)

#define ASSERT_FALSE(cond) \
do { \
    test_counter++; \
    if (!(cond)) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Condition true"); \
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
        TEST_FAIL_("Expected NULL"); \
    } \
} while(0)

#define ASSERT_NOT_NULL(ptr) \
do { \
    test_counter++; \
    if ((ptr) != NULL) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Expected non-NULL"); \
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
    cgs_appendf(dst, "id=%[]", t.id);
    if (spec.len > 0)
        cgs_appendf(dst, "[%[]]", spec);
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
        cgs_appendf(dst, "%[]F", cgs_nfmt(t.celsius * 9.0 / 5.0 + 32.0, 'f', 1));
    else /* empty spec or "C" → celsius */
        cgs_appendf(dst, "%[]C", cgs_nfmt(t.celsius, 'f', 1));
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
    cgs_appendf(dst, "(%[], %[])", p.x, p.y);
    return (CGS_Error){CGS_OK};
}

#define ADD_TOSTR (Point, point_tostr)
#include "cgs.h"

/* ── a malloc-backed allocator that counts calls and can be made to fail ──
 * fail_after < 0: never fails.
 * fail_after == 0: every alloc/realloc fails (returns {NULL, 0}).
 * fail_after > 0: that many alloc/realloc calls succeed, then all fail. */

[[maybe_unused]]
typedef struct TestAllocator
{
    CGS_Allocator base;
    int           allocs;
    int           reallocs;
    int           deallocs;
    int           failures;
    int           live_blocks;
    long long     live_bytes;
    int           fail_after;
    size_t        last_alignment;
    size_t        last_size;
    size_t        last_old_size;
    void         *last_ptr;
} TestAllocator;

[[maybe_unused]]
static bool test_allocator_should_fail(TestAllocator *ta)
{
    if (ta->fail_after == 0)
    {
        ta->failures++;
        return true;
    }
    if (ta->fail_after > 0)
        ta->fail_after--;
    return false;
}

[[maybe_unused]]
static CGS_Allocation test_alloc_fn(CGS_Allocator *self, size_t alignment, size_t n)
{
    TestAllocator *ta  = (TestAllocator *)self;
    ta->last_alignment = alignment;
    ta->last_size      = n;
    if (test_allocator_should_fail(ta))
        return (CGS_Allocation){NULL, 0};
    void *p = malloc(n ? n : 1);
    if (!p)
        return (CGS_Allocation){NULL, 0};
    ta->allocs++;
    ta->live_blocks++;
    ta->live_bytes += (long long)n;
    ta->last_ptr = p;
    return (CGS_Allocation){p, n};
}

[[maybe_unused]]
static void test_dealloc_fn(CGS_Allocator *self, void *ptr, size_t n)
{
    TestAllocator *ta = (TestAllocator *)self;
    ta->last_ptr      = ptr;
    ta->last_size     = n;
    if (!ptr)
        return;
    ta->deallocs++;
    ta->live_blocks--;
    ta->live_bytes -= (long long)n;
    free(ptr);
}

[[maybe_unused]]
static CGS_Allocation test_realloc_fn(CGS_Allocator *self, void *ptr, size_t alignment, size_t old_n, size_t new_n)
{
    TestAllocator *ta  = (TestAllocator *)self;
    ta->last_alignment = alignment;
    ta->last_old_size  = old_n;
    ta->last_size      = new_n;
    if (test_allocator_should_fail(ta))
        return (CGS_Allocation){NULL, 0};
    void *p = realloc(ptr, new_n ? new_n : 1);
    if (!p)
        return (CGS_Allocation){NULL, 0};
    ta->reallocs++;
    if (!ptr)
        ta->live_blocks++;
    ta->live_bytes += (long long)new_n - (long long)(ptr ? old_n : 0);
    ta->last_ptr = p;
    return (CGS_Allocation){p, new_n};
}

[[maybe_unused]]
static TestAllocator make_test_allocator(int fail_after)
{
    return (TestAllocator){
        .base       = {.alloc = test_alloc_fn, .dealloc = test_dealloc_fn, .realloc = test_realloc_fn},
        .fail_after = fail_after,
    };
}

/* reads the whole of a stream from its start into buf (null-terminated) */
[[maybe_unused]]
static size_t read_back(FILE *f, char *buf, size_t cap)
{
    fflush(f);
    rewind(f);
    size_t n = fread(buf, 1, cap - 1, f);
    buf[n]   = '\0';
    return n;
}
