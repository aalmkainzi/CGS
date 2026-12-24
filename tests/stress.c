#include "test_common.h"

// ============================================================================
// Stress tests
//
// Each test runs many operations and checks the results against a reference
// computed independently (plain C string handling, snprintf, or a model of the
// documented behaviour). Loops record the first mismatch in `ok` instead of
// asserting on every iteration.
// ============================================================================

/* ── deterministic pseudo-random numbers ───────────────────────────────── */

static unsigned int stress_rng_state = 1;

static void stress_seed(unsigned int seed)
{
    stress_rng_state = seed;
}

static unsigned int stress_rng(void)
{
    stress_rng_state = stress_rng_state * 1103515245u + 12345u;
    return (stress_rng_state >> 16) & 0x7fff;
}

/* ── a reference model of a string with a fixed capacity ──────────────────
 * Replaces [a, b) with p. If it doesn't fit, only the first part of p that fits
 * is inserted and nothing after the range is lost, as the doc describes for
 * cgs_insert, cgs_replace_range, cgs_prepend and appending to a fixed-capacity
 * string. Returns the error code the documented function should return. */

typedef struct RefStr
{
    char        *buf;
    unsigned int len;
    unsigned int cap; /* includes the null terminator */
} RefStr;

static int ref_replace_range(RefStr *r, unsigned int a, unsigned int b, const char *p)
{
    unsigned int plen = (unsigned int)strlen(p);
    unsigned int kept = r->len - (b - a);
    unsigned int room = r->cap - 1 - kept;
    unsigned int k    = plen < room ? plen : room;
    memmove(r->buf + a + k, r->buf + b, r->len - b);
    memcpy(r->buf + a, p, k);
    r->len         = kept + k;
    r->buf[r->len] = '\0';
    return k < plen ? CGS_DST_TOO_SMALL : CGS_OK;
}

static const char *const stress_pieces[] = {
    "", "a", "xy", "hello", "0123456789", "-", "long piece of text",
    "this piece is longer than the whole tight buffer capacity!!",
};
#define STRESS_NPIECES (sizeof stress_pieces / sizeof stress_pieces[0])

/* Applies `iters` random edits to `dst` and to the model `ref`, and clears `ok`
 * at the first result or content that differs. Once the model is longer than
 * 4000 chars, only deletions are done, so a DStr model never fills up. */
#define RANDOM_EDITS_(dst, ref, iters, ok) \
do { \
    for (int it_ = 0; it_ < (iters) && (ok); it_++) \
    { \
        const char  *p_  = stress_pieces[stress_rng() % STRESS_NPIECES]; \
        unsigned int a_  = stress_rng() % ((ref).len + 1); \
        unsigned int b_  = stress_rng() % ((ref).len + 1); \
        unsigned int op_ = stress_rng() % 5; \
        if (a_ > b_) { unsigned int t_ = a_; a_ = b_; b_ = t_; } \
        if ((ref).len > 4000) op_ = 1; \
        CGS_Error err_; \
        int       want_; \
        switch (op_) \
        { \
        case 0: \
            err_  = cgs_insert(dst, p_, a_); \
            want_ = ref_replace_range(&(ref), a_, a_, p_); \
            break; \
        case 1: \
            err_  = cgs_del(dst, a_, b_); \
            want_ = ref_replace_range(&(ref), a_, b_, ""); \
            break; \
        case 2: \
            err_  = cgs_replace_range(dst, a_, b_, p_); \
            want_ = ref_replace_range(&(ref), a_, b_, p_); \
            break; \
        case 3: \
            err_  = cgs_append(dst, p_); \
            want_ = ref_replace_range(&(ref), (ref).len, (ref).len, p_); \
            break; \
        default: \
            err_  = cgs_prepend(dst, p_); \
            want_ = ref_replace_range(&(ref), 0, 0, p_); \
            break; \
        } \
        if ((int)err_.ec != want_ || !cgs_equal(dst, (ref).buf)) \
            (ok) = false; \
    } \
} while (0)

static void to_binary(unsigned int v, char *out)
{
    char tmp[40];
    int  n = 0;
    do
    {
        tmp[n++] = (char)('0' + (v & 1u));
        v >>= 1;
    } while (v);
    for (int i = 0; i < n; i++)
        out[i] = tmp[n - 1 - i];
    out[n] = '\0';
}

