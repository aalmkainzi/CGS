
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif
#include "cgs.h"

// test_number counts TEST()s; test_counter and passed_count count assertions
extern int         test_number;
extern int         test_counter;
extern int         passed_count;
extern bool        test_print_all;      // -a / -all: print every test, not just failed ones
extern bool        test_exit_early;     // -e / -early: exit at the first failure
extern const char *test_current_name;
extern const char *test_current_file;   // where the current TEST() is
extern int         test_current_line;
extern bool        test_header_printed;

// reports an unexpected cgs_assert failure from cgs.c, if there is one, at file:line (main.c)
void cgs_test_report_pending_assert_(const char *file, int line);

// every check calls this after evaluating its operands, so a failure inside a check is
// reported at the line of that check, and any other at the next check
#define TEST_REPORT_PENDING_ASSERT_() cgs_test_report_pending_assert_(__FILE__, __LINE__)

#define TEST_PRINT_HEADER_() \
do { \
    if (!test_header_printed) { \
        fprintf(stderr, "Running test %d: %s\n", test_number, test_current_name); \
        test_header_printed = true; \
    } \
} while(0)

#define TEST(name) \
do { \
    /* a failure after the last check of the previous test belongs to that test */ \
    cgs_test_report_pending_assert_(test_current_file, test_current_line); \
    test_number++; \
    test_current_name   = (name); \
    test_current_file   = __FILE__; \
    test_current_line   = __LINE__; \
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
    auto actual_   = (a); \
    auto expected_ = (b); \
    TEST_REPORT_PENDING_ASSERT_(); \
    test_counter++; \
    if (actual_ == expected_) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Expected %d, got %d", (int)expected_, (int)actual_); \
    } \
} while(0)

#define ASSERT_TRUE(cond) \
do { \
    bool ok_ = (cond); \
    TEST_REPORT_PENDING_ASSERT_(); \
    test_counter++; \
    if (ok_) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Condition false"); \
    } \
} while(0)

#define ASSERT_FALSE(cond) \
do { \
    bool ok_ = !(cond); \
    TEST_REPORT_PENDING_ASSERT_(); \
    test_counter++; \
    if (ok_) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Condition true"); \
    } \
} while(0)

#define ASSERT_STR_EQ(a, b) \
ASSERT_TRUE(cgs_equal(a, b))

#define ASSERT_NULL(ptr) \
do { \
    bool ok_ = (ptr) == NULL; \
    TEST_REPORT_PENDING_ASSERT_(); \
    test_counter++; \
    if (ok_) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Expected NULL"); \
    } \
} while(0)

#define ASSERT_NOT_NULL(ptr) \
do { \
    bool ok_ = (ptr) != NULL; \
    TEST_REPORT_PENDING_ASSERT_(); \
    test_counter++; \
    if (ok_) { \
        passed_count++; \
    } else { \
        TEST_FAIL_("Expected non-NULL"); \
    } \
} while(0)

/* ── cgs_assert ─────────────────────────────────────────────────────────
 * cgs.c is built with a cgs_assert that reports to cgs_test_assert_ (main.c) and does
 * not stop the program. A failed cgs_assert outside these two macros fails the test.
 *
 *   EXPECT_ASSERT_FAIL(stmts)  the statements must fail at least one cgs_assert
 *   EXPECT_ASSERT_PASS(stmts)  the statements must not fail any cgs_assert
 *
 * The statements run in their own block: assign results to variables declared outside,
 * e.g.  CGS_Error err; EXPECT_ASSERT_FAIL(err = cgs_insert(s, "x", 9)); */
extern int         cgs_test_assert_evals;
extern int         cgs_test_assert_failures;
extern bool        cgs_test_assert_expected;
extern const char *cgs_test_assert_last_expr;
extern const char *cgs_test_assert_last_file;
extern int         cgs_test_assert_last_line;

#define EXPECT_ASSERT_(should_fail, ...) \
do { \
    TEST_REPORT_PENDING_ASSERT_(); /* don't hide an earlier failure in this block */ \
    int  failures_before_ = cgs_test_assert_failures; \
    bool expected_before_ = cgs_test_assert_expected; \
    cgs_test_assert_expected = true; \
    { __VA_ARGS__; } \
    cgs_test_assert_expected = expected_before_; \
    bool failed_ = cgs_test_assert_failures > failures_before_; \
    test_counter++; \
    if (failed_ == (should_fail)) { \
        passed_count++; \
    } else if (should_fail) { \
        TEST_FAIL_("Expected a cgs_assert failure"); \
    } else { \
        TEST_FAIL_("Unexpected cgs_assert(%s) failure (%s:%d)", cgs_test_assert_last_expr, \
                   cgs_test_assert_last_file, cgs_test_assert_last_line); \
    } \
} while(0)

#define EXPECT_ASSERT_FAIL(...) EXPECT_ASSERT_(true, __VA_ARGS__)
#define EXPECT_ASSERT_PASS(...) EXPECT_ASSERT_(false, __VA_ARGS__)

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

#define CGS_ADD_TOSTR Tagged, tagged_tostr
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

#define CGS_ADD_TOSTR Temp, temp_tostr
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

#define CGS_ADD_TOSTR Point, point_tostr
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

/* Runs an empty write on a new DStr `d`, whose allocator then fails: there is room for
 * the null terminator, so it must succeed. `expr` must evaluate to a CGS_Error. */
#define TEST_EMPTY_WRITE(name, expr) \
do { \
    TEST(name ": empty write to a new DStr needs no allocation"); \
    TestAllocator ta = make_test_allocator(-1); \
    CGS_DStr d = cgs_dstr_init(0, &ta.base); \
    ta.fail_after = 0; \
    CGS_Error err = (expr); \
    ASSERT_EQ(err.ec, CGS_OK); \
    ASSERT_NOT_NULL(d.chars); \
    ASSERT_TRUE(d.chars && d.chars[0] == '\0'); \
    ASSERT_EQ(cgs_len(&d), 0); \
    ASSERT_EQ(cgs_cap(&d), 1); \
    ta.fail_after = -1; \
    cgs_dstr_deinit(&d); \
    ASSERT_EQ(ta.live_blocks, 0); \
} while(0)

/* Runs an empty write on a DStr `d` whose creation failed. Nothing is written, so
 * nothing needs capacity: it succeeds without allocating, and `chars` stays NULL.
 * `expr` must evaluate to a CGS_Error. */
#define TEST_EMPTY_WRITE_TO_FAILED(name, expr) \
do { \
    TEST(name ": empty write to a DStr whose creation failed leaves it empty"); \
    TestAllocator ta = make_test_allocator(0); /* every allocation fails */ \
    CGS_DStr d = cgs_dstr_init(0, &ta.base); \
    ASSERT_NULL(d.chars); /* creation failed */ \
    ta.fail_after = -1; \
    CGS_Error err = (expr); \
    ASSERT_EQ(err.ec, CGS_OK); \
    ASSERT_EQ(d.len, 0); \
    /* it may or may not have allocated a null terminator */ \
    ASSERT_TRUE(d.chars == NULL || d.chars[0] == '\0'); \
    cgs_dstr_deinit(&d); \
    ASSERT_EQ(ta.live_blocks, 0); \
} while(0)

/* a stream that every write to fails */
[[maybe_unused]]
static FILE *open_read_only_file(const char *name)
{
    FILE *w = fopen(name, "w");
    if (w) { fputs("existing", w); fclose(w); }
    return fopen(name, "r");
}

/* a stream that every read from fails */
[[maybe_unused]]
static FILE *open_write_only_file(const char *name)
{
    return fopen(name, "w");
}

/* ── a custom writer that collects everything written to it ─────────── */

typedef struct CollectCtx
{
    char         buf[256];
    unsigned int len;
} CollectCtx;

[[maybe_unused]]
static CGS_Error collect_write(CGS_Writer *self, CGS_StrView data)
{
    CollectCtx *ctx = ((CGS_CustomWriter *)self)->ctx;

    if (ctx->len + data.len >= sizeof(ctx->buf))
        return (CGS_Error){CGS_DST_TOO_SMALL};
    if (data.len > 0)
        memcpy(ctx->buf + ctx->len, data.chars, data.len);
    ctx->len += data.len;
    ctx->buf[ctx->len] = '\0';
    return (CGS_Error){CGS_OK};
}

/* a custom writer that takes `max` chars, then fails with an error that reading can't cause */
typedef struct LimitCtx
{
    char         buf[16];
    unsigned int len;
    unsigned int max;
    unsigned int failures;
} LimitCtx;

[[maybe_unused]]
static CGS_Error limited_write(CGS_Writer *self, CGS_StrView data)
{
    LimitCtx *ctx = ((CGS_CustomWriter *)self)->ctx;

    for (unsigned int i = 0; i < data.len; i++)
    {
        if (ctx->len == ctx->max)
        {
            ctx->failures++;
            return (CGS_Error){CGS_ENCODING_ERROR};
        }
        ctx->buf[ctx->len++] = data.chars[i];
    }
    return (CGS_Error){CGS_OK};
}

/* ── one test per documented type ─────────────────────────────────────
 * Each macro runs the statements in `...` once for every type in a type group of
 * the doc, as a separate test. `text` must be a literal shorter than 60 chars.
 *
 *   FOR_EACH_ZSTR     `s` is every zstr_t type, holding `text`
 *   FOR_EACH_ANYSTR   `s` is every anystr_t type, holding `text`
 *   FOR_EACH_MUTSTR   `dst` is every mutstr_t type, holding `text`
 *   FOR_EACH_GROWABLE same, without [unsigned] char*, whose capacity is only
 *                     its length + 1. The others have room for 63 chars. These are
 *                     also exactly the mutstr_t types that are writer_t types.
 *   FOR_EACH_WRITER   `w` is every writer_t type, initially empty. The statements
 *                     set `err`. What was written must be `expected`.
 *                     [unsigned] char* is not a writer_t.
 *   FOR_EACH_PLAIN_WRITER  same, without the pointers to writer objects
 *                     (CGS_Writer*, CGS_ChainWriter*, CGS_CustomWriter*), which
 *                     cgs_writer(writer) does not accept. */

#define TYPE_CASE_(name, type, setup, cleanup, ...) \
do { \
    TEST(name " [" type "]"); \
    setup; \
    __VA_ARGS__; \
    cleanup; \
} while(0)

#define FOR_EACH_ZSTR(name, text, ...) \
do { \
    TYPE_CASE_(name, "char[]", char s[64] = text, , __VA_ARGS__); \
    TYPE_CASE_(name, "unsigned char[]", unsigned char s[64] = text, , __VA_ARGS__); \
    TYPE_CASE_(name, "char*", char b_[64] = text; char *s = b_, , __VA_ARGS__); \
    TYPE_CASE_(name, "unsigned char*", unsigned char b_[64] = text; unsigned char *s = b_, , __VA_ARGS__); \
    TYPE_CASE_(name, "const char*", const char *s = text, , __VA_ARGS__); \
    TYPE_CASE_(name, "const unsigned char*", const unsigned char *s = (const unsigned char *)text, , __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_ZStrView", CGS_ZStrView s = cgs_zstrv(text), , __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_StrBuf", char b_[64] = text; CGS_StrBuf s = cgs_strbuf_init_from_cstr(b_), , __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_StrBuf*", char b_[64] = text; CGS_StrBuf v_ = cgs_strbuf_init_from_cstr(b_); CGS_StrBuf *s = &v_, , __VA_ARGS__); \
    TYPE_CASE_(name, "const CGS_StrBuf*", char b_[64] = text; CGS_StrBuf v_ = cgs_strbuf_init_from_cstr(b_); const CGS_StrBuf *s = &v_, , __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_DStr", CGS_DStr s = cgs_dstr_init_from(text), cgs_dstr_deinit(&s), __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_DStr*", CGS_DStr v_ = cgs_dstr_init_from(text); CGS_DStr *s = &v_, cgs_dstr_deinit(&v_), __VA_ARGS__); \
    TYPE_CASE_(name, "const CGS_DStr*", CGS_DStr v_ = cgs_dstr_init_from(text); const CGS_DStr *s = &v_, cgs_dstr_deinit(&v_), __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_MutStrRef", char b_[64] = text; CGS_MutStrRef s = cgs_mutstr_ref(b_), , __VA_ARGS__); \
} while(0)

/* the StrView is followed by other characters, not by a null terminator */
#define FOR_EACH_ANYSTR(name, text, ...) \
do { \
    FOR_EACH_ZSTR(name, text, __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_StrView", char b_[64] = text "###"; CGS_StrView s = cgs_strv(b_, 0, sizeof(text) - 1), , __VA_ARGS__); \
} while(0)

#define FOR_EACH_GROWABLE(name, text, ...) \
do { \
    TYPE_CASE_(name, "char[]", char dst[64] = text, , __VA_ARGS__); \
    TYPE_CASE_(name, "unsigned char[]", unsigned char dst[64] = text, , __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_StrBuf*", char b_[64] = text; CGS_StrBuf v_ = cgs_strbuf_init_from_cstr(b_); CGS_StrBuf *dst = &v_, , __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_DStr*", CGS_DStr v_ = cgs_dstr_init_from(text); CGS_DStr *dst = &v_, cgs_dstr_deinit(&v_), __VA_ARGS__); \
    TYPE_CASE_(name, "CGS_MutStrRef", CGS_DStr v_ = cgs_dstr_init_from(text); CGS_MutStrRef dst = cgs_mutstr_ref(&v_), cgs_dstr_deinit(&v_), __VA_ARGS__); \
} while(0)

#define FOR_EACH_MUTSTR(name, text, ...) \
do { \
    FOR_EACH_GROWABLE(name, text, __VA_ARGS__); \
    TYPE_CASE_(name, "char*", char b_[64] = text; char *dst = b_, , __VA_ARGS__); \
    TYPE_CASE_(name, "unsigned char*", unsigned char b_[64] = text; unsigned char *dst = b_, , __VA_ARGS__); \
} while(0)

#define WRITER_CASE_(name, type, setup, written, cleanup, ...) \
do { \
    TEST(name " [" type "]"); \
    CGS_Error err = {CGS_OK}; \
    setup; \
    __VA_ARGS__; \
    ASSERT_EQ(err.ec, CGS_OK); \
    ASSERT_TRUE(written); \
    cleanup; \
} while(0)

/* every writer_t that is not a pointer to a writer object: what cgs_writer(writer) accepts */
#define FOR_EACH_PLAIN_WRITER(name, expected, ...) \
do { \
    WRITER_CASE_(name, "char[]", char w[64] = "", cgs_equal(w, expected), , __VA_ARGS__); \
    WRITER_CASE_(name, "unsigned char[]", unsigned char w[64] = "", cgs_equal(w, expected), , __VA_ARGS__); \
    WRITER_CASE_(name, "CGS_StrBuf*", char b_[64]; CGS_StrBuf v_ = cgs_strbuf_init_from_buf(b_); CGS_StrBuf *w = &v_, cgs_equal(&v_, expected), , __VA_ARGS__); \
    WRITER_CASE_(name, "CGS_DStr*", CGS_DStr v_ = cgs_dstr_init(); CGS_DStr *w = &v_, cgs_equal(&v_, expected), cgs_dstr_deinit(&v_), __VA_ARGS__); \
    WRITER_CASE_(name, "CGS_MutStrRef", CGS_DStr v_ = cgs_dstr_init(); CGS_MutStrRef w = cgs_mutstr_ref(&v_), cgs_equal(&v_, expected), cgs_dstr_deinit(&v_), __VA_ARGS__); \
    WRITER_CASE_(name, "FILE*", char out_[64]; FILE *w = tmpfile(), (read_back(w, out_, sizeof out_), strcmp(out_, expected) == 0), fclose(w), __VA_ARGS__); \
    WRITER_CASE_(name, "unsigned int*", unsigned int v_ = 0; unsigned int *w = &v_, v_ == sizeof(expected) - 1, , __VA_ARGS__); \
} while(0)

/* every writer_t */
#define FOR_EACH_WRITER(name, expected, ...) \
do { \
    FOR_EACH_PLAIN_WRITER(name, expected, __VA_ARGS__); \
    WRITER_CASE_(name, "CGS_ChainWriter*", char b_[64] = ""; unsigned int n_ = 0; CGS_ChainWriter v_ = cgs_writer(b_, &n_); CGS_ChainWriter *w = &v_, cgs_equal(b_, expected) && n_ == sizeof(expected) - 1, , __VA_ARGS__); \
    WRITER_CASE_(name, "CGS_CustomWriter*", CollectCtx c_ = {0}; CGS_CustomWriter v_ = {.base = {.write = collect_write}}; v_.ctx = &c_; CGS_CustomWriter *w = &v_, strcmp(c_.buf, expected) == 0, , __VA_ARGS__); \
    WRITER_CASE_(name, "CGS_Writer*", CGS_DStr v_ = cgs_dstr_init(); CGS_Writer *w = cgs_writer_ptr(&v_), cgs_equal(&v_, expected), cgs_dstr_deinit(&v_), __VA_ARGS__); \
} while(0)

/* ── a StrBuf of capacity `cap` over the start of the larger `mem` ──────
 * The bytes past its capacity are 'G', and must stay so. */
#define GUARDED_STRBUF(sb, mem, cap, text) \
    char mem[64]; \
    memset(mem, 'G', sizeof mem); \
    memcpy(mem, text, sizeof(text)); \
    CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, cap)

[[maybe_unused]]
static bool guard_ok(const char mem[64], unsigned int cap)
{
    for (unsigned int i = cap; i < 64; i++)
        if (mem[i] != 'G')
            return false;
    return true;
}

/* ── capturing what is written to stdout ────────────────────────────── */

#define STDOUT_CAPTURE_FILE "cgs_test_stdout.tmp"

[[maybe_unused]]
static int capture_stdout_begin(void)
{
    fflush(stdout);
#ifdef _WIN32
    int saved = _dup(1);
    int fd = _open(STDOUT_CAPTURE_FILE, _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY, _S_IREAD | _S_IWRITE);
    _dup2(fd, 1);
    _close(fd);
#else
    int saved = dup(1);
    int fd = open(STDOUT_CAPTURE_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    dup2(fd, 1);
    close(fd);
#endif
    return saved;
}

[[maybe_unused]]
static void capture_stdout_end(int saved, char *buf, size_t cap)
{
    fflush(stdout);
#ifdef _WIN32
    _dup2(saved, 1);
    _close(saved);
#else
    dup2(saved, 1);
    close(saved);
#endif
    buf[0] = '\0';
    FILE *f = fopen(STDOUT_CAPTURE_FILE, "rb");
    if (f)
    {
        buf[fread(buf, 1, cap - 1, f)] = '\0';
        fclose(f);
    }
    remove(STDOUT_CAPTURE_FILE);
}