void test_stress()
{
    /* ════════════════════════════════════════════════════════════
     * random edits against a reference model
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: random insert/del/replace_range/append/prepend on a DStr match a model");
    {
        static char  model[8192];
        RefStr       ref = {model, 0, sizeof model};
        TestAllocator ta = make_test_allocator(-1);
        CGS_DStr     d  = cgs_dstr_init(0, &ta.base);
        bool         ok = true;
        model[0]        = '\0';
        stress_seed(1);
        RANDOM_EDITS_(&d, ref, 20000, ok);
        ASSERT_TRUE(ok);
        ASSERT_EQ(cgs_len(&d), ref.len);
        ASSERT_TRUE(cgs_cap(&d) > cgs_len(&d));
        ASSERT_TRUE(d.chars && d.chars[d.len] == '\0');
        cgs_dstr_deinit(&d);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("stress: random edits through a CGS_MutStrRef to a DStr match a model");
    {
        static char   model[8192];
        RefStr        ref = {model, 0, sizeof model};
        CGS_DStr      d   = cgs_dstr_init_from("seed");
        CGS_MutStrRef m   = cgs_mutstr_ref(&d);
        bool          ok  = true;
        strcpy(model, "seed");
        ref.len = 4;
        stress_seed(2);
        RANDOM_EDITS_(m, ref, 10000, ok);
        ASSERT_TRUE(ok);
        ASSERT_TRUE(cgs_equal(&d, model));
        cgs_dstr_deinit(&d);
    }

    TEST("stress: random edits on a tight StrBuf truncate as documented and keep its bounds");
    {
        enum { CAP = 40 };
        char   model[CAP];
        RefStr ref = {model, 0, CAP};
        bool   ok  = true;
        GUARDED_STRBUF(sb, mem, CAP, "");
        model[0] = '\0';
        stress_seed(3);
        for (int round = 0; round < 100 && ok; round++)
        {
            RANDOM_EDITS_(&sb, ref, 100, ok);
            if (cgs_len(&sb) > CAP - 1 || mem[cgs_len(&sb)] != '\0' || !guard_ok(mem, CAP))
                ok = false;
        }
        ASSERT_TRUE(ok);
        ASSERT_EQ(cgs_cap(&sb), CAP);
        ASSERT_TRUE(guard_ok(mem, CAP));
    }

    TEST("stress: random edits on a char array use its size as the capacity");
    {
        char   arr[48] = "";
        char   model[sizeof arr];
        RefStr ref = {model, 0, sizeof arr};
        bool   ok  = true;
        model[0]   = '\0';
        stress_seed(4);
        RANDOM_EDITS_(arr, ref, 10000, ok);
        ASSERT_TRUE(ok);
        ASSERT_TRUE(strlen(arr) < sizeof arr);
    }

    /* ════════════════════════════════════════════════════════════
     * long strings
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: find, count, starts_with, ends_with and del on a 100000-char DStr");
    {
        enum { N = 100000 };
        CGS_DStr d  = cgs_dstr_init();
        bool     ok = true;
        for (unsigned int i = 0; i < N; i++)
            if (cgs_putc(&d, (char)('a' + i % 26)).ec != CGS_OK)
                ok = false;
        ASSERT_TRUE(ok);
        ASSERT_EQ(cgs_append(&d, "NEEDLE").ec, CGS_OK);
        ASSERT_EQ(cgs_len(&d), N + 6);
        ASSERT_TRUE(cgs_cap(&d) > cgs_len(&d));
        ASSERT_EQ(cgs_chars(&d)[N + 6], '\0');

        CGS_Result(unsigned) f1 = cgs_find(&d, "NEEDLE");
        CGS_Result(unsigned) f2 = cgs_find(&d, 'z');
        CGS_Result(unsigned) f3 = cgs_find(&d, "zab");
        ASSERT_TRUE(f1.err.ec == CGS_OK && f1.val == N);
        ASSERT_TRUE(f2.err.ec == CGS_OK && f2.val == 25);
        ASSERT_TRUE(f3.err.ec == CGS_OK && f3.val == 25);
        ASSERT_EQ(cgs_find(&d, "NEEDLEX").err.ec, CGS_NOT_FOUND);
        ASSERT_EQ(cgs_find(&d, "zz").err.ec, CGS_NOT_FOUND);

        ASSERT_EQ(cgs_count(&d, 'a'), (N + 25) / 26);
        ASSERT_EQ(cgs_count(&d, "abcdefghijklmnopqrstuvwxyz"), N / 26);
        ASSERT_EQ(cgs_count(&d, ""), N + 7);
        ASSERT_TRUE(cgs_starts_with(&d, "abcdef"));
        ASSERT_TRUE(cgs_ends_with(&d, "NEEDLE"));
        ASSERT_TRUE(cgs_ends_with(&d, 'E'));

        ASSERT_EQ(cgs_del(&d, 0, N).ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "NEEDLE"));
        cgs_dstr_deinit(&d);
    }

    TEST("stress: cgs_replace round-trips on a long DStr");
    {
        enum { N = 2000 };
        static char orig[N * 3 + 1];
        for (unsigned int i = 0; i < N; i++)
            memcpy(orig + i * 3, "ab-", 3);
        orig[N * 3] = '\0';

        CGS_DStr d = cgs_dstr_init_from(orig);
        CGS_Result(unsigned) r;

        r = cgs_replace(&d, "-", "<->");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == N);
        ASSERT_EQ(cgs_len(&d), N * 5);
        ASSERT_EQ(cgs_count(&d, "<->"), N);

        r = cgs_replace(&d, "<->", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == N);
        ASSERT_TRUE(cgs_equal(&d, orig));

        /* inserted text is not searched again */
        r = cgs_replace(&d, "-", "--");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == N);
        ASSERT_EQ(cgs_count(&d, '-'), 2 * N);

        r = cgs_replace(&d, "ab", "");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == N);
        ASSERT_EQ(cgs_len(&d), 2 * N);

        /* non-overlapping, left to right: "----" holds 2 of "--", not 3 */
        r = cgs_replace(&d, "--", "-");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == N);
        ASSERT_EQ(cgs_len(&d), N);

        /* an empty target matches at every index from 0 to the length */
        r = cgs_replace(&d, "", ".");
        ASSERT_TRUE(r.err.ec == CGS_OK && r.val == N + 1);
        ASSERT_EQ(cgs_len(&d), 2 * N + 1);
        ASSERT_TRUE(cgs_starts_with(&d, ".-.") && cgs_ends_with(&d, "-."));
        cgs_dstr_deinit(&d);
    }

    TEST("stress: cgs_replace into a too-small StrBuf, for every odd amount of room");
    {
        /* 200 '-' between 'a's, each replaced by "123", growing by 2. With an odd
         * amount of room, (room - 1) / 2 occurrences are fully replaced, and the
         * next gets "12", filling the buffer. */
        enum { NDASH = 200, SRC_LEN = 2 * NDASH + 1 };
        static char src[SRC_LEN + 1];
        static char mem[SRC_LEN + 1 + 2 * NDASH + 64];
        static char want[sizeof mem];
        for (unsigned int i = 0; i < SRC_LEN; i++)
            src[i] = (i % 2) ? '-' : 'a';
        src[SRC_LEN] = '\0';

        bool ok = true;
        for (unsigned int room = 1; room <= 2 * NDASH + 1 && ok; room += 2)
        {
            unsigned int cap = SRC_LEN + 1 + room;
            memset(mem, 'G', sizeof mem);
            memcpy(mem, src, SRC_LEN + 1);
            CGS_StrBuf sb = cgs_strbuf_init_from_cstr(mem, cap);

            /* build what the doc describes */
            unsigned int full     = room / 2 < NDASH ? room / 2 : NDASH;
            bool         partial  = full < NDASH;
            unsigned int replaced = 0, w = 0;
            for (unsigned int i = 0; i < SRC_LEN; i++)
            {
                if (src[i] != '-')
                    want[w++] = src[i];
                else if (replaced < full)
                {
                    memcpy(want + w, "123", 3);
                    w += 3;
                    replaced++;
                }
                else if (partial && replaced == full)
                {
                    memcpy(want + w, "12", 2);
                    w += 2;
                    replaced++;
                }
                else
                    want[w++] = '-';
            }
            want[w] = '\0';

            CGS_Result(unsigned) r = cgs_replace(&sb, "-", "123");
            int want_ec = partial ? CGS_DST_TOO_SMALL : CGS_OK;
            if ((int)r.err.ec != want_ec || r.val != replaced || !cgs_equal(&sb, want))
                ok = false;
            for (unsigned int i = cap; i < sizeof mem; i++)
                if (mem[i] != 'G')
                    ok = false;
        }
        ASSERT_TRUE(ok);
    }

    /* ════════════════════════════════════════════════════════════
     * split, join and tokenizing
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: split and join round-trip 1000 random fields, empty ones included");
    {
        enum { NF = 1000 };
        static char fields[NF][4];
        static char src[NF * 4 + 1];
        unsigned int pos = 0;
        stress_seed(5);
        for (unsigned int i = 0; i < NF; i++)
        {
            unsigned int n = stress_rng() % 4;
            for (unsigned int j = 0; j < n; j++)
                fields[i][j] = "xyz"[stress_rng() % 3];
            fields[i][n] = '\0';
            if (i)
                src[pos++] = ',';
            memcpy(src + pos, fields[i], n);
            pos += n;
        }
        src[pos] = '\0';

        TestAllocator    ta  = make_test_allocator(-1);
        CGS_StrViewArray arr = cgs_split(src, ",", &ta.base);
        ASSERT_EQ(arr.len, NF);
        bool ok = arr.strs != NULL && arr.len == NF;
        for (unsigned int i = 0; i < NF && ok; i++)
            if (!cgs_equal(arr.strs[i], fields[i]) || arr.strs[i].chars < src ||
                arr.strs[i].chars > src + pos)
                ok = false;
        ASSERT_TRUE(ok);

        CGS_DStr joined = cgs_dstr_init(0, &ta.base);
        ASSERT_EQ(cgs_join(&joined, arr, ",").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&joined, src));

        ASSERT_EQ(cgs_join(&joined, arr, "::").ec, CGS_OK);
        ASSERT_EQ(cgs_len(&joined), pos + (NF - 1));
        CGS_StrViewArray arr2 = cgs_split(&joined, "::", &ta.base);
        ok = arr2.strs != NULL && arr2.len == NF;
        for (unsigned int i = 0; i < NF && ok; i++)
            if (!cgs_equal(arr2.strs[i], fields[i]))
                ok = false;
        ASSERT_TRUE(ok);

        unsigned int n = 0, total = 0;
        ok = true;
        cgs_split_foreach(src, ",", part)
        {
            if (n < NF && !cgs_equal(part, fields[n]))
                ok = false;
            n++;
            total += part.len;
        }
        ASSERT_TRUE(ok);
        ASSERT_EQ(n, NF);
        ASSERT_EQ(total, pos - (NF - 1));

        cgs_dealloc(&ta.base, arr.strs, CGS_StrView, arr.cap);
        cgs_dealloc(&ta.base, arr2.strs, CGS_StrView, arr2.cap);
        cgs_dstr_deinit(&joined);
        ASSERT_EQ(ta.live_blocks, 0);
    }

    TEST("stress: tokenizing 20000 random chars with skip_any/spn and cspn walks matches a scan");
    {
        enum { N = 20000 };
        static char text[N + 1];
        const char *delims = " ,\t";
        stress_seed(6);
        for (unsigned int i = 0; i < N; i++)
            text[i] = "ab ,\t"[stress_rng() % 5];
        text[N] = '\0';

        CGS_StrView  w    = cgs_strv(text);
        CGS_ZStrView z    = cgs_zstrv(text);
        const char  *p    = text;
        unsigned int ntok = 0;
        bool         ok   = true;
        for (;;)
        {
            while (*p && strchr(delims, *p))
                p++;
            cgs_skip_any(&w, delims);
            CGS_StrView gap = cgs_spn(&z, delims);
            (void)gap;
            if (w.chars != p || cgs_chars(z) != p)
            {
                ok = false;
                break;
            }
            if (!*p)
            {
                if (w.len != 0 || cgs_len(z) != 0)
                    ok = false;
                break;
            }
            const char *q = p;
            while (*q && !strchr(delims, *q))
                q++;
            CGS_StrView t1 = cgs_cspn(&w, delims);
            CGS_StrView t2 = cgs_cspn(&z, delims);
            if (t1.chars != p || t1.len != (unsigned int)(q - p) ||
                t2.chars != p || t2.len != (unsigned int)(q - p))
            {
                ok = false;
                break;
            }
            ntok++;
            p = q;
        }
        ASSERT_TRUE(ok);
        ASSERT_TRUE(ntok > 1000);
    }

    /* ════════════════════════════════════════════════════════════
     * formatting
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: 2000 cgs_appendf calls on a DStr match snprintf");
    {
        static char ref[65536];
        size_t      rl = 0;
        CGS_DStr    d  = cgs_dstr_init();
        bool        ok = true;
        for (int i = 0; i < 2000; i++)
        {
            if (cgs_appendf(&d, "%[]:%[];%%", i, -3 * i).ec != CGS_OK)
                ok = false;
            rl += (size_t)snprintf(ref + rl, sizeof ref - rl, "%d:%d;%%", i, -3 * i);
        }
        ASSERT_TRUE(ok);
        ASSERT_EQ(cgs_len(&d), (unsigned int)rl);
        ASSERT_TRUE(cgs_equal(&d, ref));

        ASSERT_EQ(cgs_sprintf(&d, "%[1]%[0]", "b", "a").ec, CGS_OK);
        ASSERT_TRUE(cgs_equal(&d, "ab"));
        cgs_dstr_deinit(&d);
    }

    TEST("stress: cgs_tostr and cgs_tostr_len of many integers match snprintf");
    {
        char buf[64], want[64];
        bool ok = true;

        for (long long v = -2000000; v <= 2000000; v += 9973)
        {
            snprintf(want, sizeof want, "%lld", v);
            if (cgs_tostr(buf, v).ec != CGS_OK || !cgs_equal(buf, want) ||
                cgs_tostr_len(v) != strlen(want))
                ok = false;
        }

        const long long edges[] = {LLONG_MIN, LLONG_MIN + 1, INT_MIN, -1, 0, 1, INT_MAX, LLONG_MAX};
        for (unsigned int i = 0; i < sizeof edges / sizeof edges[0]; i++)
        {
            snprintf(want, sizeof want, "%lld", edges[i]);
            if (cgs_tostr(buf, edges[i]).ec != CGS_OK || !cgs_equal(buf, want) ||
                cgs_tostr_len(edges[i]) != strlen(want))
                ok = false;
        }

        for (unsigned long long u = 1;; u *= 10)
        {
            unsigned long long vals[] = {u - 1, u, u + 1};
            for (unsigned int i = 0; i < 3; i++)
            {
                snprintf(want, sizeof want, "%llu", vals[i]);
                if (cgs_tostr(buf, vals[i]).ec != CGS_OK || !cgs_equal(buf, want) ||
                    cgs_tostr_len(vals[i]) != strlen(want))
                    ok = false;
            }
            if (u > ULLONG_MAX / 10)
                break;
        }
        snprintf(want, sizeof want, "%llu", ULLONG_MAX);
        cgs_tostr(buf, ULLONG_MAX);
        if (!cgs_equal(buf, want))
            ok = false;

        ASSERT_TRUE(ok);
    }

    TEST("stress: cgs_nfmt 'x', 'X', 'o' and 'b' of many values match a reference");
    {
        char buf[64], want[64];
        bool ok = true;
        for (unsigned int i = 0; i < 2000; i++)
        {
            unsigned int v = i < 1000 ? i * 37u : (unsigned int)stress_rng() * 131071u + i;
            if (i == 1999)
                v = UINT_MAX;

            snprintf(want, sizeof want, "%x", v);
            cgs_tostr(buf, cgs_nfmt(v, 'x'));
            if (!cgs_equal(buf, want) || cgs_tostr_len(cgs_nfmt(v, 'x')) != strlen(want))
                ok = false;

            snprintf(want, sizeof want, "%X", v);
            cgs_tostr(buf, cgs_nfmt(v, 'X'));
            if (!cgs_equal(buf, want))
                ok = false;

            snprintf(want, sizeof want, "%o", v);
            cgs_tostr(buf, cgs_nfmt(v, 'o'));
            if (!cgs_equal(buf, want))
                ok = false;

            to_binary(v, want);
            cgs_tostr(buf, cgs_nfmt(v, 'b'));
            if (!cgs_equal(buf, want))
                ok = false;
        }
        ASSERT_TRUE(ok);
    }

    /* ════════════════════════════════════════════════════════════
     * IO
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: write 3000 lines with cgs_fprintfln, read them back with cgs_fread_line");
    {
        enum { NL = 3000 };
        FILE *f = tmpfile();
        ASSERT_NOT_NULL(f);
        if (f)
        {
            bool         ok    = true;
            unsigned int total = 0;
            char         want[128];
            for (int i = 0; i < NL; i++)
                if (cgs_fprintfln(f, "line %[] %[]", i, cgs_repeatfmt((char)'x', i % 50)).ec != CGS_OK)
                    ok = false;
            ASSERT_TRUE(ok);
            rewind(f);

            CGS_DStr d = cgs_dstr_init();
            for (int i = 0; i < NL && ok; i++)
            {
                int n = snprintf(want, sizeof want, "line %d ", i);
                memset(want + n, 'x', (size_t)(i % 50));
                want[n + i % 50]     = '\n';
                want[n + i % 50 + 1] = '\0';
                total += (unsigned int)(n + i % 50 + 1);
                CGS_Error err = cgs_fread_line(&d, f);
                if (err.ec != CGS_OK || !cgs_equal(&d, want))
                    ok = false;
            }
            ASSERT_TRUE(ok);

            /* the stream ends before another '\n': not found, and dst was cleared */
            ASSERT_EQ(cgs_fread_line(&d, f).ec, CGS_NOT_FOUND);
            ASSERT_EQ(cgs_len(&d), 0);

            rewind(f);
            CGS_DStr all = cgs_dstr_init();
            ASSERT_EQ(cgs_append_fread_until(&all, f, EOF).ec, CGS_OK);
            ASSERT_EQ(cgs_len(&all), total);
            ASSERT_EQ(cgs_count(&all, '\n'), NL);
            ASSERT_TRUE(cgs_starts_with(&all, "line 0 \nline 1 x\n"));

            cgs_dstr_deinit(&all);
            cgs_dstr_deinit(&d);
            fclose(f);
        }
    }

    /* ════════════════════════════════════════════════════════════
     * allocation failures
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: cgs_replace on a DStr at every allocation failure point keeps exactly the replacements it reports");
    {
        static char snap[16384];
        static char want[32768];
        bool        ok          = true;
        bool        saw_failure = false;
        for (int k = 0; k <= 12 && ok; k++)
        {
            TestAllocator ta = make_test_allocator(-1);
            CGS_DStr      d  = cgs_dstr_init_from("a-b-c-d-e-f-g-h", &ta.base);
            unsigned int  dashes = 7;
            ta.fail_after = k;
            for (int round = 0; round < 10 && ok; round++)
            {
                unsigned int snap_len = cgs_len(&d);
                memcpy(snap, cgs_chars(&d), snap_len + 1);
                unsigned int replaced = 0; /* by a call that failed */
                CGS_Result(unsigned) r = cgs_replace(&d, "-", "--");
                if (r.err.ec == CGS_ALLOC_ERROR)
                {
                    saw_failure = true;
                    /* the first r.val occurrences replaced, the rest left as they are */
                    unsigned int want_len = 0, left = r.val;
                    for (unsigned int i = 0; i < snap_len; i++)
                    {
                        want[want_len++] = snap[i];
                        if (snap[i] == '-' && left > 0)
                        {
                            want[want_len++] = '-';
                            left--;
                        }
                    }
                    want[want_len] = '\0';
                    if (r.val > dashes || cgs_len(&d) != want_len ||
                        memcmp(cgs_chars(&d), want, want_len + 1) != 0)
                        ok = false;
                    replaced = r.val;
                    /* usable again once the allocator recovers */
                    ta.fail_after = -1;
                    r = cgs_replace(&d, "-", "--");
                }
                if (r.err.ec != CGS_OK || r.val != dashes + replaced)
                    ok = false;
                dashes = 2 * (dashes + replaced);
            }
            if (ok && cgs_count(&d, '-') != dashes)
                ok = false;
            ta.fail_after = -1;
            cgs_dstr_deinit(&d);
            if (ta.live_blocks != 0)
                ok = false;
        }
        ASSERT_TRUE(ok);
        ASSERT_TRUE(saw_failure);
    }

    TEST("stress: cgs_appendf on a DStr at every allocation failure point only fails with CGS_ALLOC_ERROR");
    {
        bool ok          = true;
        bool saw_failure = false;
        for (int k = 0; k <= 30 && ok; k++)
        {
            TestAllocator ta = make_test_allocator(-1);
            CGS_DStr      d  = cgs_dstr_init(0, &ta.base);
            ta.fail_after    = k;
            for (int i = 0; i < 200 && ok; i++)
            {
                CGS_Error err = cgs_appendf(&d, "%[]-", i);
                if (err.ec == CGS_ALLOC_ERROR)
                    saw_failure = true;
                else if (err.ec != CGS_OK)
                    ok = false;
                if (d.chars ? d.chars[d.len] != '\0' : d.len != 0)
                    ok = false;
            }
            ta.fail_after = -1;
            cgs_clear(&d);
            if (cgs_append(&d, "ok").ec != CGS_OK || !cgs_equal(&d, "ok"))
                ok = false;
            cgs_dstr_deinit(&d);
            if (ta.live_blocks != 0)
                ok = false;
        }
        ASSERT_TRUE(ok);
        ASSERT_TRUE(saw_failure);
    }

    /* ════════════════════════════════════════════════════════════
     * fixed capacity and appenders
     * ════════════════════════════════════════════════════════════ */

    TEST("stress: repeated writes to a full StrBuf fill it to capacity and then change nothing");
    {
        GUARDED_STRBUF(sb, mem, 37, "");
        bool ok = true;
        for (int i = 0; i < 10; i++)
        {
            CGS_Error err = cgs_append(&sb, "0123456789");
            if (err.ec != (i < 3 ? CGS_OK : CGS_DST_TOO_SMALL))
                ok = false;
        }
        ASSERT_TRUE(ok);
        ASSERT_EQ(cgs_len(&sb), 36);
        ASSERT_TRUE(cgs_equal(&sb, "012345678901234567890123456789012345"));
        for (int i = 0; i < 10; i++)
        {
            if (cgs_putc(&sb, 'x').ec != CGS_DST_TOO_SMALL ||
                cgs_appendf(&sb, "%[]", i).ec != CGS_DST_TOO_SMALL)
                ok = false;
        }
        ASSERT_TRUE(ok);
        ASSERT_TRUE(cgs_equal(&sb, "012345678901234567890123456789012345"));
        ASSERT_EQ(mem[36], '\0');
        ASSERT_TRUE(guard_ok(mem, 37));
    }

    TEST("stress: 5 rounds of 500 appendf calls through an appender on a DStr");
    {
        static char ref[32768];
        size_t      rl = 5;
        CGS_DStr    d  = cgs_dstr_init_from("head:");
        bool        ok = true;
        strcpy(ref, "head:");
        for (int round = 0; round < 5 && ok; round++)
        {
            CGS_AppenderState st  = {};
            CGS_MutStrRef     app = cgs_appender(&d, &st);
            for (int i = 0; i < 500; i++)
            {
                if (cgs_appendf(app, "%[],", round * 1000 + i).ec != CGS_OK)
                    ok = false;
                rl += (size_t)snprintf(ref + rl, sizeof ref - rl, "%d,", round * 1000 + i);
            }
            if (cgs_commit_appender(&d, app).ec != CGS_OK || !cgs_equal(&d, ref))
                ok = false;
        }
        ASSERT_TRUE(ok);
        ASSERT_EQ(cgs_len(&d), (unsigned int)rl);
        cgs_dstr_deinit(&d);
    }

    TEST("stress: many DStr created, grown and released leak nothing");
    {
        TestAllocator ta = make_test_allocator(-1);
        bool          ok = true;
        for (unsigned int i = 0; i < 200 && ok; i++)
        {
            CGS_DStr d = cgs_dstr_init(i % 17, &ta.base);
            for (unsigned int j = 0; j < i; j++)
                if (cgs_putc(&d, (char)('a' + j % 26)).ec != CGS_OK)
                    ok = false;
            if (cgs_len(&d) != i || cgs_cap(&d) <= i)
                ok = false;
            if (i % 3 == 0 && (cgs_dstr_shrink_to_fit(&d).ec != CGS_OK || cgs_cap(&d) != i + 1))
                ok = false;
            cgs_dstr_deinit(&d);
        }
        ASSERT_TRUE(ok);
        ASSERT_EQ(ta.live_blocks, 0);
        ASSERT_EQ(ta.live_bytes, 0);
    }
}
