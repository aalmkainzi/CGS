#ifndef CGS__STR_C_INCLUDED
#define CGS__STR_C_INCLUDED

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifndef CGS_API
    // for functions exposed in the header
    #define CGS_API
#endif
#ifndef CGS_PRIVATE
    // for functions only in cgs.c
    #define CGS_PRIVATE static inline
#endif

#include "cgs.h"

#ifndef CGS_DEBUG
    #ifndef NDEBUG
        #define CGS_DEBUG 1
    #else
        #define CGS_DEBUG 0
    #endif
#endif

#ifndef cgs_unreachable
    #if CGS_DEBUG
        #include <assert.h>
        #define cgs_unreachable() assert(0)
    #else
        #if defined(_MSC_VER)
            #define cgs_unreachable() __assume(0)
        #elif defined(__GNUC__)
            #define cgs_unreachable() __builtin_unreachable()
        #elif defined(unreachable)
            #define cgs_unreachable() unreachable()
        #else
            #define cgs_unreachable() (*(int *)0 = 0)
        #endif
    #endif
#endif

#ifndef cgs_assume
    #if defined(_MSC_VER)
        #define cgs_assume(...) __assume(__VA_ARGS__)
    #elif defined(__clang__)
        #define cgs_assume(...) [[clang::assume(__VA_ARGS__)]]
    #elif defined(__GNUC__)
        #define cgs_assume(...) [[gnu::assume(__VA_ARGS__)]]
    #else
        #define cgs_assume(...)       \
            do                        \
            {                         \
                if (!(__VA_ARGS__))   \
                    cgs_unreachable() \
            } while (0)
    #endif
#endif

#ifndef cgs_assert
    #define cgs_assert(x, ...)                              \
        do                                                  \
        {                                                   \
            if (!(x))                                       \
            {                                               \
                __VA_OPT__(cgs_fwriteln(stderr, "\n" msg);) \
                cgs_unreachable();                          \
            }                                               \
        } while (0)
#endif

#define cgs_unreachable_if(x)  \
    do                         \
    {                          \
        if (!!(x))             \
            cgs_unreachable(); \
    } while (0)

CGS_PRIVATE CGS_Allocation cgs__default_allocator_alloc(CGS_Allocator *allocator, size_t align, size_t n);
CGS_PRIVATE void cgs__default_allocator_dealloc(CGS_Allocator *allocator, void *ptr, size_t n);
CGS_PRIVATE CGS_Allocation cgs__default_allocator_realloc(CGS_Allocator *allocator, void *ptr, size_t align, size_t old_size, size_t new_size);

thread_local static CGS_Allocator cgs__default_allocator = {
    .alloc   = cgs__default_allocator_alloc,
    .dealloc = cgs__default_allocator_dealloc,
    .realloc = cgs__default_allocator_realloc,
};

static const CGS_StrView cgs__error_to_string[] = {
#define CGS__ERROR_TO_STRV(e) [CGS_##e] = {.len = sizeof(#e) - 1, .chars = #e},

    CGS__ERROR_NAMES(CGS__ERROR_TO_STRV)

#undef CGS__ERROR_TO_STRV
};

static CGS_Error (* const cgs__mutstr_ref_write_func_mapping[])(CGS_Writer *dst, CGS_StrView str) = {
    [CGS__DSTR_TY]   = cgs__DStrWriter_write,
    [CGS__STRBUF_TY] = cgs__StrBufWriter_write,
    [CGS__BUF_TY]    = cgs__CStrWriter_write,
};

static constexpr unsigned long long cgs__ten_pows_ull[] = {
    1ull,
    10ull,
    100ull,
    1000ull,
    10000ull,
    100000ull,
    1000000ull,
    10000000ull,
    100000000ull,
    1000000000ull,
    10000000000ull,
    100000000000ull,
    1000000000000ull,
    10000000000000ull,
    100000000000000ull,
    1000000000000000ull,
    10000000000000000ull,
    100000000000000000ull,
    1000000000000000000ull,
    10000000000000000000ull,
};

static const CGS_StrView cgs__uc_to_string[256] = {
    {.chars = "0", .len = 1},   {.chars = "1", .len = 1},   {.chars = "2", .len = 1},   {.chars = "3", .len = 1},   {.chars = "4", .len = 1},
    {.chars = "5", .len = 1},   {.chars = "6", .len = 1},   {.chars = "7", .len = 1},   {.chars = "8", .len = 1},   {.chars = "9", .len = 1},
    {.chars = "10", .len = 2},  {.chars = "11", .len = 2},  {.chars = "12", .len = 2},  {.chars = "13", .len = 2},  {.chars = "14", .len = 2},
    {.chars = "15", .len = 2},  {.chars = "16", .len = 2},  {.chars = "17", .len = 2},  {.chars = "18", .len = 2},  {.chars = "19", .len = 2},
    {.chars = "20", .len = 2},  {.chars = "21", .len = 2},  {.chars = "22", .len = 2},  {.chars = "23", .len = 2},  {.chars = "24", .len = 2},
    {.chars = "25", .len = 2},  {.chars = "26", .len = 2},  {.chars = "27", .len = 2},  {.chars = "28", .len = 2},  {.chars = "29", .len = 2},
    {.chars = "30", .len = 2},  {.chars = "31", .len = 2},  {.chars = "32", .len = 2},  {.chars = "33", .len = 2},  {.chars = "34", .len = 2},
    {.chars = "35", .len = 2},  {.chars = "36", .len = 2},  {.chars = "37", .len = 2},  {.chars = "38", .len = 2},  {.chars = "39", .len = 2},
    {.chars = "40", .len = 2},  {.chars = "41", .len = 2},  {.chars = "42", .len = 2},  {.chars = "43", .len = 2},  {.chars = "44", .len = 2},
    {.chars = "45", .len = 2},  {.chars = "46", .len = 2},  {.chars = "47", .len = 2},  {.chars = "48", .len = 2},  {.chars = "49", .len = 2},
    {.chars = "50", .len = 2},  {.chars = "51", .len = 2},  {.chars = "52", .len = 2},  {.chars = "53", .len = 2},  {.chars = "54", .len = 2},
    {.chars = "55", .len = 2},  {.chars = "56", .len = 2},  {.chars = "57", .len = 2},  {.chars = "58", .len = 2},  {.chars = "59", .len = 2},
    {.chars = "60", .len = 2},  {.chars = "61", .len = 2},  {.chars = "62", .len = 2},  {.chars = "63", .len = 2},  {.chars = "64", .len = 2},
    {.chars = "65", .len = 2},  {.chars = "66", .len = 2},  {.chars = "67", .len = 2},  {.chars = "68", .len = 2},  {.chars = "69", .len = 2},
    {.chars = "70", .len = 2},  {.chars = "71", .len = 2},  {.chars = "72", .len = 2},  {.chars = "73", .len = 2},  {.chars = "74", .len = 2},
    {.chars = "75", .len = 2},  {.chars = "76", .len = 2},  {.chars = "77", .len = 2},  {.chars = "78", .len = 2},  {.chars = "79", .len = 2},
    {.chars = "80", .len = 2},  {.chars = "81", .len = 2},  {.chars = "82", .len = 2},  {.chars = "83", .len = 2},  {.chars = "84", .len = 2},
    {.chars = "85", .len = 2},  {.chars = "86", .len = 2},  {.chars = "87", .len = 2},  {.chars = "88", .len = 2},  {.chars = "89", .len = 2},
    {.chars = "90", .len = 2},  {.chars = "91", .len = 2},  {.chars = "92", .len = 2},  {.chars = "93", .len = 2},  {.chars = "94", .len = 2},
    {.chars = "95", .len = 2},  {.chars = "96", .len = 2},  {.chars = "97", .len = 2},  {.chars = "98", .len = 2},  {.chars = "99", .len = 2},
    {.chars = "100", .len = 3}, {.chars = "101", .len = 3}, {.chars = "102", .len = 3}, {.chars = "103", .len = 3}, {.chars = "104", .len = 3},
    {.chars = "105", .len = 3}, {.chars = "106", .len = 3}, {.chars = "107", .len = 3}, {.chars = "108", .len = 3}, {.chars = "109", .len = 3},
    {.chars = "110", .len = 3}, {.chars = "111", .len = 3}, {.chars = "112", .len = 3}, {.chars = "113", .len = 3}, {.chars = "114", .len = 3},
    {.chars = "115", .len = 3}, {.chars = "116", .len = 3}, {.chars = "117", .len = 3}, {.chars = "118", .len = 3}, {.chars = "119", .len = 3},
    {.chars = "120", .len = 3}, {.chars = "121", .len = 3}, {.chars = "122", .len = 3}, {.chars = "123", .len = 3}, {.chars = "124", .len = 3},
    {.chars = "125", .len = 3}, {.chars = "126", .len = 3}, {.chars = "127", .len = 3}, {.chars = "128", .len = 3}, {.chars = "129", .len = 3},
    {.chars = "130", .len = 3}, {.chars = "131", .len = 3}, {.chars = "132", .len = 3}, {.chars = "133", .len = 3}, {.chars = "134", .len = 3},
    {.chars = "135", .len = 3}, {.chars = "136", .len = 3}, {.chars = "137", .len = 3}, {.chars = "138", .len = 3}, {.chars = "139", .len = 3},
    {.chars = "140", .len = 3}, {.chars = "141", .len = 3}, {.chars = "142", .len = 3}, {.chars = "143", .len = 3}, {.chars = "144", .len = 3},
    {.chars = "145", .len = 3}, {.chars = "146", .len = 3}, {.chars = "147", .len = 3}, {.chars = "148", .len = 3}, {.chars = "149", .len = 3},
    {.chars = "150", .len = 3}, {.chars = "151", .len = 3}, {.chars = "152", .len = 3}, {.chars = "153", .len = 3}, {.chars = "154", .len = 3},
    {.chars = "155", .len = 3}, {.chars = "156", .len = 3}, {.chars = "157", .len = 3}, {.chars = "158", .len = 3}, {.chars = "159", .len = 3},
    {.chars = "160", .len = 3}, {.chars = "161", .len = 3}, {.chars = "162", .len = 3}, {.chars = "163", .len = 3}, {.chars = "164", .len = 3},
    {.chars = "165", .len = 3}, {.chars = "166", .len = 3}, {.chars = "167", .len = 3}, {.chars = "168", .len = 3}, {.chars = "169", .len = 3},
    {.chars = "170", .len = 3}, {.chars = "171", .len = 3}, {.chars = "172", .len = 3}, {.chars = "173", .len = 3}, {.chars = "174", .len = 3},
    {.chars = "175", .len = 3}, {.chars = "176", .len = 3}, {.chars = "177", .len = 3}, {.chars = "178", .len = 3}, {.chars = "179", .len = 3},
    {.chars = "180", .len = 3}, {.chars = "181", .len = 3}, {.chars = "182", .len = 3}, {.chars = "183", .len = 3}, {.chars = "184", .len = 3},
    {.chars = "185", .len = 3}, {.chars = "186", .len = 3}, {.chars = "187", .len = 3}, {.chars = "188", .len = 3}, {.chars = "189", .len = 3},
    {.chars = "190", .len = 3}, {.chars = "191", .len = 3}, {.chars = "192", .len = 3}, {.chars = "193", .len = 3}, {.chars = "194", .len = 3},
    {.chars = "195", .len = 3}, {.chars = "196", .len = 3}, {.chars = "197", .len = 3}, {.chars = "198", .len = 3}, {.chars = "199", .len = 3},
    {.chars = "200", .len = 3}, {.chars = "201", .len = 3}, {.chars = "202", .len = 3}, {.chars = "203", .len = 3}, {.chars = "204", .len = 3},
    {.chars = "205", .len = 3}, {.chars = "206", .len = 3}, {.chars = "207", .len = 3}, {.chars = "208", .len = 3}, {.chars = "209", .len = 3},
    {.chars = "210", .len = 3}, {.chars = "211", .len = 3}, {.chars = "212", .len = 3}, {.chars = "213", .len = 3}, {.chars = "214", .len = 3},
    {.chars = "215", .len = 3}, {.chars = "216", .len = 3}, {.chars = "217", .len = 3}, {.chars = "218", .len = 3}, {.chars = "219", .len = 3},
    {.chars = "220", .len = 3}, {.chars = "221", .len = 3}, {.chars = "222", .len = 3}, {.chars = "223", .len = 3}, {.chars = "224", .len = 3},
    {.chars = "225", .len = 3}, {.chars = "226", .len = 3}, {.chars = "227", .len = 3}, {.chars = "228", .len = 3}, {.chars = "229", .len = 3},
    {.chars = "230", .len = 3}, {.chars = "231", .len = 3}, {.chars = "232", .len = 3}, {.chars = "233", .len = 3}, {.chars = "234", .len = 3},
    {.chars = "235", .len = 3}, {.chars = "236", .len = 3}, {.chars = "237", .len = 3}, {.chars = "238", .len = 3}, {.chars = "239", .len = 3},
    {.chars = "240", .len = 3}, {.chars = "241", .len = 3}, {.chars = "242", .len = 3}, {.chars = "243", .len = 3}, {.chars = "244", .len = 3},
    {.chars = "245", .len = 3}, {.chars = "246", .len = 3}, {.chars = "247", .len = 3}, {.chars = "248", .len = 3}, {.chars = "249", .len = 3},
    {.chars = "250", .len = 3}, {.chars = "251", .len = 3}, {.chars = "252", .len = 3}, {.chars = "253", .len = 3}, {.chars = "254", .len = 3},
    {.chars = "255", .len = 3},
};

static const CGS_StrView cgs__sc_to_string[] = {
    {.chars = "0", .len = 1},    {.chars = "1", .len = 1},    {.chars = "2", .len = 1},    {.chars = "3", .len = 1},
    {.chars = "4", .len = 1},    {.chars = "5", .len = 1},    {.chars = "6", .len = 1},    {.chars = "7", .len = 1},
    {.chars = "8", .len = 1},    {.chars = "9", .len = 1},    {.chars = "10", .len = 2},   {.chars = "11", .len = 2},
    {.chars = "12", .len = 2},   {.chars = "13", .len = 2},   {.chars = "14", .len = 2},   {.chars = "15", .len = 2},
    {.chars = "16", .len = 2},   {.chars = "17", .len = 2},   {.chars = "18", .len = 2},   {.chars = "19", .len = 2},
    {.chars = "20", .len = 2},   {.chars = "21", .len = 2},   {.chars = "22", .len = 2},   {.chars = "23", .len = 2},
    {.chars = "24", .len = 2},   {.chars = "25", .len = 2},   {.chars = "26", .len = 2},   {.chars = "27", .len = 2},
    {.chars = "28", .len = 2},   {.chars = "29", .len = 2},   {.chars = "30", .len = 2},   {.chars = "31", .len = 2},
    {.chars = "32", .len = 2},   {.chars = "33", .len = 2},   {.chars = "34", .len = 2},   {.chars = "35", .len = 2},
    {.chars = "36", .len = 2},   {.chars = "37", .len = 2},   {.chars = "38", .len = 2},   {.chars = "39", .len = 2},
    {.chars = "40", .len = 2},   {.chars = "41", .len = 2},   {.chars = "42", .len = 2},   {.chars = "43", .len = 2},
    {.chars = "44", .len = 2},   {.chars = "45", .len = 2},   {.chars = "46", .len = 2},   {.chars = "47", .len = 2},
    {.chars = "48", .len = 2},   {.chars = "49", .len = 2},   {.chars = "50", .len = 2},   {.chars = "51", .len = 2},
    {.chars = "52", .len = 2},   {.chars = "53", .len = 2},   {.chars = "54", .len = 2},   {.chars = "55", .len = 2},
    {.chars = "56", .len = 2},   {.chars = "57", .len = 2},   {.chars = "58", .len = 2},   {.chars = "59", .len = 2},
    {.chars = "60", .len = 2},   {.chars = "61", .len = 2},   {.chars = "62", .len = 2},   {.chars = "63", .len = 2},
    {.chars = "64", .len = 2},   {.chars = "65", .len = 2},   {.chars = "66", .len = 2},   {.chars = "67", .len = 2},
    {.chars = "68", .len = 2},   {.chars = "69", .len = 2},   {.chars = "70", .len = 2},   {.chars = "71", .len = 2},
    {.chars = "72", .len = 2},   {.chars = "73", .len = 2},   {.chars = "74", .len = 2},   {.chars = "75", .len = 2},
    {.chars = "76", .len = 2},   {.chars = "77", .len = 2},   {.chars = "78", .len = 2},   {.chars = "79", .len = 2},
    {.chars = "80", .len = 2},   {.chars = "81", .len = 2},   {.chars = "82", .len = 2},   {.chars = "83", .len = 2},
    {.chars = "84", .len = 2},   {.chars = "85", .len = 2},   {.chars = "86", .len = 2},   {.chars = "87", .len = 2},
    {.chars = "88", .len = 2},   {.chars = "89", .len = 2},   {.chars = "90", .len = 2},   {.chars = "91", .len = 2},
    {.chars = "92", .len = 2},   {.chars = "93", .len = 2},   {.chars = "94", .len = 2},   {.chars = "95", .len = 2},
    {.chars = "96", .len = 2},   {.chars = "97", .len = 2},   {.chars = "98", .len = 2},   {.chars = "99", .len = 2},
    {.chars = "100", .len = 3},  {.chars = "101", .len = 3},  {.chars = "102", .len = 3},  {.chars = "103", .len = 3},
    {.chars = "104", .len = 3},  {.chars = "105", .len = 3},  {.chars = "106", .len = 3},  {.chars = "107", .len = 3},
    {.chars = "108", .len = 3},  {.chars = "109", .len = 3},  {.chars = "110", .len = 3},  {.chars = "111", .len = 3},
    {.chars = "112", .len = 3},  {.chars = "113", .len = 3},  {.chars = "114", .len = 3},  {.chars = "115", .len = 3},
    {.chars = "116", .len = 3},  {.chars = "117", .len = 3},  {.chars = "118", .len = 3},  {.chars = "119", .len = 3},
    {.chars = "120", .len = 3},  {.chars = "121", .len = 3},  {.chars = "122", .len = 3},  {.chars = "123", .len = 3},
    {.chars = "124", .len = 3},  {.chars = "125", .len = 3},  {.chars = "126", .len = 3},  {.chars = "127", .len = 3},
    {.chars = "-128", .len = 4}, {.chars = "-127", .len = 4}, {.chars = "-126", .len = 4}, {.chars = "-125", .len = 4},
    {.chars = "-124", .len = 4}, {.chars = "-123", .len = 4}, {.chars = "-122", .len = 4}, {.chars = "-121", .len = 4},
    {.chars = "-120", .len = 4}, {.chars = "-119", .len = 4}, {.chars = "-118", .len = 4}, {.chars = "-117", .len = 4},
    {.chars = "-116", .len = 4}, {.chars = "-115", .len = 4}, {.chars = "-114", .len = 4}, {.chars = "-113", .len = 4},
    {.chars = "-112", .len = 4}, {.chars = "-111", .len = 4}, {.chars = "-110", .len = 4}, {.chars = "-109", .len = 4},
    {.chars = "-108", .len = 4}, {.chars = "-107", .len = 4}, {.chars = "-106", .len = 4}, {.chars = "-105", .len = 4},
    {.chars = "-104", .len = 4}, {.chars = "-103", .len = 4}, {.chars = "-102", .len = 4}, {.chars = "-101", .len = 4},
    {.chars = "-100", .len = 4}, {.chars = "-99", .len = 3},  {.chars = "-98", .len = 3},  {.chars = "-97", .len = 3},
    {.chars = "-96", .len = 3},  {.chars = "-95", .len = 3},  {.chars = "-94", .len = 3},  {.chars = "-93", .len = 3},
    {.chars = "-92", .len = 3},  {.chars = "-91", .len = 3},  {.chars = "-90", .len = 3},  {.chars = "-89", .len = 3},
    {.chars = "-88", .len = 3},  {.chars = "-87", .len = 3},  {.chars = "-86", .len = 3},  {.chars = "-85", .len = 3},
    {.chars = "-84", .len = 3},  {.chars = "-83", .len = 3},  {.chars = "-82", .len = 3},  {.chars = "-81", .len = 3},
    {.chars = "-80", .len = 3},  {.chars = "-79", .len = 3},  {.chars = "-78", .len = 3},  {.chars = "-77", .len = 3},
    {.chars = "-76", .len = 3},  {.chars = "-75", .len = 3},  {.chars = "-74", .len = 3},  {.chars = "-73", .len = 3},
    {.chars = "-72", .len = 3},  {.chars = "-71", .len = 3},  {.chars = "-70", .len = 3},  {.chars = "-69", .len = 3},
    {.chars = "-68", .len = 3},  {.chars = "-67", .len = 3},  {.chars = "-66", .len = 3},  {.chars = "-65", .len = 3},
    {.chars = "-64", .len = 3},  {.chars = "-63", .len = 3},  {.chars = "-62", .len = 3},  {.chars = "-61", .len = 3},
    {.chars = "-60", .len = 3},  {.chars = "-59", .len = 3},  {.chars = "-58", .len = 3},  {.chars = "-57", .len = 3},
    {.chars = "-56", .len = 3},  {.chars = "-55", .len = 3},  {.chars = "-54", .len = 3},  {.chars = "-53", .len = 3},
    {.chars = "-52", .len = 3},  {.chars = "-51", .len = 3},  {.chars = "-50", .len = 3},  {.chars = "-49", .len = 3},
    {.chars = "-48", .len = 3},  {.chars = "-47", .len = 3},  {.chars = "-46", .len = 3},  {.chars = "-45", .len = 3},
    {.chars = "-44", .len = 3},  {.chars = "-43", .len = 3},  {.chars = "-42", .len = 3},  {.chars = "-41", .len = 3},
    {.chars = "-40", .len = 3},  {.chars = "-39", .len = 3},  {.chars = "-38", .len = 3},  {.chars = "-37", .len = 3},
    {.chars = "-36", .len = 3},  {.chars = "-35", .len = 3},  {.chars = "-34", .len = 3},  {.chars = "-33", .len = 3},
    {.chars = "-32", .len = 3},  {.chars = "-31", .len = 3},  {.chars = "-30", .len = 3},  {.chars = "-29", .len = 3},
    {.chars = "-28", .len = 3},  {.chars = "-27", .len = 3},  {.chars = "-26", .len = 3},  {.chars = "-25", .len = 3},
    {.chars = "-24", .len = 3},  {.chars = "-23", .len = 3},  {.chars = "-22", .len = 3},  {.chars = "-21", .len = 3},
    {.chars = "-20", .len = 3},  {.chars = "-19", .len = 3},  {.chars = "-18", .len = 3},  {.chars = "-17", .len = 3},
    {.chars = "-16", .len = 3},  {.chars = "-15", .len = 3},  {.chars = "-14", .len = 3},  {.chars = "-13", .len = 3},
    {.chars = "-12", .len = 3},  {.chars = "-11", .len = 3},  {.chars = "-10", .len = 3},  {.chars = "-9", .len = 2},
    {.chars = "-8", .len = 2},   {.chars = "-7", .len = 2},   {.chars = "-6", .len = 2},   {.chars = "-5", .len = 2},
    {.chars = "-4", .len = 2},   {.chars = "-3", .len = 2},   {.chars = "-2", .len = 2},   {.chars = "-1", .len = 2}
};

static constexpr char cgs__byte_to_hex[][2] = {
    {'0', '0'}, {'0', '1'}, {'0', '2'}, {'0', '3'}, {'0', '4'}, {'0', '5'}, {'0', '6'}, {'0', '7'}, {'0', '8'}, {'0', '9'}, {'0', 'a'},
    {'0', 'b'}, {'0', 'c'}, {'0', 'd'}, {'0', 'e'}, {'0', 'f'}, {'1', '0'}, {'1', '1'}, {'1', '2'}, {'1', '3'}, {'1', '4'}, {'1', '5'},
    {'1', '6'}, {'1', '7'}, {'1', '8'}, {'1', '9'}, {'1', 'a'}, {'1', 'b'}, {'1', 'c'}, {'1', 'd'}, {'1', 'e'}, {'1', 'f'}, {'2', '0'},
    {'2', '1'}, {'2', '2'}, {'2', '3'}, {'2', '4'}, {'2', '5'}, {'2', '6'}, {'2', '7'}, {'2', '8'}, {'2', '9'}, {'2', 'a'}, {'2', 'b'},
    {'2', 'c'}, {'2', 'd'}, {'2', 'e'}, {'2', 'f'}, {'3', '0'}, {'3', '1'}, {'3', '2'}, {'3', '3'}, {'3', '4'}, {'3', '5'}, {'3', '6'},
    {'3', '7'}, {'3', '8'}, {'3', '9'}, {'3', 'a'}, {'3', 'b'}, {'3', 'c'}, {'3', 'd'}, {'3', 'e'}, {'3', 'f'}, {'4', '0'}, {'4', '1'},
    {'4', '2'}, {'4', '3'}, {'4', '4'}, {'4', '5'}, {'4', '6'}, {'4', '7'}, {'4', '8'}, {'4', '9'}, {'4', 'a'}, {'4', 'b'}, {'4', 'c'},
    {'4', 'd'}, {'4', 'e'}, {'4', 'f'}, {'5', '0'}, {'5', '1'}, {'5', '2'}, {'5', '3'}, {'5', '4'}, {'5', '5'}, {'5', '6'}, {'5', '7'},
    {'5', '8'}, {'5', '9'}, {'5', 'a'}, {'5', 'b'}, {'5', 'c'}, {'5', 'd'}, {'5', 'e'}, {'5', 'f'}, {'6', '0'}, {'6', '1'}, {'6', '2'},
    {'6', '3'}, {'6', '4'}, {'6', '5'}, {'6', '6'}, {'6', '7'}, {'6', '8'}, {'6', '9'}, {'6', 'a'}, {'6', 'b'}, {'6', 'c'}, {'6', 'd'},
    {'6', 'e'}, {'6', 'f'}, {'7', '0'}, {'7', '1'}, {'7', '2'}, {'7', '3'}, {'7', '4'}, {'7', '5'}, {'7', '6'}, {'7', '7'}, {'7', '8'},
    {'7', '9'}, {'7', 'a'}, {'7', 'b'}, {'7', 'c'}, {'7', 'd'}, {'7', 'e'}, {'7', 'f'}, {'8', '0'}, {'8', '1'}, {'8', '2'}, {'8', '3'},
    {'8', '4'}, {'8', '5'}, {'8', '6'}, {'8', '7'}, {'8', '8'}, {'8', '9'}, {'8', 'a'}, {'8', 'b'}, {'8', 'c'}, {'8', 'd'}, {'8', 'e'},
    {'8', 'f'}, {'9', '0'}, {'9', '1'}, {'9', '2'}, {'9', '3'}, {'9', '4'}, {'9', '5'}, {'9', '6'}, {'9', '7'}, {'9', '8'}, {'9', '9'},
    {'9', 'a'}, {'9', 'b'}, {'9', 'c'}, {'9', 'd'}, {'9', 'e'}, {'9', 'f'}, {'a', '0'}, {'a', '1'}, {'a', '2'}, {'a', '3'}, {'a', '4'},
    {'a', '5'}, {'a', '6'}, {'a', '7'}, {'a', '8'}, {'a', '9'}, {'a', 'a'}, {'a', 'b'}, {'a', 'c'}, {'a', 'd'}, {'a', 'e'}, {'a', 'f'},
    {'b', '0'}, {'b', '1'}, {'b', '2'}, {'b', '3'}, {'b', '4'}, {'b', '5'}, {'b', '6'}, {'b', '7'}, {'b', '8'}, {'b', '9'}, {'b', 'a'},
    {'b', 'b'}, {'b', 'c'}, {'b', 'd'}, {'b', 'e'}, {'b', 'f'}, {'c', '0'}, {'c', '1'}, {'c', '2'}, {'c', '3'}, {'c', '4'}, {'c', '5'},
    {'c', '6'}, {'c', '7'}, {'c', '8'}, {'c', '9'}, {'c', 'a'}, {'c', 'b'}, {'c', 'c'}, {'c', 'd'}, {'c', 'e'}, {'c', 'f'}, {'d', '0'},
    {'d', '1'}, {'d', '2'}, {'d', '3'}, {'d', '4'}, {'d', '5'}, {'d', '6'}, {'d', '7'}, {'d', '8'}, {'d', '9'}, {'d', 'a'}, {'d', 'b'},
    {'d', 'c'}, {'d', 'd'}, {'d', 'e'}, {'d', 'f'}, {'e', '0'}, {'e', '1'}, {'e', '2'}, {'e', '3'}, {'e', '4'}, {'e', '5'}, {'e', '6'},
    {'e', '7'}, {'e', '8'}, {'e', '9'}, {'e', 'a'}, {'e', 'b'}, {'e', 'c'}, {'e', 'd'}, {'e', 'e'}, {'e', 'f'}, {'f', '0'}, {'f', '1'},
    {'f', '2'}, {'f', '3'}, {'f', '4'}, {'f', '5'}, {'f', '6'}, {'f', '7'}, {'f', '8'}, {'f', '9'}, {'f', 'a'}, {'f', 'b'}, {'f', 'c'},
    {'f', 'd'}, {'f', 'e'}, {'f', 'f'}
};

static constexpr char cgs__byte_to_heX[][2] = {
    {'0', '0'}, {'0', '1'}, {'0', '2'}, {'0', '3'}, {'0', '4'}, {'0', '5'}, {'0', '6'}, {'0', '7'}, {'0', '8'}, {'0', '9'}, {'0', 'A'},
    {'0', 'B'}, {'0', 'C'}, {'0', 'D'}, {'0', 'E'}, {'0', 'F'}, {'1', '0'}, {'1', '1'}, {'1', '2'}, {'1', '3'}, {'1', '4'}, {'1', '5'},
    {'1', '6'}, {'1', '7'}, {'1', '8'}, {'1', '9'}, {'1', 'A'}, {'1', 'B'}, {'1', 'C'}, {'1', 'D'}, {'1', 'E'}, {'1', 'F'}, {'2', '0'},
    {'2', '1'}, {'2', '2'}, {'2', '3'}, {'2', '4'}, {'2', '5'}, {'2', '6'}, {'2', '7'}, {'2', '8'}, {'2', '9'}, {'2', 'A'}, {'2', 'B'},
    {'2', 'C'}, {'2', 'D'}, {'2', 'E'}, {'2', 'F'}, {'3', '0'}, {'3', '1'}, {'3', '2'}, {'3', '3'}, {'3', '4'}, {'3', '5'}, {'3', '6'},
    {'3', '7'}, {'3', '8'}, {'3', '9'}, {'3', 'A'}, {'3', 'B'}, {'3', 'C'}, {'3', 'D'}, {'3', 'E'}, {'3', 'F'}, {'4', '0'}, {'4', '1'},
    {'4', '2'}, {'4', '3'}, {'4', '4'}, {'4', '5'}, {'4', '6'}, {'4', '7'}, {'4', '8'}, {'4', '9'}, {'4', 'A'}, {'4', 'B'}, {'4', 'C'},
    {'4', 'D'}, {'4', 'E'}, {'4', 'F'}, {'5', '0'}, {'5', '1'}, {'5', '2'}, {'5', '3'}, {'5', '4'}, {'5', '5'}, {'5', '6'}, {'5', '7'},
    {'5', '8'}, {'5', '9'}, {'5', 'A'}, {'5', 'B'}, {'5', 'C'}, {'5', 'D'}, {'5', 'E'}, {'5', 'F'}, {'6', '0'}, {'6', '1'}, {'6', '2'},
    {'6', '3'}, {'6', '4'}, {'6', '5'}, {'6', '6'}, {'6', '7'}, {'6', '8'}, {'6', '9'}, {'6', 'A'}, {'6', 'B'}, {'6', 'C'}, {'6', 'D'},
    {'6', 'E'}, {'6', 'F'}, {'7', '0'}, {'7', '1'}, {'7', '2'}, {'7', '3'}, {'7', '4'}, {'7', '5'}, {'7', '6'}, {'7', '7'}, {'7', '8'},
    {'7', '9'}, {'7', 'A'}, {'7', 'B'}, {'7', 'C'}, {'7', 'D'}, {'7', 'E'}, {'7', 'F'}, {'8', '0'}, {'8', '1'}, {'8', '2'}, {'8', '3'},
    {'8', '4'}, {'8', '5'}, {'8', '6'}, {'8', '7'}, {'8', '8'}, {'8', '9'}, {'8', 'A'}, {'8', 'B'}, {'8', 'C'}, {'8', 'D'}, {'8', 'E'},
    {'8', 'F'}, {'9', '0'}, {'9', '1'}, {'9', '2'}, {'9', '3'}, {'9', '4'}, {'9', '5'}, {'9', '6'}, {'9', '7'}, {'9', '8'}, {'9', '9'},
    {'9', 'A'}, {'9', 'B'}, {'9', 'C'}, {'9', 'D'}, {'9', 'E'}, {'9', 'F'}, {'A', '0'}, {'A', '1'}, {'A', '2'}, {'A', '3'}, {'A', '4'},
    {'A', '5'}, {'A', '6'}, {'A', '7'}, {'A', '8'}, {'A', '9'}, {'A', 'A'}, {'A', 'B'}, {'A', 'C'}, {'A', 'D'}, {'A', 'E'}, {'A', 'F'},
    {'B', '0'}, {'B', '1'}, {'B', '2'}, {'B', '3'}, {'B', '4'}, {'B', '5'}, {'B', '6'}, {'B', '7'}, {'B', '8'}, {'B', '9'}, {'B', 'A'},
    {'B', 'B'}, {'B', 'C'}, {'B', 'D'}, {'B', 'E'}, {'B', 'F'}, {'C', '0'}, {'C', '1'}, {'C', '2'}, {'C', '3'}, {'C', '4'}, {'C', '5'},
    {'C', '6'}, {'C', '7'}, {'C', '8'}, {'C', '9'}, {'C', 'A'}, {'C', 'B'}, {'C', 'C'}, {'C', 'D'}, {'C', 'E'}, {'C', 'F'}, {'D', '0'},
    {'D', '1'}, {'D', '2'}, {'D', '3'}, {'D', '4'}, {'D', '5'}, {'D', '6'}, {'D', '7'}, {'D', '8'}, {'D', '9'}, {'D', 'A'}, {'D', 'B'},
    {'D', 'C'}, {'D', 'D'}, {'D', 'E'}, {'D', 'F'}, {'E', '0'}, {'E', '1'}, {'E', '2'}, {'E', '3'}, {'E', '4'}, {'E', '5'}, {'E', '6'},
    {'E', '7'}, {'E', '8'}, {'E', '9'}, {'E', 'A'}, {'E', 'B'}, {'E', 'C'}, {'E', 'D'}, {'E', 'E'}, {'E', 'F'}, {'F', '0'}, {'F', '1'},
    {'F', '2'}, {'F', '3'}, {'F', '4'}, {'F', '5'}, {'F', '6'}, {'F', '7'}, {'F', '8'}, {'F', '9'}, {'F', 'A'}, {'F', 'B'}, {'F', 'C'},
    {'F', 'D'}, {'F', 'E'}, {'F', 'F'}
};


static constexpr bool cgs__ws_table[256] = {
    [' '] = true,
    ['\f'] = true,
    ['\t'] = true,
    ['\v'] = true,
    ['\r'] = true,
    ['\n'] = true,
};

static constexpr bool cgs__ws_no_lf_table[256] = {
    [' '] = true,
    ['\f'] = true,
    ['\t'] = true,
    ['\v'] = true,
    ['\r'] = true,
};

static constexpr bool cgs__ws_no_crlf_table[256] = {
    [' '] = true,
    ['\f'] = true,
    ['\t'] = true,
    ['\v'] = true,
};

static constexpr bool cgs__space_tab_table[256] = {
    [' '] = true,
    ['\t'] = true,
};

static constexpr bool cgs__digit_table[256] = {
    ['0'] = true,
    ['1'] = true,
    ['2'] = true,
    ['3'] = true,
    ['4'] = true,
    ['5'] = true,
    ['6'] = true,
    ['7'] = true,
    ['8'] = true,
    ['9'] = true,
};

static constexpr bool cgs__alpha_table[256] = {
    ['A'] = true,
    ['B'] = true,
    ['C'] = true,
    ['D'] = true,
    ['E'] = true,
    ['F'] = true,
    ['G'] = true,
    ['H'] = true,
    ['I'] = true,
    ['J'] = true,
    ['K'] = true,
    ['L'] = true,
    ['M'] = true,
    ['N'] = true,
    ['O'] = true,
    ['P'] = true,
    ['Q'] = true,
    ['R'] = true,
    ['S'] = true,
    ['T'] = true,
    ['U'] = true,
    ['V'] = true,
    ['W'] = true,
    ['X'] = true,
    ['Y'] = true,
    ['Z'] = true,
    ['a'] = true,
    ['b'] = true,
    ['c'] = true,
    ['d'] = true,
    ['e'] = true,
    ['f'] = true,
    ['g'] = true,
    ['h'] = true,
    ['i'] = true,
    ['j'] = true,
    ['k'] = true,
    ['l'] = true,
    ['m'] = true,
    ['n'] = true,
    ['o'] = true,
    ['p'] = true,
    ['q'] = true,
    ['r'] = true,
    ['s'] = true,
    ['t'] = true,
    ['u'] = true,
    ['v'] = true,
    ['w'] = true,
    ['x'] = true,
    ['y'] = true,
    ['z'] = true,
};

static constexpr bool cgs__alnum_table[256] = {
    ['0'] = true,
    ['1'] = true,
    ['2'] = true,
    ['3'] = true,
    ['4'] = true,
    ['5'] = true,
    ['6'] = true,
    ['7'] = true,
    ['8'] = true,
    ['9'] = true,
    ['A'] = true,
    ['B'] = true,
    ['C'] = true,
    ['D'] = true,
    ['E'] = true,
    ['F'] = true,
    ['G'] = true,
    ['H'] = true,
    ['I'] = true,
    ['J'] = true,
    ['K'] = true,
    ['L'] = true,
    ['M'] = true,
    ['N'] = true,
    ['O'] = true,
    ['P'] = true,
    ['Q'] = true,
    ['R'] = true,
    ['S'] = true,
    ['T'] = true,
    ['U'] = true,
    ['V'] = true,
    ['W'] = true,
    ['X'] = true,
    ['Y'] = true,
    ['Z'] = true,
    ['a'] = true,
    ['b'] = true,
    ['c'] = true,
    ['d'] = true,
    ['e'] = true,
    ['f'] = true,
    ['g'] = true,
    ['h'] = true,
    ['i'] = true,
    ['j'] = true,
    ['k'] = true,
    ['l'] = true,
    ['m'] = true,
    ['n'] = true,
    ['o'] = true,
    ['p'] = true,
    ['q'] = true,
    ['r'] = true,
    ['s'] = true,
    ['t'] = true,
    ['u'] = true,
    ['v'] = true,
    ['w'] = true,
    ['x'] = true,
    ['y'] = true,
    ['z'] = true,
};

static constexpr bool cgs__ident_table[256] = {
    ['0'] = true,
    ['1'] = true,
    ['2'] = true,
    ['3'] = true,
    ['4'] = true,
    ['5'] = true,
    ['6'] = true,
    ['7'] = true,
    ['8'] = true,
    ['9'] = true,
    ['A'] = true,
    ['B'] = true,
    ['C'] = true,
    ['D'] = true,
    ['E'] = true,
    ['F'] = true,
    ['G'] = true,
    ['H'] = true,
    ['I'] = true,
    ['J'] = true,
    ['K'] = true,
    ['L'] = true,
    ['M'] = true,
    ['N'] = true,
    ['O'] = true,
    ['P'] = true,
    ['Q'] = true,
    ['R'] = true,
    ['S'] = true,
    ['T'] = true,
    ['U'] = true,
    ['V'] = true,
    ['W'] = true,
    ['X'] = true,
    ['Y'] = true,
    ['Z'] = true,
    ['a'] = true,
    ['b'] = true,
    ['c'] = true,
    ['d'] = true,
    ['e'] = true,
    ['f'] = true,
    ['g'] = true,
    ['h'] = true,
    ['i'] = true,
    ['j'] = true,
    ['k'] = true,
    ['l'] = true,
    ['m'] = true,
    ['n'] = true,
    ['o'] = true,
    ['p'] = true,
    ['q'] = true,
    ['r'] = true,
    ['s'] = true,
    ['t'] = true,
    ['u'] = true,
    ['v'] = true,
    ['w'] = true,
    ['x'] = true,
    ['y'] = true,
    ['z'] = true,
    ['_'] = true,
};

CGS_PRIVATE void *cgs__memmove(char *dst, const char *src, size_t n)
{
    if (n)
        return memmove(dst, src, n);
    return dst;
}

CGS_API CGS__FixedMutStrRef cgs__buf_as_fmutstr_ref(CGS_Buffer buf, unsigned int *len_ptr)
{
    *len_ptr                = (unsigned int)((char *)memchr(buf.ptr, '\0', buf.cap) - buf.ptr);
    CGS__FixedMutStrRef ret = {.chars = buf.ptr, .cap = buf.cap, .len = len_ptr};
    return ret;
}

CGS_API CGS__FixedMutStrRef cgs__buf_as_fmutstr_ref_zero_len(CGS_Buffer buf, unsigned int *len_ptr)
{
    *len_ptr                = 0;
    CGS__FixedMutStrRef ret = {.chars = buf.ptr, .cap = buf.cap, .len = len_ptr};
    // if (ret.cap)
    //     ret.chars[0] = '\0';
    return ret;
}

CGS_API CGS__FixedMutStrRef cgs__strbuf_ptr_as_fmutstr_ref(CGS_StrBuf *strbuf)
{
    CGS__FixedMutStrRef ret = {.chars = strbuf->chars, .cap = strbuf->cap, .len = &strbuf->len};
    return ret;
}

CGS_API CGS__FixedMutStrRef cgs__mutstr_ref_as_fmutstr_ref2(CGS_MutStrRef mutstr_ref, unsigned int *len_ptr)
{
    switch (mutstr_ref.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_ptr_as_fmutstr_ref(mutstr_ref.str.dstr);
        case CGS__STRBUF_TY:
            return cgs__strbuf_ptr_as_fmutstr_ref(mutstr_ref.str.strbuf);
        case CGS__BUF_TY:
            return cgs__buf_as_fmutstr_ref(mutstr_ref.str.buf, len_ptr);
        default:
            cgs_unreachable();
    }
}

CGS_API CGS__FixedMutStrRef cgs__dstr_ptr_as_fmutstr_ref_zero_len(CGS_DStr *dstr)
{
    dstr->len = 0;
    if (dstr->cap)
        dstr->chars[0] = '\0';
    CGS__FixedMutStrRef s = cgs__dstr_ptr_as_fmutstr_ref(dstr);
    return s;
}

CGS_API CGS__FixedMutStrRef cgs__mutstr_ref_as_fmutstr_ref_zero_len(CGS_MutStrRef mutstr_ref, unsigned int *len_ptr)
{
    switch (mutstr_ref.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_ptr_as_fmutstr_ref_zero_len(mutstr_ref.str.dstr);
        case CGS__STRBUF_TY:
            return cgs__strbuf_ptr_as_fmutstr_ref(mutstr_ref.str.strbuf);
        case CGS__BUF_TY:
            return cgs__buf_as_fmutstr_ref_zero_len(mutstr_ref.str.buf, len_ptr);
        default:
            cgs_unreachable();
    }
}

CGS_API CGS__FixedMutStrRef cgs__dstr_ptr_as_fmutstr_ref(CGS_DStr *dstr)
{
    CGS__FixedMutStrRef ret = {.chars = dstr->chars, .cap = dstr->cap, .len = &dstr->len};
    return ret;
}

CGS_API CGS_Allocation cgs__default_allocator_alloc(CGS_Allocator *allocator, size_t align, size_t n)
{
    (void)align;
    (void)allocator;
    void *mem = malloc(n);
    return (CGS_Allocation) {
        .ptr = mem,
        .n   = n,
    };
}

CGS_API void cgs__default_allocator_dealloc(CGS_Allocator *allocator, void *ptr, size_t n)
{
    (void)allocator;
    (void)n;
    free(ptr);
}

CGS_API CGS_Allocation cgs__default_allocator_realloc(CGS_Allocator *allocator, void *ptr, size_t align, size_t old_size, size_t new_size)
{
    (void)allocator;
    (void)align;
    (void)old_size;
    void *mem = realloc(ptr, new_size);
    return (CGS_Allocation) {
        .ptr = mem,
        .n   = new_size,
    };
}

CGS_PRIVATE CGS_Allocation cgs__dstr_append_allocator_alloc(CGS_Allocator *allocator, size_t align, size_t n)
{
    cgs_unreachable();
    (void)allocator;
    (void)align;
    (void)n;
    return (CGS_Allocation) {0};
}

CGS_PRIVATE void cgs__dstr_append_allocator_dealloc(CGS_Allocator *allocator, void *ptr, size_t n)
{
    cgs_unreachable();
    (void)allocator;
    (void)ptr;
    (void)n;
}

CGS_PRIVATE CGS_Allocation
cgs__dstr_append_allocator_realloc(CGS_Allocator *allocator, void *ptr, size_t align, size_t old_size, size_t new_size)
{
    (void)align;

    CGS__DStrAppendAllocator *dstr_append_allocator = (typeof(dstr_append_allocator))allocator;

    CGS_DStr *owner = dstr_append_allocator->owner;

    cgs_assert(old_size == owner->cap - owner->len);
    cgs_assert(((char *)ptr - owner->chars) == owner->len);

    cgs_dstr_ensure_cap(owner, owner->cap + (unsigned int)(new_size - old_size));
    return (CGS_Allocation) {
        .ptr = owner->chars + owner->len,
        .n   = owner->cap - owner->len,
    };
}

CGS_API CGS_Allocation cgs__allocator_invoke_alloc(CGS_Allocator *allocator, size_t align, size_t obj_size, size_t nb)
{
    return allocator->alloc(allocator, align, nb * obj_size);
}

CGS_API void cgs__allocator_invoke_dealloc(CGS_Allocator *allocator, void *ptr, size_t obj_size, size_t nb)
{
    allocator->dealloc(allocator, ptr, nb * obj_size);
}

CGS_API CGS_Allocation
cgs__allocator_invoke_realloc(CGS_Allocator *allocator, void *ptr, size_t align, size_t obj_size, size_t old_nb, size_t new_nb)
{
    return allocator->realloc(allocator, ptr, align, old_nb * obj_size, new_nb * obj_size);
}

CGS_API CGS_Allocator *cgs_get_default_allocator()
{
    return &cgs__default_allocator;
}

CGS_PRIVATE void cgs__make_dstr_append_allocator(CGS_DStr *dstr, CGS__DStrAppendAllocator *out)
{
    *out = (CGS__DStrAppendAllocator) {
        .base =
            {
                .alloc   = cgs__dstr_append_allocator_alloc,
                .dealloc = cgs__dstr_append_allocator_dealloc,
                .realloc = cgs__dstr_append_allocator_realloc,
            },
        .owner = dstr
    };
}

CGS_PRIVATE CGS_DStr cgs__make_appender_dstr(CGS_DStr *owner, CGS__DStrAppendAllocator *allocator)
{
    cgs__make_dstr_append_allocator(owner, allocator);
    return (CGS_DStr) {
        .allocator = (CGS_Allocator*) allocator,
        .cap       = owner->cap - owner->len,
        .len       = 0,
        .chars     = owner->chars + owner->len,
    };
}

CGS_PRIVATE CGS_StrBuf cgs__make_appender_strbuf(CGS_MutStrRef owner)
{
    return (CGS_StrBuf) {
        .cap   = cgs__mutstr_ref_cap(owner) - cgs__mutstr_ref_len(owner),
        .len   = 0,
        .chars = cgs__mutstr_ref_as_cstr(owner) + cgs__mutstr_ref_len(owner)
    };
}

CGS_API CGS_MutStrRef cgs__make_appender_mutstr_ref(CGS_MutStrRef owner, CGS_AppenderState *state)
{
    switch (owner.ty)
    {
        case CGS__DSTR_TY:
            state->appender_dstr = cgs__make_appender_dstr(owner.str.dstr, &state->dstr_append_allocator);
            return cgs__dstr_ptr_as_mutstr_ref(&state->appender_dstr);
        case CGS__STRBUF_TY:
        case CGS__BUF_TY:;
            CGS_MutStrRef ret = {.ty = CGS__STRBUF_TY};
            ret.str.strbuf    = &state->appender_buf;
            *ret.str.strbuf   = cgs__make_appender_strbuf(owner);
            return ret;
        default:
            cgs_unreachable();
    }
}

CGS_PRIVATE unsigned int cgs__uint_min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

CGS_PRIVATE unsigned int cgs__uint_max(unsigned int a, unsigned int b)
{
    return a > b ? a : b;
}

CGS_PRIVATE unsigned int cgs__chars_strlen(const char *chars, unsigned int cap)
{
    const char *str_end = memchr(chars, '\0', cap);
    unsigned int len;

    if (str_end != NULL)
    {
        len = (unsigned int)(str_end - chars);
    }
    else
    {
        cgs_assert(0);
        len = cap - 1;
    }

    return len;
}

CGS_PRIVATE bool cgs__is_strv_within(CGS_StrView base, CGS_StrView sub)
{
    uintptr_t begin     = (uintptr_t)base.chars;
    uintptr_t end       = (uintptr_t)(base.chars + base.len);
    uintptr_t sub_begin = (uintptr_t)sub.chars;
    return sub_begin >= begin && sub_begin < end;
}

CGS__NODISCARD("discarding a new DStr may cause memory leak")
CGS_API CGS_DStr cgs__dstr_init(unsigned int cap, CGS_Allocator *allocator)
{
    cap = cap == 0 ? 1 : cap;

    CGS_DStr ret = {.allocator = allocator};
    
    CGS_Allocation allocation = cgs_alloc(allocator, unsigned char, cap);
    ret.chars                 = allocation.ptr;
    ret.cap                   = (unsigned int)allocation.n;

    if (ret.chars != NULL && ret.cap != 0)
    {
        ret.chars[0] = '\0';
    }

    return ret;
}

CGS_API CGS_DStr cgs__dstr_init_from(CGS_StrView from, CGS_Allocator *allocator)
{
    CGS_DStr ret = cgs__dstr_init(from.len + 1, allocator);

    cgs__dstr_copy(&ret, from);

    return ret;
}

CGS_API void cgs__dstr_deinit(CGS_DStr *dstr)
{
    cgs_dealloc(dstr->allocator, dstr->chars, unsigned char, dstr->cap);
    dstr->cap   = 0;
    dstr->len   = 0;
    dstr->chars = NULL;
}

CGS_API CGS_Error cgs__dstr_shrink_to_fit(CGS_DStr *dstr)
{
    CGS_Allocation allocation = cgs_realloc(dstr->allocator, dstr->chars, unsigned char, dstr->cap, dstr->len + 1);
    if (allocation.ptr == NULL)
    {
        return (CGS_Error) {CGS_ALLOC_ERROR};
    }
    
    dstr->chars = allocation.ptr;
    dstr->cap   = (unsigned int)allocation.n;
    return (CGS_Error) {CGS_OK};
}

CGS_PRIVATE CGS_Error cgs__dstr_maybe_grow(CGS_DStr *dstr, unsigned int len_to_append)
{
    return cgs__dstr_ensure_cap(dstr, dstr->len + len_to_append + 1);
}

CGS_API CGS_Error cgs__dstr_append(CGS_DStr *dstr, CGS_StrView src)
{
    if (src.len == 0)
        return (CGS_Error){CGS_OK};

    CGS_StrView to_append = src;
    CGS_Error err         = (CGS_Error) {CGS_OK};
    if (cgs__is_strv_within(cgs__strv_dstr_ptr2(dstr, 0), to_append))
    {
        unsigned int begin_idx = (unsigned int)(to_append.chars - dstr->chars);
        err                    = cgs__dstr_maybe_grow(dstr, to_append.len);
        to_append              = (CGS_StrView) {
            .len   = to_append.len,
            .chars = dstr->chars + begin_idx,
        };
    }
    else
    {
        err = cgs__dstr_ensure_cap(dstr, dstr->len + src.len + 1);
    }

    if (err.ec == CGS_OK)
    {
        memmove(dstr->chars + dstr->len, to_append.chars, to_append.len * sizeof(unsigned char));

        dstr->len += to_append.len;
        dstr->chars[dstr->len] = '\0';
    }

    return err;
}

CGS_API CGS_Error cgs__dstr_prepend_strv(CGS_DStr *dstr, CGS_StrView src)
{
    CGS_StrView to_prepend = src;
    CGS_Error err          = (CGS_Error) {CGS_OK};

    if (cgs__is_strv_within(cgs__strv_dstr_ptr1(dstr), src))
    {
        unsigned int begin_idx = (unsigned int)(src.chars - dstr->chars);
        err                    = cgs__dstr_maybe_grow(dstr, src.len);
        to_prepend             = (CGS_StrView) {
            .len   = src.len,
            .chars = dstr->chars + begin_idx,
        };
    }
    else
    {
        err = cgs__dstr_maybe_grow(dstr, to_prepend.len);
    }

    if (err.ec == CGS_OK)
    {
        memmove(dstr->chars + to_prepend.len, dstr->chars, dstr->len);
        memmove(dstr->chars, to_prepend.chars, to_prepend.len);

        dstr->len += to_prepend.len;
        dstr->chars[dstr->len] = '\0';
    }

    return err;
}

CGS_API CGS_Error cgs__dstr_insert(CGS_DStr *dstr, CGS_StrView src, unsigned int idx)
{
    if (idx > dstr->len)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_INDEX_OUT_OF_BOUNDS};
    }

    CGS_Error err;

    if (cgs__is_strv_within(cgs__strv_dstr_ptr1(dstr), src))
    {
        unsigned int src_idx = src.chars - dstr->chars;
        err                  = cgs__dstr_ensure_cap(dstr, dstr->len + src.len + 1);
        src.chars            = dstr->chars + src_idx;
    }
    else
        err = cgs__dstr_ensure_cap(dstr, dstr->len + src.len + 1);

    if (err.ec != CGS_OK)
        return err;

    return cgs__fmutstr_ref_insert(cgs__dstr_ptr_as_fmutstr_ref(dstr), src, idx);
}

CGS_API CGS_Error cgs__dstr_ensure_cap(CGS_DStr *dstr, unsigned int at_least)
{
    if (dstr->cap < at_least)
    {
        size_t new_cap            = cgs__uint_max(at_least, dstr->cap * 2);
        CGS_Allocation allocation = cgs_realloc(dstr->allocator, dstr->chars, unsigned char, dstr->cap, new_cap);

        if (allocation.ptr == NULL)
        {
            return (CGS_Error) {CGS_ALLOC_ERROR};
        }

        dstr->chars               = allocation.ptr;

        if (dstr->cap == 0)
            dstr->chars[0] = 0;

        dstr->cap                 = (unsigned int)allocation.n;

        if (dstr->cap < at_least)
        {
            return (CGS_Error) {CGS_ALLOC_ERROR};
        }
    }

    return (CGS_Error) {CGS_OK};
}

CGS_API char *cgs__cstr_as_cstr(const char *str)
{
    return (char *)str;
}

CGS_API char *cgs__ucstr_as_cstr(const unsigned char *str)
{
    return (char *)str;
}

CGS_API char *cgs__dstr_as_cstr(const CGS_DStr str)
{
    return str.chars;
}

CGS_API char *cgs__dstr_ptr_as_cstr(const CGS_DStr *str)
{
    return str->chars;
}

CGS_API char *cgs__strv_as_cstr(CGS_StrView str)
{
    return (char *)str.chars;
}

CGS_API char *cgs__strbuf_as_cstr(const CGS_StrBuf str)
{
    return str.chars;
}

CGS_API char *cgs__strbuf_ptr_as_cstr(const CGS_StrBuf *str)
{
    return str->chars;
}

CGS_API char *cgs__mutstr_ref_as_cstr(const CGS_MutStrRef str)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return str.str.dstr->chars;
        case CGS__STRBUF_TY:
            return str.str.strbuf->chars;
        case CGS__BUF_TY:
            return str.str.buf.ptr;
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_Error cgs__mutstr_ref_commit_appender(CGS_MutStrRef owner, CGS_MutStrRef appender)
{
    unsigned int appender_len = cgs__mutstr_ref_len(appender);
    switch (owner.ty)
    {
        case CGS__DSTR_TY:
            owner.str.dstr->len += appender_len;
            break;
        case CGS__STRBUF_TY:
            owner.str.strbuf->len += appender_len;
            break;
        case CGS__BUF_TY:
            break;
        default:
            cgs_unreachable();
    };

    return (CGS_Error) {CGS_OK};
}

CGS_API unsigned int cgs__cstr_cap(const char *s)
{
    return (unsigned int)strlen(s) + 1;
}

CGS_API unsigned int cgs__ucstr_cap(const unsigned char *s)
{
    return (unsigned int)strlen((const char *)s) + 1;
}

CGS_API unsigned int cgs__strv_cap(CGS_StrView sv)
{
    return sv.len + 1;
}

CGS_API unsigned int cgs__dstr_cap(const CGS_DStr str)
{
    return str.cap;
}

CGS_API unsigned int cgs__dstr_ptr_cap(const CGS_DStr *str)
{
    return str->cap;
}

CGS_API unsigned int cgs__strbuf_cap(const CGS_StrBuf str)
{
    return str.cap;
}

CGS_API unsigned int cgs__strbuf_ptr_cap(const CGS_StrBuf *str)
{
    return str->cap;
}

CGS_API unsigned int cgs__mutstr_ref_cap(const CGS_MutStrRef str)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return str.str.dstr->cap;
        case CGS__STRBUF_TY:
            return str.str.strbuf->cap;
        case CGS__BUF_TY:
            return str.str.buf.cap;
        default:
            cgs_unreachable();
    };
}

CGS_API unsigned int cgs__mutstr_ref_len(const CGS_MutStrRef str)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return str.str.dstr->len;
        case CGS__STRBUF_TY:
            return str.str.strbuf->len;
        case CGS__BUF_TY:
            return (unsigned int)strlen(str.str.buf.ptr);
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_Error cgs__fmutstr_ref_insert(CGS__FixedMutStrRef dst, CGS_StrView src, unsigned int idx)
{
    unsigned int len = *dst.len;
    if (idx > len)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_INDEX_OUT_OF_BOUNDS};
    }
    if (dst.cap - 1 == len)
    {
        if (src.len)
            return (CGS_Error) {CGS_DST_TOO_SMALL};
        else
            return (CGS_Error) {CGS_OK};
    }

    unsigned int nb_chars_to_insert = cgs__uint_min(dst.cap - len - 1, src.len);

    // shift right
    memmove(dst.chars + idx + nb_chars_to_insert, dst.chars + idx, len - idx + 1);

    if (cgs__is_strv_within((CGS_StrView) {dst.chars, *dst.len}, src))
    {
        unsigned int src_idx = src.chars - dst.chars;

        // calcualte how many bytes of src did not shift
        unsigned int still = idx > src_idx ? cgs__uint_min(idx - src_idx, nb_chars_to_insert) : 0;

        // insert the src
        memmove(dst.chars + idx, dst.chars + src_idx, still);
        memmove(dst.chars + idx + still, dst.chars + src_idx + nb_chars_to_insert + still, nb_chars_to_insert - still);
    }
    else
    {
        // insert the src
        memmove(dst.chars + idx, src.chars, nb_chars_to_insert);
    }

    len += nb_chars_to_insert;

    *dst.len = len;

    return nb_chars_to_insert == src.len ? (CGS_Error) {CGS_OK} : (CGS_Error) {CGS_DST_TOO_SMALL};
}

CGS_API CGS_Error cgs__mutstr_ref_insert(CGS_MutStrRef dst, CGS_StrView src, unsigned int idx)
{
    switch (dst.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_insert(dst.str.dstr, src, idx);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_insert(cgs__fmutstr_ref(dst.str.strbuf), src, idx);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_insert(cgs__fmutstr_ref(dst.str.buf, &(unsigned int) {0}), src, idx);
        default:
            cgs_unreachable();
    };
}

CGS_API bool cgs__equal(CGS_StrView str1, CGS_StrView str2)
{
    return (str1.len == str2.len) && (memcmp(str1.chars, str2.chars, str1.len) == 0);
}

CGS_API CGS_Result(unsigned) cgs__find(CGS_StrView hay, CGS_StrView needle)
{
    if (needle.len == 0)
        return (CGS_Result(unsigned)) {.val = 0};
    if (needle.len > hay.len)
        return (CGS_Result(unsigned)) {.err.ec = CGS_NOT_FOUND};

    unsigned int scan_end        = hay.len - needle.len;
    const char *max_possible_ptr = &hay.chars[scan_end];
    const char *first_char       = hay.chars;
    unsigned int remaining_len;

    while (first_char && first_char <= max_possible_ptr)
    {
        if (memcmp(first_char, needle.chars, needle.len) == 0)
            return (CGS_Result(unsigned)) {.val = first_char - hay.chars};

        remaining_len = scan_end - (unsigned int)(first_char - hay.chars);
        first_char    = memchr(first_char + 1, needle.chars[0], remaining_len);
    }

    return (CGS_Result(unsigned)) {.err = {CGS_NOT_FOUND}};
}

CGS_API CGS_Error cgs__fmutstr_ref_copy(CGS__FixedMutStrRef dst, CGS_StrView src)
{
    if (dst.cap == 0)
    {
        return src.len == 0 ? (CGS_Error) {CGS_OK} : (CGS_Error) {CGS_DST_TOO_SMALL};
    }
    unsigned int chars_to_copy = cgs__uint_min(src.len, dst.cap - 1);

    cgs__memmove(dst.chars, src.chars, chars_to_copy * sizeof(unsigned char));
    dst.chars[chars_to_copy] = '\0';

    *dst.len = chars_to_copy;

    return chars_to_copy == src.len ? (CGS_Error) {CGS_OK} : (CGS_Error) {CGS_DST_TOO_SMALL};
}

CGS_API CGS_Error cgs__dstr_copy(CGS_DStr *dstr, CGS_StrView src)
{
    CGS_Error err = cgs__dstr_ensure_cap(dstr, src.len + 1);

    if (err.ec == CGS_OK)
    {
        memmove(dstr->chars, src.chars, src.len * sizeof(unsigned char));

        dstr->len              = src.len;
        dstr->chars[dstr->len] = '\0';
    }

    return err;
}

CGS_API CGS_Error cgs__mutstr_ref_copy(CGS_MutStrRef dst, CGS_StrView src)
{
    switch (dst.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_copy(dst.str.dstr, src);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_copy(cgs__fmutstr_ref(dst.str.strbuf), src);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_copy(cgs__fmutstr_ref(dst.str.buf, &(unsigned int) {0}), src);
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_Error cgs__dstr_putc(CGS_DStr *dst, char c)
{
    CGS_Error err = cgs__dstr_ensure_cap(dst, dst->len + 2);
    if (err.ec != CGS_OK)
        return err;

    dst->chars[dst->len]     = c;
    dst->chars[dst->len + 1] = '\0';
    dst->len += 1;

    return err;
}

CGS_API CGS_Error cgs__fmutstr_ref_putc(CGS__FixedMutStrRef dst, char c)
{
    if (dst.cap - *dst.len <= 1)
    {
        return (CGS_Error) {CGS_DST_TOO_SMALL};
    }

    dst.chars[*dst.len]     = c;
    dst.chars[*dst.len + 1] = '\0';
    *dst.len += 1;

    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__mutstr_ref_putc(CGS_MutStrRef dst, char c)
{
    switch (dst.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_putc(dst.str.dstr, c);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_putc(cgs__fmutstr_ref(dst.str.strbuf), c);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_putc(cgs__fmutstr_ref(dst.str.buf, &(unsigned int) {0}), c);
        default:
            cgs_unreachable();
    }
}

CGS_API CGS_Error cgs__fmutstr_ref_append(CGS__FixedMutStrRef dst, CGS_StrView src)
{
    if (dst.cap == 0 && src.len)
        return (CGS_Error) {CGS_DST_TOO_SMALL};
    if (src.len == 0)
        return (CGS_Error){CGS_OK};

    unsigned int dst_len = *dst.len;

    unsigned int chars_to_copy = cgs__uint_min(src.len, dst.cap - dst_len - 1);
    memmove(dst.chars + dst_len, src.chars, chars_to_copy);

    dst_len += chars_to_copy;

    if (dst.len != NULL)
        *dst.len = dst_len;

    dst.chars[dst_len] = '\0';

    return chars_to_copy == src.len ? (CGS_Error) {CGS_OK} : (CGS_Error) {CGS_DST_TOO_SMALL};
}

CGS_API CGS_Error cgs__mutstr_ref_append(CGS_MutStrRef dst, CGS_StrView src)
{
    switch (dst.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_append(dst.str.dstr, src);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_append(cgs__fmutstr_ref(dst.str.strbuf), src);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_append(cgs__fmutstr_ref(dst.str.buf, &(unsigned int) {0}), src);
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_Error cgs__fmutstr_ref_delete_range(CGS__FixedMutStrRef str, unsigned int begin, unsigned int end)
{
    unsigned int len = *str.len;

    if (begin > end)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_BAD_RANGE};
    }
    if (end > len)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_INDEX_OUT_OF_BOUNDS};
    }
    if (len == 0)
    {
        return (CGS_Error) {CGS_OK};
    }

    unsigned int substr_len = end - begin;

    memmove(str.chars + begin, str.chars + begin + substr_len, len - begin - substr_len);

    len -= substr_len;

    str.chars[len] = '\0';

    if (str.len != NULL)
    {
        *str.len = len;
    }

    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__mutstr_ref_delete_range(CGS_MutStrRef str, unsigned int begin, unsigned int end)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__fmutstr_ref_delete_range(cgs__fmutstr_ref(str.str.dstr), begin, end);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_delete_range(cgs__fmutstr_ref(str.str.strbuf), begin, end);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_delete_range(cgs__fmutstr_ref(str.str.buf, &(unsigned int) {0}), begin, end);
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_StrViewArray cgs__strv_arr_from(const CGS_StrView *carr, unsigned int nb)
{
    return (CGS_StrViewArray) {
        .cap  = nb,
        .len  = nb,
        .strs = (CGS_StrView *)carr,
    };
}

CGS_API CGS_Error cgs__strv_split_iter(CGS_StrView str, CGS_StrView delim, bool (*cb)(CGS_StrView found, void *arg), void *arg)
{
    if (delim.len > str.len || str.len == 0)
    {
        return !cb(str, arg) ? (CGS_Error) {CGS_CALLBACK_EXIT} : (CGS_Error) {CGS_OK};
    }
    else if (delim.len == 0)
    {
        for (unsigned int i = 0; i < str.len; i++)
        {
            if (!cb(cgs__strv_strv3(str, i, i + 1), arg))
            {
                return (CGS_Error) {CGS_CALLBACK_EXIT};
            }
        }

        return (CGS_Error) {CGS_OK};
    }
    else
    {
        unsigned int prev = 0;
        for (unsigned int i = 0; i <= str.len - delim.len;)
        {
            CGS_StrView rem = cgs__strv_strv2(str, i);
            if (cgs__starts_with(rem, delim))
            {
                CGS_StrView sub = cgs__strv_strv3(str, prev, i);
                if (!cb(sub, arg))
                {
                    return (CGS_Error) {CGS_CALLBACK_EXIT};
                }
                i += delim.len;
                prev = i;
            }
            else
            {
                i += 1;
            }
        }

        if (!cb(cgs__strv_strv3(str, prev, str.len), arg))
        {
            return (CGS_Error) {CGS_CALLBACK_EXIT};
        }
        else
        {
            return (CGS_Error) {CGS_OK};
        }
    }
}

CGS_PRIVATE bool cgs__split_foreach_next_impl(CGS__SplitForeachIter *iter)
{
    CGS_Result(unsigned) found = cgs__find(*iter->base, iter->delim);
    if (found.err.ec == CGS_OK)
    {
        CGS_StrView view = {.chars = iter->base->chars, .len = found.val};
        iter->base->chars += found.val + iter->delim.len;
        iter->base->len -= found.val + iter->delim.len;
        *iter->view = view;
        return true;
    }
    else
    {
        CGS_StrView view = {.chars = iter->base->chars, .len = iter->base->len};
        iter->base->chars += iter->base->len;
        iter->base->len = 0;
        *iter->view     = view;
        return false;
    }
}

CGS_API CGS__SplitForeachIter cgs__split_foreach_begin(CGS_StrView *base, CGS_StrView *view, CGS_StrView delim)
{
    CGS__SplitForeachIter ret = {
        .base      = base,
        .view      = view,
        .delim     = delim,
        .done      = false,
        .next_done = false,
    };
    if (!cgs__split_foreach_next_impl(&ret))
        ret.next_done = true;
    return ret;
}

CGS_API void cgs__split_foreach_next(CGS__SplitForeachIter *iter)
{
    if (iter->next_done)
        iter->done = true;

    if (!iter->done && !cgs__split_foreach_next_impl(iter))
        iter->next_done = true;
}

CGS_PRIVATE bool cgs__combine_views_into_array(CGS_StrView str, void *arg)
{
    struct
    {
        CGS_Allocator *allocator;
        CGS_StrViewArray array;
    } *tctx = arg;

    CGS_StrViewArray *array  = &tctx->array;
    CGS_Allocator *allocator = tctx->allocator;

    if (array->cap <= array->len)
    {
        CGS_Allocation allocation = cgs_realloc(allocator, array->strs, CGS_StrView, array->cap, (size_t)2 * (array->len + 1));
        if (allocation.ptr == NULL)
        {
            return false;
        }
        array->strs               = allocation.ptr;
        array->cap                = (unsigned int)(allocation.n / sizeof(CGS_StrView));
    }

    array->strs[array->len++] = str;

    return true;
}

CGS__NODISCARD("str_split returns new String_View_Array")
CGS_API CGS_StrViewArray cgs__strv_split(CGS_StrView str, CGS_StrView delim, CGS_Allocator *allocator)
{
    struct
    {
        CGS_Allocator *allocator;
        CGS_StrViewArray array;
    } ctx = {.allocator = allocator};

    cgs__strv_split_iter(str, delim, cgs__combine_views_into_array, &ctx);

    return ctx.array;
}

CGS_API CGS_Error cgs__join(CGS_Writer *dst, CGS_StrViewArray arr, CGS_StrView delim)
{
    CGS_Error err = (CGS_Error) {CGS_OK};

    if (arr.len > 0)
        err = cgs__invoke_writer(dst, arr.strs[0]);

    for (unsigned int i = 1; i < arr.len && err.ec == CGS_OK; i++)
    {
        err = cgs__invoke_writer(dst, delim);
        if (err.ec == CGS_OK)
            err = cgs__invoke_writer(dst, arr.strs[i]);
    }

    return err;
}

CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_StrView cgs__skip(CGS_StrView src, char delim)
{
    while (src.len && src.chars[0] == delim)
    {
        src.len -= 1;
        src.chars += 1;
    }

    return src;
}

CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_StrView cgs__skip_any(CGS_StrView src, CGS_StrView delim_set)
{
    while (src.len > 0 && memchr(delim_set.chars, src.chars[0], delim_set.len))
    {
        src.len -= 1;
        src.chars += 1;
    }

    return src;
}

CGS_API void cgs__skip_walk(CGS_StrView *src, char delim)
{
    *src = cgs__skip(*src, delim);
}

CGS_API void cgs__skip_any_walk(CGS_StrView *src, CGS_StrView delim_set)
{
    *src = cgs_skip_any(*src, delim_set);
}

CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_ZStrView cgs__zstrv_skip(CGS_ZStrView src, char delim)
{
    CGS_StrView skipped = cgs__skip(cgs__strv_zstrv1(src), delim);
    return (CGS_ZStrView){skipped.chars, skipped.len};
}

CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_ZStrView cgs__zstrv_skip_any(CGS_ZStrView src, CGS_StrView delim_set)
{
    CGS_StrView skipped = cgs__skip_any(cgs__strv_zstrv1(src), delim_set);
    return (CGS_ZStrView){skipped.chars, skipped.len};
}

CGS_API void cgs__zstrv_skip_walk(CGS_ZStrView *src, char delim)
{
    *src = cgs__zstrv_skip(*src, delim);
}

CGS_API void cgs__zstrv_skip_any_walk(CGS_ZStrView *src, CGS_StrView delim_set)
{
    *src = cgs__zstrv_skip_any(*src, delim_set);
}

CGS_API CGS_StrView cgs__advance(CGS_StrView *src, unsigned int by)
{
    cgs_assert(src->len >= by);
    src->chars += by;
    src->len -= by;
    return (CGS_StrView){src->chars - by, by};
}

CGS_API CGS_StrView cgs__zstrv_advance(CGS_ZStrView *src, unsigned int by)
{
    cgs_assert(src->len >= by);
    src->chars += by;
    src->len -= by;
    return (CGS_StrView){src->chars - by, by};
}

CGS_PRIVATE CGS_StrView cgs__spn_r(CGS_StrView src, CGS_StrView charset)
{
    unsigned int len = 0;
    for (ptrdiff_t i = (ptrdiff_t)src.len - 1; i != -1; i--)
    {
        if (memchr(charset.chars, src.chars[i], charset.len))
            len += 1;
        else
            break;
    }

    return (CGS_StrView) {.chars = src.chars + src.len - len, .len = len};
}

CGS_API CGS_Result(unsigned) cgs__starts_with_tokens(CGS_StrView src, CGS_StrView delim_set, CGS_StrViewArray tokens)
{
    const char * const src_start   = src.chars;
    unsigned int end_of_last_match = 0;
    bool boundary                  = true;

    CGS_Error err = {CGS_OK};

    for (unsigned int i = 0; i < tokens.len; i++)
    {
        CGS_StrView tok = tokens.strs[i];
        cgs_assert(tok.len);

        unsigned int leading_delims = cgs_spn(tok, delim_set).len;

        unsigned int before_skip = src.len;
        cgs__skip_any_walk(&src, delim_set);

        if (leading_delims == tok.len)
        {
            // expected token is made up delims only
            if (!boundary && before_skip == src.len && src.len)
            {
                err.ec = CGS_NOT_FOUND;
                break;
            }
            boundary = true;
        }
        else
        {
            if (leading_delims && !boundary && before_skip == src.len && src.len)
            {
                err.ec = CGS_NOT_FOUND;
                break;
            }

            cgs__advance(&tok, leading_delims);
            unsigned int trailing_delims = cgs__spn_r(tok, delim_set).len;
            tok.len -= trailing_delims;
            if (!cgs__starts_with(src, tok))
            {
                err.ec = CGS_NOT_FOUND;
                break;
            }

            cgs__advance(&src, tok.len);
            const char * const after_tok = src.chars;

            boundary = trailing_delims;

            if (boundary)
            {
                if (src.len && !memchr(delim_set.chars, src.chars[0], delim_set.len))
                {
                    err.ec = CGS_NOT_FOUND;
                    break;
                }

                before_skip = src.len;
                cgs__skip_any_walk(&src, delim_set);
                if (before_skip == src.len && src.len)
                {
                    err.ec = CGS_NOT_FOUND;
                    break;
                }
            }

            end_of_last_match = after_tok - src_start;
        }
    }
    return (CGS_Result(unsigned)) {.err = err, .val = end_of_last_match};
}

CGS_PRIVATE bool cgs__delim_token(CGS_StrView token, CGS_StrView delim_set)
{
    if (cgs__spn(token, delim_set).len == token.len)
        return true;
    return false;
}

CGS_API CGS_Result(CGS_StrView) cgs__find_tokens(CGS_StrView src, CGS_StrView delim_set, CGS_StrViewArray tokens)
{
    if (tokens.len == 0)
        return (CGS_Result(CGS_StrView)) {.val = cgs__strv_strv3(src, 0, 0)};

    const char * const src_begin = src.chars;

    CGS_StrView first = tokens.strs[0];

    bool need_delim = false;
    if (cgs__delim_token(first, delim_set))
    {
        need_delim = true;

        for (unsigned int i = 1; i < tokens.len; i++)
        {
            first = tokens.strs[i];
            if (!cgs__delim_token(first, delim_set))
                goto first_found;
        }

        // every single token is a delim only token... just return CGS_OK at start of src
        return (CGS_Result(CGS_StrView)) {.val = cgs__strv_strv3(src, 0, 0)};
    }

first_found:;

    unsigned int leading_delims = cgs__spn(first, delim_set).len;

    need_delim |= !!leading_delims;

    cgs__advance(&first, leading_delims);
    first.len -= cgs__spn_r(first, delim_set).len;

    CGS_Result(unsigned) found;
    while ((found = cgs__find(src, first)).err.ec == CGS_OK)
    {
        CGS_StrView possible_match = cgs__strv_strv2(src, found.val);

        CGS_Result(unsigned) starts_with_toks = cgs__starts_with_tokens(possible_match, delim_set, tokens);
        if (starts_with_toks.err.ec == CGS_OK)
        {
            if (!need_delim || possible_match.chars == src_begin || memchr(delim_set.chars, possible_match.chars[-1], delim_set.len))
            {
                return (CGS_Result(CGS_StrView)) {.val = cgs__strv_strv3(possible_match, 0, starts_with_toks.val)};
            }
        }

        cgs__advance(&src, 1);
    }
    return (CGS_Result(CGS_StrView)) {.err.ec = CGS_NOT_FOUND};
}

CGS_API CGS_Error cgs__dstr_replace_range(CGS_DStr *dstr, unsigned int begin, unsigned int end, CGS_StrView replacement)
{
    CGS_Error err;
    if (cgs__is_strv_within(cgs__strv_dstr_ptr1(dstr), replacement))
    {
        unsigned int offset = replacement.chars - dstr->chars;
        err = cgs__dstr_ensure_cap(dstr, dstr->len - (end - begin) + replacement.len + 1);
        replacement.chars = dstr->chars + offset;
    }
    else
    {
        err = cgs__dstr_ensure_cap(dstr, dstr->len - (end - begin) + replacement.len + 1);
    }

    if (err.ec != CGS_OK)
        return err;

    return cgs__fmutstr_ref_replace_range(cgs__dstr_ptr_as_fmutstr_ref(dstr), begin, end, replacement);
}

CGS_PRIVATE CGS_Error
cgs__fmutstr_ref_replace_range_unsafe(CGS__FixedMutStrRef str, unsigned int begin, unsigned int end, CGS_StrView replacement)
{
    CGS_Error err = {CGS_OK};

    unsigned int len_to_delete = end - begin;
    if (len_to_delete > replacement.len)
    {
        // insert the replacement
        memmove(str.chars + begin, replacement.chars, replacement.len);
        // shift left
        memmove(str.chars + begin + replacement.len, str.chars + end, *str.len - end + 1);

        *str.len -= len_to_delete - replacement.len;
    }
    else if (len_to_delete < replacement.len)
    {
        unsigned int new_space;
        if (replacement.len - len_to_delete > str.cap - *str.len - 1)
        {
            err.ec    = CGS_DST_TOO_SMALL;
            new_space = str.cap - *str.len - 1;
        }
        else
        {
            new_space = replacement.len - len_to_delete;
        }

        if (cgs__is_strv_within((CGS_StrView) {str.chars, *str.len}, replacement))
        {
            unsigned int offset = replacement.chars - str.chars;
            unsigned int n      = cgs__uint_min(replacement.len, len_to_delete + new_space);

            // shift right
            memmove(str.chars + begin + new_space, str.chars + begin, *str.len - begin);

            unsigned int before = offset < begin ? cgs__uint_min(begin - offset, n) : 0;

            memmove(str.chars + begin + before, str.chars + offset + before + new_space, n - before);
            memmove(str.chars + begin, str.chars + offset, before);
        }
        else
        {
            // shift right
            memmove(str.chars + begin + new_space, str.chars + begin, *str.len - begin);

            // insert the replacement
            memmove(str.chars + begin, replacement.chars, cgs__uint_min(replacement.len, len_to_delete + new_space));
        }

        *str.len += new_space;

        str.chars[*str.len] = '\0';
    }
    else
    {
        memmove(str.chars + begin, replacement.chars, replacement.len);
    }

    return err;
}

CGS_PRIVATE CGS_StrView cgs__strv_fmutstr_ref2(CGS__FixedMutStrRef str, unsigned int begin);

CGS_Error cgs__fmutstr_ref_replace_range(CGS__FixedMutStrRef str, unsigned int begin, unsigned int end, CGS_StrView replacement)
{
    if (begin > end)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_BAD_RANGE};
    }
    if (end > *str.len)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_INDEX_OUT_OF_BOUNDS};
    }

    return cgs__fmutstr_ref_replace_range_unsafe(str, begin, end, replacement);
}

CGS_API CGS_Error cgs__mutstr_ref_replace_range(CGS_MutStrRef str, unsigned int begin, unsigned int end, CGS_StrView replacement)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_replace_range(str.str.dstr, begin, end, replacement);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_replace_range(cgs__fmutstr_ref(str.str.strbuf), begin, end, replacement);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_replace_range(cgs__fmutstr_ref(str.str.buf, &(unsigned int) {0}), begin, end, replacement);
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_Result(unsigned) cgs__fmutstr_ref_replace(CGS__FixedMutStrRef str, CGS_StrView target, CGS_StrView replacement)
{
    CGS_StrView as_strv = cgs__strv_fmutstr_ref2(str, 0);
    if (cgs__is_strv_within(as_strv, target) || cgs__is_strv_within(as_strv, replacement))
    {
        cgs_assert(0);
        return (CGS_Result(unsigned)) {.val = 0, .err = {CGS_ALIASING_ERROR}};
    }

    CGS_Error err     = {CGS_OK};
    int replace_count = 0;

    if (target.len == 0)
    {
        for (unsigned int i = 0; i <= *str.len && (err.ec == CGS_OK); i += replacement.len + 1)
        {
            err = cgs__fmutstr_ref_insert(str, replacement, i);
            replace_count += 1;
        }

        return (CGS_Result(unsigned)) {.val = replace_count, .err = err};
    }

    if (target.len < replacement.len)
    {
        for (unsigned int i = 0; i <= *str.len - target.len;)
        {
            CGS_Result(unsigned) found = cgs__find(cgs__strv_fmutstr_ref2(str, i), target);
            if (found.err.ec == CGS_OK)
            {
                unsigned int idx = found.val + i;

                if (str.cap > *str.len + (replacement.len - target.len))
                {
                    // shift right
                    memmove(
                        str.chars + idx + replacement.len, str.chars + idx + target.len, (*str.len - idx - target.len) * sizeof(unsigned char)
                    );

                    // put the replacement
                    memmove(str.chars + idx, replacement.chars, replacement.len * sizeof(unsigned char));

                    *str.len += (replacement.len - target.len);

                    i = idx + replacement.len;

                    replace_count += 1;
                }
                else
                {
                    unsigned int rem = target.len + (str.cap - *str.len - 1);

                    // shift right
                    memmove(
                        str.chars + idx + rem, str.chars + idx + target.len, (*str.len - idx - target.len) * sizeof(unsigned char)
                    );

                    // put the replacement
                    memmove(str.chars + idx, replacement.chars, rem * sizeof(unsigned char));

                    *str.len = str.cap - 1;

                    replace_count += 1;

                    err = (CGS_Error) {CGS_DST_TOO_SMALL};
                    break;
                }
            }
            else
            {
                break;
            }
        }
    }
    else if (target.len > replacement.len)
    {
        for (unsigned int i = 0; i <= *str.len - target.len;)
        {
            CGS_Result(unsigned) found = cgs__find(cgs__strv_fmutstr_ref2(str, i), target);
            if (found.err.ec == CGS_OK)
            {
                unsigned int idx = found.val + i;

                // shift left
                memmove(
                    str.chars + idx + replacement.len, str.chars + idx + target.len, (*str.len - idx - target.len) * sizeof(unsigned char)
                );

                // put the replacement
                memmove(str.chars + idx, replacement.chars, replacement.len * sizeof(unsigned char));

                *str.len -= (target.len - replacement.len);

                i = idx + replacement.len;

                replace_count += 1;
            }
            else
            {
                break;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i <= *str.len - target.len;)
        {
            CGS_Result(unsigned) found = cgs__find(cgs__strv_fmutstr_ref2(str, i), target);
            if (found.err.ec == CGS_OK)
            {
                err.ec           = CGS_OK;
                unsigned int idx = found.val + i;

                // put the replacement
                memmove(str.chars + idx, replacement.chars, replacement.len * sizeof(unsigned char));

                i = idx + replacement.len;

                replace_count += 1;
            }
            else
            {
                break;
            }
        }
    }

    if (str.cap > 0)
        str.chars[*str.len] = '\0';

    return (CGS_Result(unsigned)) {.val = replace_count, .err = err};
}

CGS_API CGS_Result(unsigned) cgs__dstr_replace(CGS_DStr *dstr, CGS_StrView target, CGS_StrView replacement)
{
    CGS_StrView as_strv = cgs__strv_dstr_ptr2(dstr, 0);
    if (cgs__is_strv_within(as_strv, target) || cgs__is_strv_within(as_strv, replacement))
    {
        cgs_assert(0);
        return (CGS_Result(unsigned)) {.val = 0, .err = {CGS_ALIASING_ERROR}};
    }

    CGS_Error err     = {CGS_OK};
    int replace_count = 0;

    if (target.len == 0)
    {
        err.ec = CGS_OK;
        for (unsigned int i = 0; i <= dstr->len && (err.ec == CGS_OK); i += replacement.len + 1)
        {
            err = cgs__dstr_insert(dstr, replacement, i);
            replace_count += 1;
        }
        goto out;
    }

    if (target.len < replacement.len)
    {
        for (unsigned int i = 0; i <= dstr->len - target.len;)
        {
            CGS_Result(unsigned) found = cgs__find(cgs__strv_dstr_ptr2(dstr, i), target);
            if (found.err.ec == CGS_OK)
            {
                unsigned int idx = found.val + i;

                err = cgs__dstr_ensure_cap(dstr, dstr->len + (replacement.len - target.len) + 1);

                if (err.ec != CGS_OK)
                {
                    goto out;
                }

                // shift right
                memmove(
                    dstr->chars + idx + replacement.len, dstr->chars + idx + target.len, (dstr->len - idx - target.len) * sizeof(unsigned char)
                );

                // put the replacement
                memmove(dstr->chars + idx, replacement.chars, replacement.len * sizeof(unsigned char));

                dstr->len += (replacement.len - target.len);

                i = idx + replacement.len;

                replace_count += 1;
            }
            else
            {
                break;
            }
        }
    }
    else if (target.len > replacement.len)
    {
        for (unsigned int i = 0; i <= dstr->len - target.len;)
        {
            CGS_Result(unsigned) found = cgs__find(cgs__strv_dstr_ptr2(dstr, i), target);
            if (found.err.ec == CGS_OK)
            {
                unsigned int idx = found.val + i;

                // shift left
                memmove(
                    dstr->chars + idx + replacement.len, dstr->chars + idx + target.len, (dstr->len - idx - target.len) * sizeof(unsigned char)
                );

                // put the replacement
                memmove(dstr->chars + idx, replacement.chars, replacement.len * sizeof(unsigned char));

                dstr->len -= (target.len - replacement.len);

                i = idx + replacement.len;

                replace_count += 1;
            }
            else
            {
                break;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i <= dstr->len - target.len;)
        {
            CGS_Result(unsigned) found = cgs__find(cgs__strv_dstr_ptr2(dstr, i), target);
            if (found.err.ec == CGS_OK)
            {
                unsigned int idx = found.val + i;

                // put the replacement
                memmove(dstr->chars + idx, replacement.chars, replacement.len * sizeof(unsigned char));

                i = idx + replacement.len;

                replace_count += 1;
            }
            else
            {
                break;
            }
        }
    }


out:
    if (dstr->chars)
        dstr->chars[dstr->len] = '\0';
    return (CGS_Result(unsigned)) {.val = replace_count, .err = err};
}

CGS_API CGS_Result(unsigned) cgs__mutstr_ref_replace(CGS_MutStrRef str, CGS_StrView target, CGS_StrView replacement)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_replace(str.str.dstr, target, replacement);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_replace(cgs__fmutstr_ref(str.str.strbuf), target, replacement);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_replace(cgs__fmutstr_ref(str.str.buf, &(unsigned int) {0}), target, replacement);
        default:
            cgs_unreachable();
    };
}

CGS_API CGS_Error cgs__dstr_replace_first(CGS_DStr *dstr, CGS_StrView target, CGS_StrView replacement)
{
    CGS_Error err = {CGS_NOT_FOUND};

    CGS_Result(unsigned) found = cgs__find(cgs__strv_dstr_ptr2(dstr, 0), target);
    if (found.err.ec == CGS_OK)
    {
        unsigned int begin = found.val;
        unsigned int end   = begin + target.len;
        err                = cgs__dstr_replace_range(dstr, begin, end, replacement);
    }

    return err;
}

CGS_API CGS_Error cgs__fmutstr_ref_replace_first(CGS__FixedMutStrRef str, CGS_StrView target, CGS_StrView replacement)
{
    CGS_Error err = {CGS_NOT_FOUND};

    CGS_Result(unsigned) found = cgs__find(cgs__strv_fmutstr_ref2(str, 0), target);
    if (found.err.ec == CGS_OK)
    {
        err = cgs__fmutstr_ref_replace_range(str, found.val, found.val + target.len, replacement);
    }

    if (str.cap > 0)
        str.chars[*str.len] = '\0';

    return err;
}

CGS_API CGS_Error cgs__mutstr_ref_replace_first(CGS_MutStrRef str, CGS_StrView target, CGS_StrView replacement)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__dstr_replace_first(str.str.dstr, target, replacement);
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_replace_first(cgs__fmutstr_ref(str.str.strbuf), target, replacement);
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_replace_first(cgs__fmutstr_ref(str.str.buf, &(unsigned int) {0}), target, replacement);
        default:
            cgs_unreachable();
    };
}

CGS_API unsigned int cgs__count(CGS_StrView hay, CGS_StrView needle)
{
    if (needle.len == 0)
        return hay.len + 1;

    unsigned int count         = 0;
    CGS_Result(unsigned) found = cgs__find(hay, needle);
    while (found.err.ec == CGS_OK)
    {
        hay.chars += found.val + needle.len;
        hay.len -= found.val + needle.len;
        count += 1;
        found = cgs__find(hay, needle);
    }

    return count;
}

CGS_PRIVATE const bool *cgs__charset_to_table(CGS_StrView charset, bool fallback[static 256])
{
    const bool *table = NULL;

    if (cgs_equal(charset, cgs_charset(ws)))
        table = cgs__ws_table;
    else if (cgs_equal(charset, cgs_charset(ws_no_lf)))
        table = cgs__ws_no_lf_table;
    else if (cgs_equal(charset, cgs_charset(ws_no_crlf)))
        table = cgs__ws_no_crlf_table;
    else if (cgs_equal(charset, cgs_charset(space_tab)))
        table = cgs__space_tab_table;
    else if (cgs_equal(charset, cgs_charset(digit)))
        table = cgs__digit_table;
    else if (cgs_equal(charset, cgs_charset(alpha)))
        table = cgs__alpha_table;
    else if (cgs_equal(charset, cgs_charset(alnum)))
        table = cgs__alnum_table;
    else if (cgs_equal(charset, cgs_charset(ident)))
        table = cgs__ident_table;

    if (table == NULL)
    {
        memset(fallback, 0, 256);

        for (unsigned int i = 0; i < charset.len; i++)
            fallback[(uint8_t)charset.chars[i]] = true;

        table = fallback;
    }

    return table;
}

CGS_API CGS_StrView cgs__cspn(CGS_StrView src, CGS_StrView charset)
{
    return cgs__cspn_walk(&src, charset);
}

CGS_API CGS_StrView cgs__cspn_walk(CGS_StrView *walk, CGS_StrView charset)
{
    bool fallback[256];
    const bool *table = cgs__charset_to_table(charset, fallback);

    const char *begin = walk->chars;

    unsigned int n = 0;
    while (n < walk->len && !table[(uint8_t)walk->chars[n]])
        n++;

    walk->chars += n;
    walk->len -= n;

    return (CGS_StrView){begin, n};
}

CGS_API CGS_StrView cgs__spn(CGS_StrView src, CGS_StrView charset)
{
    return cgs__spn_walk(&src, charset);
}

CGS_API CGS_StrView cgs__spn_walk(CGS_StrView *walk, CGS_StrView charset)
{
    bool fallback_table[256];
    const bool *table = cgs__charset_to_table(charset, fallback_table);

    const char *begin = walk->chars;

    unsigned int n = 0;
    while (n < walk->len && table[(uint8_t)walk->chars[n]])
        n++;

    walk->chars += n;
    walk->len -= n;

    return (CGS_StrView){begin, n};
}

CGS_API CGS_StrView cgs__zstrv_cspn(CGS_ZStrView src, CGS_StrView charset)
{
    return cgs__cspn((CGS_StrView){src.chars, src.len}, charset);
}

CGS_API CGS_StrView cgs__zstrv_cspn_walk(CGS_ZStrView *walk, CGS_StrView charset)
{
    CGS_StrView as_strv = {walk->chars, walk->len};
    CGS_StrView ret = cgs__cspn_walk(&as_strv, charset);
    walk->chars = as_strv.chars;
    walk->len = as_strv.len;
    return ret;
}

CGS_API CGS_StrView  cgs__zstrv_spn(CGS_ZStrView src, CGS_StrView charset)
{
    return cgs__spn((CGS_StrView){src.chars, src.len}, charset);
}

CGS_API CGS_StrView cgs__zstrv_spn_walk(CGS_ZStrView *walk, CGS_StrView charset)
{
    CGS_StrView as_strv = {walk->chars, walk->len};
    CGS_StrView ret = cgs__spn_walk(&as_strv, charset);
    walk->chars = as_strv.chars;
    walk->len = as_strv.len;
    return ret;
}

CGS_API CGS_StrView cgs__trim_view(CGS_StrView str)
{
    if (str.len == 0)
    {
        return str;
    }
    unsigned int begin = 0;
    for (; begin < str.len; begin++)
    {
        if (!isspace(str.chars[begin]))
        {
            break;
        }
    }
    unsigned int end = str.len;
    for (; end > begin; end--)
    {
        if (!isspace(str.chars[end - 1]))
        {
            break;
        }
    }

    return cgs__strv_strv3(str, begin, end);
}

CGS_API CGS_Error cgs__trim(CGS__FixedMutStrRef str)
{
    unsigned int begin = 0;
    for (; begin < *str.len; begin++)
    {
        if (!isspace(str.chars[begin]))
        {
            break;
        }
    }

    unsigned int end = *str.len;
    for (; end > begin; end--)
    {
        if (!isspace(str.chars[end - 1]))
        {
            break;
        }
    }

    unsigned int len = end - begin;
    cgs__memmove(str.chars, str.chars + begin, len);

    *str.len       = len;
    if (str.cap)
        str.chars[len] = '\0';

    return (CGS_Error) {CGS_OK};
}

CGS_API bool cgs__starts_with(CGS_StrView hay, CGS_StrView needle)
{
    if (needle.len == 0)
        return true;
    if (hay.len == 0)
        return false;
    return (needle.len <= hay.len) && (memcmp(hay.chars, needle.chars, needle.len) == 0);
}

CGS_API bool cgs__ends_with(CGS_StrView hay, CGS_StrView needle)
{
    if (needle.len == 0)
        return true;
    if (hay.len == 0)
        return false;
    return (needle.len <= hay.len) && (memcmp(hay.chars + hay.len - needle.len, needle.chars, needle.len) == 0);
}

CGS_API CGS_Error cgs__map_chars(CGS__FixedMutStrRef str, bool (*map)(char *c, void *arg), void *arg)
{
    for (unsigned int i = 0; i < *str.len; i++)
    {
        if (!map(str.chars + i, arg))
            return (CGS_Error) {CGS_CALLBACK_EXIT};
    }
    return (CGS_Error) {CGS_OK};
}

CGS_PRIVATE bool cgs__map_tolower(char *c, void *arg)
{
    (void)arg;
    *c = (char)tolower(*c);
    return true;
}

CGS_PRIVATE bool cgs__map_toupper(char *c, void *arg)
{
    (void)arg;
    *c = (char)toupper(*c);
    return true;
}

CGS_API CGS_Error cgs__tolower(CGS__FixedMutStrRef str)
{
    cgs__map_chars(str, cgs__map_tolower, NULL);
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__toupper(CGS__FixedMutStrRef str)
{
    cgs__map_chars(str, cgs__map_toupper, NULL);
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__fmutstr_ref_clear(CGS__FixedMutStrRef str)
{
    *str.len = 0;
    if (str.cap > 0)
    {
        str.chars[0] = '\0';
    }
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__mutstr_ref_clear(CGS_MutStrRef str)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__fmutstr_ref_clear(cgs__dstr_ptr_as_fmutstr_ref(str.str.dstr));
            break;
        case CGS__STRBUF_TY:
            return cgs__fmutstr_ref_clear(cgs__strbuf_ptr_as_fmutstr_ref(str.str.strbuf));
            break;
        case CGS__BUF_TY:
            return cgs__fmutstr_ref_clear(cgs__buf_as_fmutstr_ref(str.str.buf, &(unsigned int) {0}));
            break;
        default:
            cgs_unreachable();
    }
}

CGS_API CGS_MutStrRef cgs__cstr_as_mutstr_ref(const char *str)
{
    unsigned int len = (unsigned int)strlen(str);

    CGS_Buffer asbuf = {.ptr = (char *)str, .cap = len + 1};

    return cgs__buf_as_mutstr_ref(asbuf);
}

CGS_API CGS_MutStrRef cgs__ucstr_as_mutstr_ref(const unsigned char *str)
{
    unsigned int len = (unsigned int)strlen((char *)str);

    CGS_Buffer asbuf = {.ptr = (char *)str, .cap = len + 1};

    return cgs__buf_as_mutstr_ref(asbuf);
}

CGS_API CGS_MutStrRef cgs__buf_as_mutstr_ref(const CGS_Buffer str)
{
    return (CGS_MutStrRef) {
        .ty      = CGS__BUF_TY,
        .str.buf = *(CGS_Buffer *)&str,
    };
}

CGS_API CGS_MutStrRef cgs__dstr_ptr_as_mutstr_ref(const CGS_DStr *str)
{
    return (CGS_MutStrRef) {
        .ty       = CGS__DSTR_TY,
        .str.dstr = (CGS_DStr *)str,
    };
}

CGS_API CGS_MutStrRef cgs__strbuf_ptr_as_mutstr_ref(const CGS_StrBuf *str)
{
    return (CGS_MutStrRef) {
        .ty         = CGS__STRBUF_TY,
        .str.strbuf = (CGS_StrBuf *)str,
    };
}

CGS_API CGS_MutStrRef cgs__mutstr_ref_as_mutstr_ref(const CGS_MutStrRef str)
{
    return str;
}

CGS_API CGS_StrBuf cgs__strbuf_from_cstr(const char *ptr)
{
    unsigned int len = (unsigned int)strlen(ptr);
    unsigned int cap = len + 1;

    return (CGS_StrBuf) {
        .cap   = cap,
        .len   = len,
        .chars = (char *)ptr,
    };
}

CGS_API CGS_StrBuf cgs__strbuf_from_cstr_cap(const char *ptr, unsigned int cap)
{
    cgs_assert(cap != 0);
    cgs_assert(ptr);

    unsigned int len = cgs__chars_strlen(ptr, cap);

    return (CGS_StrBuf) {
        .cap   = cap,
        .len   = len,
        .chars = (char *)ptr,
    };
}

CGS_API CGS_StrBuf cgs__strbuf_from_buf(const CGS_Buffer buf)
{
    cgs_assert(buf.cap != 0);
    cgs_assert(buf.ptr);

    CGS_StrBuf ret = {.cap = buf.cap, .len = 0, .chars = buf.ptr};

    if (ret.cap > 0)
        ret.chars[0] = '\0';

    return ret;
}

CGS_API CGS_Buffer cgs__buf_from_cstr(const char *str)
{
    return (CGS_Buffer) {
        .ptr = (char *)str,
        .cap = (unsigned int)strlen(str) + 1,
    };
}

CGS_API CGS_Buffer cgs__buf_from_ucstr(const unsigned char *str)
{
    return (CGS_Buffer) {
        .ptr = (char *)str,
        .cap = (unsigned int)strlen((char *)str) + 1,
    };
}

CGS_API CGS_Buffer cgs__buf_from_carr(const char *str, size_t cap)
{
    return (CGS_Buffer) {
        .ptr = (char *)str,
        .cap = (unsigned int)cap,
    };
}

CGS_API CGS_Buffer cgs__buf_from_ucarr(const unsigned char *str, size_t cap)
{
    return (CGS_Buffer) {
        .ptr = (char *)str,
        .cap = (unsigned int)cap,
    };
}

CGS_API unsigned int cgs__assert_not_zero(unsigned int n)
{
    cgs_assert(n != 0);
    return n;
}

CGS_API CGS_StrView cgs__strv_cstr1(const char *str)
{
    return (CGS_StrView) {
        .chars = (char *)str,
        .len   = (unsigned int)strlen(str),
    };
}

CGS_API CGS_StrView cgs__strv_ucstr1(const unsigned char *str)
{
    return (CGS_StrView) {
        .chars = (char *)str,
        .len   = (unsigned int)strlen((char *)str),
    };
}

CGS_API CGS_StrView cgs__strv_dstr1(const CGS_DStr str)
{
    return (CGS_StrView) {
        .chars = str.chars,
        .len   = str.len,
    };
}

CGS_API CGS_StrView cgs__strv_dstr_ptr1(const CGS_DStr *str)
{
    return (CGS_StrView) {
        .chars = str->chars,
        .len   = str->len,
    };
}

CGS_API CGS_StrView cgs__strv_strv1(CGS_StrView str)
{
    return str;
}

CGS_API CGS_StrView cgs__strv_zstrv1(CGS_ZStrView str)
{
    return (CGS_StrView) {.chars = str.chars, .len = str.len};
}

CGS_API CGS_StrView cgs__strv_strbuf1(const CGS_StrBuf str)
{
    return (CGS_StrView) {
        .chars = str.chars,
        .len   = str.len,
    };
}

CGS_API CGS_StrView cgs__strv_strbuf_ptr1(const CGS_StrBuf *str)
{
    return (CGS_StrView) {
        .chars = str->chars,
        .len   = str->len,
    };
}

CGS_API CGS_StrView cgs__strv_mutstr_ref1(const CGS_MutStrRef str)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__strv_dstr_ptr1(str.str.dstr);
        case CGS__STRBUF_TY:
            return cgs__strv_strbuf_ptr1(str.str.strbuf);
        case CGS__BUF_TY:
            return cgs__strv_cstr1(str.str.buf.ptr);
        default:
            cgs_unreachable();
    }
}

CGS_API CGS_StrView cgs__strv_cstr2(const char *str, unsigned int begin)
{
    unsigned int len = (unsigned int)strlen(str);
#ifndef CGS_NDEBUG
    if (begin > len)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = len - begin,
        .chars = (char *)str + begin,
    };
}

CGS_API CGS_StrView cgs__strv_ucstr2(const unsigned char *str, unsigned int begin)
{
    return cgs__strv_cstr2((char *)str, begin);
}

CGS_API CGS_StrView cgs__strv_dstr_ptr2(const CGS_DStr *str, unsigned int begin)
{
#ifndef CGS_NDEBUG
    if (begin > str->len)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = str->len - begin,
        .chars = str->chars + begin,
    };
}

CGS_API CGS_StrView cgs__strv_dstr2(const CGS_DStr str, unsigned int begin)
{
    return cgs__strv_dstr_ptr2(&str, begin);
}

CGS_API CGS_StrView cgs__strv_strv2(CGS_StrView str, unsigned int begin)
{
#ifndef CGS_NDEBUG
    if (begin > str.len)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = str.len - begin,
        .chars = str.chars + begin,
    };
}

CGS_API CGS_StrView cgs__strv_zstrv2(CGS_ZStrView str, unsigned int begin)
{
    CGS_StrView strv = *(CGS_StrView *)&str;
    return cgs__strv_strv2(strv, begin);
}

CGS_API CGS_StrView cgs__strv_strbuf_ptr2(const CGS_StrBuf *str, unsigned int begin)
{
#ifndef CGS_NDEBUG
    if (begin > str->len)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = str->len - begin,
        .chars = str->chars + begin,
    };
}

CGS_API CGS_StrView cgs__strv_strbuf2(const CGS_StrBuf str, unsigned int begin)
{
    return cgs__strv_strbuf_ptr2(&str, begin);
}

CGS_API CGS_StrView cgs__strv_mutstr_ref2(const CGS_MutStrRef str, unsigned int begin)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__strv_dstr_ptr2(str.str.dstr, begin);
        case CGS__STRBUF_TY:
            return cgs__strv_strbuf_ptr2(str.str.strbuf, begin);
        case CGS__BUF_TY:
            return cgs__strv_fmutstr_ref2(cgs__buf_as_fmutstr_ref(str.str.buf, &(unsigned int) {0}), begin);
        default:
            cgs_unreachable();
    }
}

CGS_PRIVATE CGS_StrView cgs__strv_fmutstr_ref2(const CGS__FixedMutStrRef str, unsigned int begin)
{
    unsigned int len = *str.len;

#ifndef CGS_NDEBUG
    if (begin > len)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = len - begin,
        .chars = str.chars + begin,
    };
}

CGS_PRIVATE CGS_StrView cgs__strv_fmutstr_ref3(const CGS__FixedMutStrRef str, unsigned int begin, unsigned int end)
{
    unsigned int len = *str.len;

#ifndef CGS_NDEBUG
    if (begin > len || end > len || begin > end)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = end - begin,
        .chars = str.chars + begin,
    };
}

CGS_API CGS_StrView cgs__strv_cstr3(const char *str, unsigned int begin, unsigned int end)
{
#ifndef CGS_NDEBUG
    const char *found_nul = memchr(str + begin, 0, end - begin);
    if (found_nul)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {
        .len   = end - begin,
        .chars = (char *)str + begin,
    };
}

CGS_API CGS_StrView cgs__strv_ucstr3(const unsigned char *str, unsigned int begin, unsigned int end)
{
    return cgs__strv_cstr3((char *)str, begin, end);
}

CGS_API CGS_StrView cgs__strv_dstr_ptr3(const CGS_DStr *str, unsigned int begin, unsigned int end)
{
#ifndef CGS_NDEBUG
    if (begin > str->len || end > str->len || begin > end)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {.len = end - begin, .chars = str->chars + begin};
}

CGS_API CGS_StrView cgs__strv_strbuf_ptr3(const CGS_StrBuf *str, unsigned int begin, unsigned int end)
{
#ifndef CGS_NDEBUG
    if (begin > str->len || end > str->len || begin > end)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {.len = end - begin, .chars = str->chars + begin};
}

CGS_API CGS_StrView cgs__strv_mutstr_ref3(CGS_MutStrRef str, unsigned int begin, unsigned int end)
{
    switch (str.ty)
    {
        case CGS__DSTR_TY:
            return cgs__strv_dstr_ptr3(str.str.dstr, begin, end);
        case CGS__STRBUF_TY:
            return cgs__strv_strbuf_ptr3(str.str.strbuf, begin, end);
        case CGS__BUF_TY:
            return cgs__strv_fmutstr_ref3(cgs__buf_as_fmutstr_ref(str.str.buf, &(unsigned int) {0}), begin, end);
        default:
            cgs_unreachable();
    }
}

CGS_API CGS_StrView cgs__strv_dstr3(CGS_DStr str, unsigned int begin, unsigned int end)
{
    return cgs__strv_dstr_ptr3(&str, begin, end);
}

CGS_API CGS_StrView cgs__strv_strv3(CGS_StrView str, unsigned int begin, unsigned int end)
{
#ifndef CGS_NDEBUG
    if (begin > str.len || end > str.len || begin > end)
    {
        cgs_assert(0);
        return (CGS_StrView) {
            .len   = 0,
            .chars = NULL,
        };
    }
#endif

    return (CGS_StrView) {.len = end - begin, .chars = str.chars + begin};
}

CGS_API CGS_StrView cgs__strv_zstrv3(CGS_ZStrView str, unsigned int begin, unsigned int end)
{
    CGS_StrView strv = *(CGS_StrView *)&str;
    return cgs__strv_strv3(strv, begin, end);
}

CGS_API CGS_StrView cgs__strv_strbuf3(CGS_StrBuf str, unsigned int begin, unsigned int end)
{
    return cgs__strv_strbuf_ptr3(&str, begin, end);
}

CGS_PRIVATE CGS_ZStrView cgs__strv_to_zstrv(CGS_StrView sv)
{
    return (CGS_ZStrView) {sv.chars, sv.len};
}

CGS_API CGS_ZStrView cgs__zstrv_cstr1(const char *str)
{
    return cgs__strv_to_zstrv(cgs__strv_cstr1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_ucstr1(const unsigned char *str)
{
    return cgs__strv_to_zstrv(cgs__strv_ucstr1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_dstr1(CGS_DStr str)
{
    return cgs__strv_to_zstrv(cgs__strv_dstr1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_dstr_ptr1(const CGS_DStr *str)
{
    return cgs__strv_to_zstrv(cgs__strv_dstr_ptr1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_strv1(CGS_ZStrView str)
{
    return cgs__strv_to_zstrv(cgs__strv_zstrv1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_strbuf1(CGS_StrBuf str)
{
    return cgs__strv_to_zstrv(cgs__strv_strbuf1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_strbuf_ptr1(const CGS_StrBuf *str)
{
    return cgs__strv_to_zstrv(cgs__strv_strbuf_ptr1(str));
}
CGS_API CGS_ZStrView cgs__zstrv_mutstr_ref1(CGS_MutStrRef str)
{
    return cgs__strv_to_zstrv(cgs__strv_mutstr_ref1(str));
}

CGS_API CGS_ZStrView cgs__zstrv_cstr2(const char *str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_cstr2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_ucstr2(const unsigned char *str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_ucstr2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_dstr2(CGS_DStr str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_dstr2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_dstr_ptr2(const CGS_DStr *str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_dstr_ptr2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_strv2(CGS_ZStrView str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_zstrv2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_strbuf2(CGS_StrBuf str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_strbuf2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_strbuf_ptr2(const CGS_StrBuf *str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_strbuf_ptr2(str, begin));
}
CGS_API CGS_ZStrView cgs__zstrv_mutstr_ref2(CGS_MutStrRef str, unsigned int begin)
{
    return cgs__strv_to_zstrv(cgs__strv_mutstr_ref2(str, begin));
}

CGS_API CGS_Error cgs__append_fread_until(CGS_Writer *dst, FILE *stream, int delim)
{
    cgs_assert(delim == EOF || (delim >= 0 && delim <= 255));

    CGS_Error err = {CGS_OK};
    int c = 256;

    while (err.ec == CGS_OK && c != delim && (c = fgetc(stream)) != EOF)
    {
        err = cgs__invoke_writer(dst, (CGS_StrView){.chars = &(char){c}, .len = 1});
        if (err.ec != CGS_OK)
            ungetc(c, stream);
    }

    bool io_err          = ferror(stream);
    bool delim_not_found = c != delim;

    if (err.ec != CGS_OK)
        return err;
    else if (io_err)
        return (CGS_Error) {CGS_IO_ERROR};
    else if (delim_not_found)
        return (CGS_Error) {CGS_NOT_FOUND};
    else
        return (CGS_Error) {CGS_OK};
}

CGS_API unsigned int cgs__fprint_strv(FILE *stream, CGS_StrView str)
{
    if (str.chars == NULL && str.len == 0)
        return 0;
    return (unsigned int)fwrite(str.chars, sizeof(unsigned char), str.len, stream);
}

CGS_API unsigned int cgs__fprintln_strv(FILE *stream, CGS_StrView str)
{
    unsigned int written = (unsigned int)fwrite(str.chars, sizeof(unsigned char), str.len, stream);
    int err              = fputc('\n', stream);

    return written + (err != EOF);
}

CGS_API CGS_MutStrRefWriter cgs__mutstr_ref_to_writer(CGS_MutStrRef ref)
{
    CGS_MutStrRefWriter ret = {.base = {.write = cgs__mutstr_ref_write_func_mapping[ref.ty]}};
    ret.cap_opt             = (unsigned int)-1;

    switch (ref.ty)
    {
        case CGS__DSTR_TY:
        case CGS__STRBUF_TY:
            ret.any = ref.str.dstr; // both share the same pointer, so its fine
            break;
        case CGS__BUF_TY:
            ret.any     = ref.str.buf.ptr;
            ret.cap_opt = ref.str.buf.cap;
            break;
        default:
            cgs_unreachable();
    }

    return ret;
}

CGS_API CGS_Error cgs__DStrWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    CGS_DStr *dstr = ((CGS_DStrWriter *)dst)->dstr;
    return cgs__dstr_append(dstr, str);
}

CGS_API CGS_Error cgs__StrBufWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    CGS_StrBuf *strbuf = ((CGS_StrBufWriter *)dst)->strbuf;
    return cgs__fmutstr_ref_append(cgs__fmutstr_ref(strbuf), str);
}

CGS_API CGS_Error cgs__CStrWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    CGS_Buffer buf = ((CGS_CStrWriter *)dst)->buf;
    return cgs__fmutstr_ref_append(cgs__fmutstr_ref(buf), str);
}

CGS_API CGS_Error cgs__FileWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    FILE *f          = ((CGS_FileWriter *)dst)->file;
    unsigned int ret = cgs__fprint_strv(f, str);
    if (ret != str.len)
        return (CGS_Error) {CGS_IO_ERROR};
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__LenWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    CGS_LenWriter *len_writer = (CGS_LenWriter *)dst;
    len_writer->len += str.len;
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__LenPtrWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    CGS_LenPtrWriter *len_writer = (CGS_LenPtrWriter *)dst;
    *len_writer->len += str.len;
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__ChainWriter_write(CGS_Writer *dst, CGS_StrView str)
{
    CGS_ChainWriter *chain_writer = (CGS_ChainWriter *)dst;

    CGS_Error err1 = cgs__invoke_writer(chain_writer->a, str);
    if (err1.ec == CGS_OK)
    {
        CGS_Error err2 = cgs__invoke_writer(chain_writer->b, str);
        return err2;
    }

    return err1;
}

CGS_PRIVATE CGS_Error cgs__parse_fmt_spec(const char **fmt_walk, CGS_StrView *fmt_arg)
{
    cgs_assert((*fmt_walk)[0] == '(');

    *fmt_walk += 1;
    fmt_arg->chars = *fmt_walk;

    int level = 1;
    while ((*fmt_walk)[0] != '\0')
    {
        if ((*fmt_walk)[0] == '(')
            level++;
        else if ((*fmt_walk)[0] == ')')
            level--;

        if (level == 0)
            break;

        *fmt_walk += 1;
        fmt_arg->len += 1;
    }

    // string ended before closing )
    if (level != 0)
        return (CGS_Error) {CGS_BAD_FORMAT};

    // skip the )
    *fmt_walk += 1;
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__append_fmt(
    CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs,
    CGS_Error (*tostr_p_funcs[])(CGS_Writer *, const void *, CGS_StrView fmt_arg)
)
{
    CGS_Error err             = {CGS_OK};
    const char *fmt_walk      = fmt.chars;
    size_t how_many_formatted = 0;
    unsigned int next_idx     = 0;
    bool used_explicit_idx    = false;

    const char *fmt_end = fmt.chars + fmt.len;
    while (fmt_walk[0] != '\0' && err.ec == CGS_OK)
    {
        const char *found = memchr(fmt_walk, '%', fmt_end - fmt_walk);
        if (found)
        {
            unsigned int index = (unsigned int)(found - fmt_walk);
            CGS_StrView chunk  = {.chars = fmt_walk, .len = index};
            fmt_walk += index + 1;

            switch (fmt_walk[0])
            {
                case '[':
                {
                    err = cgs__invoke_writer(dst, chunk);
                    if (err.ec != CGS_OK)
                        return err;

                    fmt_walk += 1;
                    if (fmt_walk[0] >= '0' && fmt_walk[0] <= '9')
                    {
                        used_explicit_idx = true;
                        next_idx          = strtoul(fmt_walk, (char **)&fmt_walk, 10);
                        
                        if (next_idx >= nargs)
                        {
                            cgs_assert(0);
                            return (CGS_Error){CGS_INDEX_OUT_OF_BOUNDS};
                        }
                    }
                    else
                    {
                        if (next_idx >= nargs)
                        {
                            cgs_assert(0);
                            return (CGS_Error){CGS_NOT_ENOUGH_ARGS};
                        }
                    }

                    CGS_StrView spec = {};

                    if (fmt_walk[0] == '(')
                    {
                        err = cgs__parse_fmt_spec(&fmt_walk, &spec);
                        if (err.ec != CGS_OK)
                        {
                            cgs_assert(0);
                            return err;
                        }
                    }

                    if (fmt_walk[0] != ']')
                    {
                        cgs_assert(0);
                        return (CGS_Error) {CGS_BAD_FORMAT};
                    }
                    fmt_walk += 1;

                    const void *obj = objs[next_idx];
                    auto tostr      = tostr_p_funcs[next_idx];
                    err             = tostr(dst, obj, spec);

                    next_idx++;
                    how_many_formatted++;
                }
                break;
                case '%':
                {
                    chunk.len += 1; // to include the first %
                    err = cgs__invoke_writer(dst, chunk);
                    fmt_walk += 1;
                }
                break;
                default:
                {
                    cgs_assert(0); // lone percent

                    err = cgs__invoke_writer(dst, chunk);
                    if (err.ec != CGS_OK)
                        return err;

                    return (CGS_Error) {CGS_BAD_FORMAT};
                }
            }
        }
        else
        {
            err = cgs__invoke_writer(dst, (CGS_StrView) {.chars = fmt_walk, .len = fmt_end - fmt_walk});
            break;
        }
    }

    if (err.ec == CGS_OK && !used_explicit_idx && how_many_formatted < nargs)
    {
        cgs_assert(0);
        return (CGS_Error) {CGS_TOO_MANY_ARGS};
    }

    return err;
}

CGS_API CGS_Error cgs__appendln_fmt_(
    CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs,
    CGS_Error (*tostr_p_funcs[])(CGS_Writer *, const void *, CGS_StrView fmt_arg)
)
{
    CGS_Error err = cgs__append_fmt(dst, fmt, nargs, objs, tostr_p_funcs);
    if (err.ec == CGS_OK)
        err = cgs__invoke_writer(dst, cgs_strv("\n"));

    return err;
}

CGS_API CGS_DStr cgs__asprintf(
    CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs,
    CGS_Error (*tostr_p_funcs[])(CGS_Writer *, const void *, CGS_StrView fmt_arg)
)
{
    cgs__append_fmt(dst, fmt, nargs, objs, tostr_p_funcs);
    return *((CGS_DStrWriter *)dst)->dstr;
}

CGS_API CGS_DStr cgs__asprintf_with_allocator(
    CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs,
    CGS_Error (*tostr_p_funcs[])(CGS_Writer *, const void *, CGS_StrView fmt_arg)
)
{
    // shifting the pointers by 1 to skip the fmt arg
    return cgs__asprintf(dst, fmt, nargs - 1, objs + 1, tostr_p_funcs + 1);
}

CGS_API CGS_Result(CGS_StrView) cgs__match_walk(CGS_StrView *walk, CGS_Matcher *matchers[], unsigned int n)
{
    const char *base = walk->chars;

    CGS_Error err = {CGS_OK};

    for (unsigned int i = 0; i < n; i++)
    {
        CGS_Matcher *m = matchers[i];

        switch(m->count)
        {
            case cgs__one:
            {
                if (!m->matchf(m, walk))
                {
                    err.ec = CGS_NOT_FOUND;
                    goto done;
                }
            }
            break;
            case cgs__one_or_more:
            {
                if (!m->matchf(m, walk))
                {
                    err.ec = CGS_NOT_FOUND;
                    goto done;
                }
                while (m->matchf(m, walk))
                    ;
            }
            break;
            case cgs__zero_or_one:
            {
                m->matchf(m, walk);
            }
            break;
            case cgs__zero_or_more:
            {
                while (m->matchf(m, walk))
                    ;
            }
        }
    }

    done:
    CGS_StrView matched = {base, walk->chars - base};
    return (CGS_Result(CGS_StrView)){.err = err, .val = matched};
}

CGS_API CGS_Result(CGS_StrView) cgs__zstrv_match_walk(CGS_ZStrView *walk, CGS_Matcher *matchers[], unsigned int n)
{
    CGS_StrView s = {walk->chars, walk->len};
    CGS_Result(CGS_StrView) ret = cgs__match_walk(&s, matchers, n);

    walk->chars = s.chars;
    walk->len = s.len;

    return ret;
}

CGS_API CGS_Result(CGS_StrView) cgs__match(CGS_StrView src, CGS_Matcher *matchers[], unsigned int n)
{
    return cgs__match_walk(&src, matchers, n);
}

CGS_API bool cgs__GroupMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk)
{
    CGS__GroupMatcher *gm = (typeof(gm)) m;

   return cgs__match_walk(walk, gm->m, gm->nm).err.ec == CGS_OK;
}

CGS_API bool cgs__OrMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk)
{
    CGS__OrMatcher *om = (typeof(om)) m;

    for (unsigned int i = 0; i < om->nm; i++)
    {
        if (cgs__match_walk(walk, &om->m[i], 1).err.ec == CGS_OK)
            return true;
    }

    return false;
}

CGS_API bool cgs__CaptureMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk)
{
    CGS__CaptureMatcher *cm = (typeof(cm)) m;

    const char *begin = walk->chars;

    CGS_Result(CGS_StrView) matched = cgs__match_walk(walk, cm->m, cm->nm);

    if (matched.err.ec == CGS_OK)
    {
        cm->capture->chars = begin;
        cm->capture->len = walk->chars - begin;
    }
    else
    {
        *cm->capture = (CGS_StrView){};
    }

    return matched.err.ec == CGS_OK;
}

CGS_API bool cgs__StrViewMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk)
{
    CGS__StrViewMatcher *svm = (typeof(svm)) m;

    if (cgs__starts_with(*walk, svm->sv))
    {
        cgs__advance(walk, svm->sv.len);
        return true;
    }

    return false;
}

CGS_API bool cgs__CharMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk)
{
    CGS__CharMatcher *cm = (typeof(cm)) m;

    // we cheat a little here for perf
    if (cm->base.count == cgs__one_or_more || cm->base.count == cgs__zero_or_more)
    {
        CGS_StrView s = cgs_spn(*walk, cm->charset);
        if (s.len == 0 && cgs__one_or_more)
            return false;

        cgs__advance(walk, s.len);
        return true;
    }

    if (memchr(cm->charset.chars, walk->chars[0], cm->charset.len))
    {
        cgs__advance(walk, 1);
        return true;
    }

    return false;
}

CGS_API bool cgs__NotCharMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk)
{
    CGS__NotCharMatcher *cm = (typeof(cm)) m;

    // we cheat a little here for perf
    if (cm->base.count == cgs__one_or_more || cm->base.count == cgs__zero_or_more)
    {
        CGS_StrView s = cgs_cspn(*walk, cm->charset);
        if (s.len == 0 && cgs__one_or_more)
            return false;
        cgs__advance(walk, s.len);
        return true;
    }

    if (!memchr(cm->charset.chars, walk->chars[0], cm->charset.len))
    {
        cgs__advance(walk, 1);
        return true;
    }

    return false;
}

CGS_PRIVATE unsigned int cgs__numstr_len(unsigned long long num)
{
    unsigned int i = 1;
    while (i < CGS__CARR_LEN(cgs__ten_pows_ull) && num >= cgs__ten_pows_ull[i])
        i++;
    return i;
}

// clang-format off
#define cgs__sinteger_min(ty)     \
    _Generic((ty) {0},            \
        signed char: SCHAR_MIN,   \
        short      : SHRT_MIN,    \
        int        : INT_MIN,     \
        long       : LONG_MIN,    \
        long long  : LLONG_MIN    \
    )

#define cgs__min_tostr(ty)                \
    _Generic((ty){0},                     \
        signed char: cgs__schar_min_into, \
        short      : cgs__short_min_into, \
        int        : cgs__int_min_into,   \
        long       : cgs__long_min_into,  \
        long long  : cgs__llong_min_into  \
    )
// clang-format on

CGS_PRIVATE CGS_Error cgs__schar_min_into(CGS_Writer *dst)
{
    if (SCHAR_MIN == (-127 - 1))
    {
        const char *numstr = "-128";
        CGS_StrView s      = {.chars = (char *)numstr, .len = (unsigned int)strlen(numstr)};
        return cgs__invoke_writer(dst, s);
    }
    else
    {
        char temp[16] = {0};
        int len       = snprintf(temp, sizeof(temp), "%hhd", SCHAR_MIN);
        return cgs__invoke_writer(
            dst,
            (CGS_StrView) {
                .chars = (char *)temp,
                .len   = (unsigned int)len,
            }
        );
    }
}

CGS_PRIVATE CGS_Error cgs__short_min_into(CGS_Writer *dst)
{
    if (SHRT_MIN == (-32767 - 1))
    {
        const char *numstr = "-32768";
        CGS_StrView s      = {.chars = (char *)numstr, .len = (unsigned int)strlen(numstr)};
        return cgs__invoke_writer(dst, s);
    }
    else
    {
        char temp[16] = {0};
        int len       = snprintf(temp, sizeof(temp), "%hd", SHRT_MIN);
        return cgs__invoke_writer(
            dst,
            (CGS_StrView) {
                .chars = (char *)temp,
                .len   = (unsigned int)len,
            }
        );
    }
}

CGS_PRIVATE CGS_Error cgs__int_min_into(CGS_Writer *dst)
{
    if (INT_MIN == (-2147483647 - 1))
    {
        const char *numstr = "-2147483648";
        CGS_StrView s      = {.chars = (char *)numstr, .len = (unsigned int)strlen(numstr)};
        return cgs__invoke_writer(dst, s);
    }
    else
    {
        char temp[32] = {0};
        int len       = snprintf(temp, sizeof(temp), "%d", INT_MIN);
        return cgs__invoke_writer(
            dst,
            (CGS_StrView) {
                .chars = (char *)temp,
                .len   = (unsigned int)len,
            }
        );
    }
}

CGS_PRIVATE CGS_Error cgs__long_min_into(CGS_Writer *dst)
{
    if (LONG_MIN == INT_MIN)
    {
        return cgs__int_min_into(dst);
    }
    else if (LONG_MIN == -9223372036854775807 - 1)
    {
        const char *numstr = "-9223372036854775808";
        CGS_StrView s      = {.chars = (char *)numstr, .len = (unsigned int)strlen(numstr)};
        return cgs__invoke_writer(dst, s);
    }
    else
    {
        char temp[32] = {0};
        int len       = snprintf(temp, sizeof(temp), "%ld", LONG_MIN);
        return cgs__invoke_writer(
            dst,
            (CGS_StrView) {
                .chars = (char *)temp,
                .len   = (unsigned int)len,
            }
        );
    }
}

CGS_PRIVATE CGS_Error cgs__llong_min_into(CGS_Writer *dst)
{
    if (LLONG_MIN == LONG_MIN)
    {
        return cgs__long_min_into(dst);
    }
    else if (LLONG_MIN == -9223372036854775807 - 1)
    {
        const char *numstr = "-9223372036854775808";
        CGS_StrView s      = {.chars = (char *)numstr, .len = (unsigned int)strlen(numstr)};
        return cgs__invoke_writer(dst, s);
    }
    else
    {
        char temp[32] = {0};
        int len       = snprintf(temp, sizeof(temp), "%lld", LLONG_MIN);
        return cgs__invoke_writer(
            dst,
            (CGS_StrView) {
                .chars = (char *)temp,
                .len   = (unsigned int)len,
            }
        );
    }
}

// clang-format off
#define cgs__buf_size_for_integer_type(ty) \
    _Generic((char (*)[sizeof(ty)])0,      \
        char (*)[1]: 4,                    \
        char (*)[2]: 8,                    \
        char (*)[4]: 16,                   \
        char (*)[8]: 32                    \
    )
// clang-format on

static const char *cgs__2digits_decimal_representation = {"00010203040506070809"
                                                          "10111213141516171819"
                                                          "20212223242526272829"
                                                          "30313233343536373839"
                                                          "40414243444546474849"
                                                          "50515253545556575859"
                                                          "60616263646566676869"
                                                          "70717273747576777879"
                                                          "80818283848586878889"
                                                          "90919293949596979899"};

#define cgs__sinteger_tostr()                                                               \
    do                                                                                      \
    {                                                                                       \
        if (obj == cgs__sinteger_min(typeof(obj)))                                          \
        {                                                                                   \
            return cgs__min_tostr(typeof(obj))(dst);                                        \
        }                                                                                   \
        bool isneg = false;                                                                 \
        if (obj < 0)                                                                        \
        {                                                                                   \
            isneg = true;                                                                   \
            obj *= -1;                                                                      \
        }                                                                                   \
        unsigned int numlen = cgs__numstr_len((unsigned long long)obj);                     \
        char cgs__tmp_buf[cgs__buf_size_for_integer_type(typeof(obj))];                     \
        if (numlen >= sizeof(cgs__tmp_buf))                                                 \
            cgs_unreachable();                                                              \
                                                                                            \
        if (isneg)                                                                          \
        {                                                                                   \
            cgs__tmp_buf[0] = '-';                                                          \
        }                                                                                   \
                                                                                            \
        {                                                                                   \
            unsigned int cgs__pos = isneg + numlen;                                         \
                                                                                            \
            while (obj >= 100)                                                              \
            {                                                                               \
                unsigned int const cgs__d = (unsigned int)(obj % 100) * 2;                  \
                obj /= 100;                                                                 \
                                                                                            \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d + 1]; \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d];     \
            }                                                                               \
                                                                                            \
            if (obj < 10)                                                                   \
            {                                                                               \
                cgs__tmp_buf[--cgs__pos] = (char)(obj + '0');                               \
            }                                                                               \
            else                                                                            \
            {                                                                               \
                unsigned int const cgs__d = (unsigned int)obj * 2;                          \
                                                                                            \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d + 1]; \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d];     \
            }                                                                               \
        }                                                                                   \
        return cgs__invoke_writer(                                                          \
            dst,                                                                            \
            (CGS_StrView) {                                                                 \
                .chars = cgs__tmp_buf,                                                      \
                .len   = numlen + isneg,                                                    \
            }                                                                               \
        );                                                                                  \
    } while (0)

#define cgs__uinteger_tostr()                                                               \
    do                                                                                      \
    {                                                                                       \
        unsigned int numlen = cgs__numstr_len(obj);                                         \
        char cgs__tmp_buf[cgs__buf_size_for_integer_type(typeof(obj))];                     \
        if (numlen >= sizeof(cgs__tmp_buf))                                                 \
            cgs_unreachable();                                                              \
                                                                                            \
        {                                                                                   \
            unsigned int cgs__pos = numlen;                                                 \
                                                                                            \
            while (obj >= 100)                                                              \
            {                                                                               \
                unsigned int const cgs__d = (unsigned int)(obj % 100) * 2;                  \
                obj /= 100;                                                                 \
                                                                                            \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d + 1]; \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d];     \
            }                                                                               \
                                                                                            \
            if (obj < 10)                                                                   \
            {                                                                               \
                cgs__tmp_buf[--cgs__pos] = (char)(obj + '0');                               \
            }                                                                               \
            else                                                                            \
            {                                                                               \
                unsigned int const cgs__d = (unsigned int)obj * 2;                          \
                                                                                            \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d + 1]; \
                cgs__tmp_buf[--cgs__pos] = cgs__2digits_decimal_representation[cgs__d];     \
            }                                                                               \
        }                                                                                   \
        return cgs__invoke_writer(                                                          \
            dst,                                                                            \
            (CGS_StrView) {                                                                 \
                .chars = cgs__tmp_buf,                                                      \
                .len   = numlen,                                                            \
            }                                                                               \
        );                                                                                  \
    } while (0)

CGS_API CGS_Error cgs__bool_tostr(CGS_Writer *dst, bool obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    CGS_StrView res = obj ? cgs__strv_cstr1("true") : cgs__strv_cstr1("false");
    return cgs__invoke_writer(dst, res);
}

CGS_API CGS_Error cgs__cstr_tostr(CGS_Writer *dst, const char *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = (char *)obj,
            .len   = (unsigned int)strlen(obj),
        }
    );
}

CGS_API CGS_Error cgs__ucstr_tostr(CGS_Writer *dst, const unsigned char *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = (char *)obj,
            .len   = (unsigned int)strlen((char *)obj),
        }
    );
}

CGS_API CGS_Error cgs__char_tostr(CGS_Writer *dst, char obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = &obj,
            .len   = 1,
        }
    );
}

CGS_API CGS_Error cgs__schar_tostr(CGS_Writer *dst, signed char obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(dst, cgs__sc_to_string[(unsigned char)obj]);
}

CGS_API CGS_Error cgs__uchar_tostr(CGS_Writer *dst, unsigned char obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = (char *)&obj,
            .len   = 1,
        }
    );
}

CGS_API CGS_Error cgs__short_tostr(CGS_Writer *dst, short obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__sinteger_tostr();
}

CGS_API CGS_Error cgs__ushort_tostr(CGS_Writer *dst, unsigned short obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__uinteger_tostr();
}

CGS_API CGS_Error cgs__int_tostr(CGS_Writer *dst, int obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__sinteger_tostr();
}

CGS_API CGS_Error cgs__uint_tostr(CGS_Writer *dst, unsigned int obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__uinteger_tostr();
}

CGS_API CGS_Error cgs__long_tostr(CGS_Writer *dst, long obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__sinteger_tostr();
}

CGS_API CGS_Error cgs__ulong_tostr(CGS_Writer *dst, unsigned long obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__uinteger_tostr();
}

CGS_API CGS_Error cgs__llong_tostr(CGS_Writer *dst, long long obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__sinteger_tostr();
}

CGS_API CGS_Error cgs__ullong_tostr(CGS_Writer *dst, unsigned long long obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    cgs__uinteger_tostr();
}

CGS_API CGS_Error cgs__float_tostr(CGS_Writer *dst, float obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    char tmp[32]    = {0};
    int len         = snprintf(tmp, sizeof(tmp), "%g", obj);
    CGS_StrView str = {.chars = (char *)tmp, .len = (unsigned int)len};
    return cgs__invoke_writer(dst, str);
}

CGS_API CGS_Error cgs__double_tostr(CGS_Writer *dst, double obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    char tmp[32]    = {0};
    int len         = snprintf(tmp, sizeof(tmp), "%g", obj);
    CGS_StrView str = {.chars = (char *)tmp, .len = (unsigned int)len};
    return cgs__invoke_writer(dst, str);
}

CGS_API CGS_Error cgs__error_tostr(CGS_Writer *dst, CGS_Error obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(dst, cgs__error_to_string[obj.ec]);
}

CGS_API CGS_Error cgs__arrayfmt_tostr(CGS_Writer *dst, CGS_ArrayFmt obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    CGS_Error err;

    cgs__invoke_writer(dst, obj.open);

    const uint8_t *arr = obj.array;

    if (obj.nb > 0)
    {
        for (size_t i = 0; i < obj.nb - 1; i++)
        {
            obj.elm_tostr(dst, arr + (obj.elm_size * i), fmt_arg);
            cgs__invoke_writer(dst, obj.separator);
        }

        obj.elm_tostr(dst, arr + (obj.elm_size * (obj.nb - 1)), fmt_arg);

        cgs__invoke_writer(dst, obj.trailing_separator);
    }

    err = cgs__invoke_writer(dst, obj.close);

    return err;
}

CGS_API CGS_Error cgs__alignfmt_tostr(CGS_Writer *dst, CGS_AlignFmt obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    unsigned int len = cgs__invoke_tostr_len(obj.tostr_p, obj.obj);

    if (len < obj.width)
    {
        unsigned int diff = obj.width - len;
        CGS_Error err     = {CGS_OK};
        char fill_buf[diff]; // vla
        memset(fill_buf, obj.fill_char, diff);
        CGS_StrView fill_view = (CGS_StrView) {fill_buf, diff};

        switch (obj.align_mode.align_mode)
        {
            case CGS__ALIGNMODE_CENTER:
            {
                unsigned int half_diff = diff / 2;

                cgs__invoke_writer(dst, cgs_strv(fill_view, 0, half_diff));

                if (err.ec != CGS_OK)
                    break;

                err = obj.tostr_p(dst, obj.obj, fmt_arg);
                if (err.ec != CGS_OK)
                    break;

                unsigned int remaining_diff = diff - half_diff;
                cgs__invoke_writer(dst, cgs_strv(fill_view, 0, remaining_diff));
                break;
            }
            case CGS__ALIGNMODE_LEFT:
            {
                err = obj.tostr_p(dst, obj.obj, fmt_arg);
                if (err.ec != CGS_OK)
                    break;

                cgs__invoke_writer(dst, fill_view);

                break;
            }
            case CGS__ALIGNMODE_RIGHT:
            {
                cgs__invoke_writer(dst, fill_view);

                if (err.ec != CGS_OK)
                    break;

                err = obj.tostr_p(dst, obj.obj, fmt_arg);
                break;
            }

            default:
                cgs_unreachable();
        }

        return err;
    }
    else
    {
        return obj.tostr_p(dst, obj.obj, fmt_arg);
    }
}

CGS_API CGS_Error cgs__repeatfmt_tostr(CGS_Writer *dst, CGS_RepeatFmt obj, CGS_StrView fmt_arg)
{
    // TODO can do an optimization by checking if dst is actually a string writer.
    // in which case do a memset
    (void)fmt_arg;
    for (unsigned int i = 0; i < obj.n; i++)
    {
        CGS_Error err;
        if ((err = obj.tostr_p(dst, obj.obj, fmt_arg), err.ec != CGS_OK))
            return err;
    }
    return (CGS_Error) {CGS_OK};
}

CGS_API CGS_Error cgs__dstr_tostr(CGS_Writer *dst, const CGS_DStr obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = obj.chars,
            .len   = obj.len,
        }
    );
}

CGS_API CGS_Error cgs__dstr_ptr_tostr(CGS_Writer *dst, const CGS_DStr *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = obj->chars,
            .len   = obj->len,
        }
    );
}

CGS_API CGS_Error cgs__strv_tostr(CGS_Writer *dst, CGS_StrView obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(dst, obj);
}

CGS_API CGS_Error cgs__zstrv_tostr(CGS_Writer *dst, CGS_ZStrView obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(dst, cgs__strv_zstrv1(obj));
}

CGS_API CGS_Error cgs__strbuf_tostr(CGS_Writer *dst, const CGS_StrBuf obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = obj.chars,
            .len   = obj.len,
        }
    );
}

CGS_API CGS_Error cgs__strbuf_ptr_tostr(CGS_Writer *dst, const CGS_StrBuf *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(
        dst,
        (CGS_StrView) {
            .chars = obj->chars,
            .len   = obj->len,
        }
    );
}

CGS_API CGS_Error cgs__mutstr_ref_tostr(CGS_Writer *dst, const CGS_MutStrRef obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(dst, cgs__strv_mutstr_ref2(obj, 0));
}

CGS_PRIVATE CGS_Error cgs__uchar_d_tostr(CGS_Writer *dst, unsigned char obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__invoke_writer(dst, cgs__uc_to_string[obj]);
}

// clang-format off
#define cgs__if_else(cond, then, else) \
_Generic((char (*)[(cond) + 1])0,      \
    char (*)[1]: else,                 \
    char (*)[2]: (then)                \
)

#define cgs__unsigned_of_size(sz) \
typeof(                       \
    _Generic((char (*)[sz])0,     \
        char (*)[1]: (uint8_t) 0, \
        char (*)[2]: (uint16_t)0, \
        char (*)[4]: (uint32_t)0, \
        char (*)[8]: (uint64_t)0  \
    )                             \
)

#define cgs__integer_d_Fmt_tostr(dst, num, fmt_arg)                                       \
return _Generic(num,                                                                      \
    char              : cgs__if_else(CHAR_MIN < 0, cgs__schar_tostr, cgs__uchar_d_tostr), \
    signed char       : cgs__schar_tostr,                                                 \
    unsigned char     : cgs__uchar_d_tostr,                                               \
    short             : cgs__short_tostr,                                                 \
    unsigned short    : cgs__ushort_tostr,                                                \
    int               : cgs__int_tostr,                                                   \
    unsigned int      : cgs__uint_tostr,                                                  \
    long              : cgs__long_tostr,                                                  \
    unsigned long     : cgs__ulong_tostr,                                                 \
    long long         : cgs__llong_tostr,                                                 \
    unsigned long long: cgs__ullong_tostr)                                                \
(dst, num, fmt_arg)
// clang-format on

#define cgs__integer_x_Fmt_tostr(dst, num, byte2hex)                                      \
    do                                                                                    \
    {                                                                                     \
        CGS_Error err      = {CGS_OK};                                                    \
        size_t sz          = sizeof(num);                                                 \
        uint8_t *num_bytes = ((uint8_t *)&(num)) + sizeof(num) - 1;                       \
        bool zero_pad      = true;                                                        \
        while (sz--)                                                                      \
        {                                                                                 \
            if (!zero_pad || num_bytes == (uint8_t *)&(num) || *num_bytes != 0)           \
            {                                                                             \
                CGS_StrView hex_sv = {.chars = (char *)(byte2hex)[*num_bytes], .len = 2}; \
                if (zero_pad && hex_sv.chars[0] == '0')                                   \
                {                                                                         \
                    hex_sv.chars += 1;                                                    \
                    hex_sv.len -= 1;                                                      \
                }                                                                         \
                zero_pad = false;                                                         \
                err      = cgs__invoke_writer(dst, hex_sv);                               \
            }                                                                             \
            num_bytes -= 1;                                                               \
        }                                                                                 \
        return err;                                                                       \
    } while (0)

#define cgs__highest_3bits(n) ((typeof(n))((n) & (((typeof(n))0b111) << ((sizeof(n) * 8) - 3))))

#define cgs__highest_3bits_as_u8(n) (uint8_t)(cgs__highest_3bits(n) >> ((sizeof(n) - 1) * 8))

#define cgs__integer_o_Fmt_tostr(dst, num)                                                       \
    do                                                                                           \
    {                                                                                            \
        cgs__unsigned_of_size(sizeof(num)) unum = (typeof(unum))(num);                           \
        CGS_Error err                           = {CGS_OK};                                      \
        const int bits                          = (int)(sizeof(unum) * 8);                       \
        int iters                               = bits / 3;                                      \
        uint8_t extra_bits                      = 3 - ((sizeof(unum) * 8) % 3);                  \
        uint8_t high3                           = cgs__highest_3bits_as_u8(unum);                \
        uint8_t first_3bits                     = high3 >> extra_bits;                           \
        first_3bits                             = first_3bits >> 5;                              \
        bool zero_pad                           = true;                                          \
        if (first_3bits != 0)                                                                    \
        {                                                                                        \
            zero_pad             = false;                                                        \
            CGS_StrView octal_sv = {                                                             \
                .chars = &(char) {(char)('0' + first_3bits)},                                    \
                .len   = 1,                                                                      \
            };                                                                                   \
            err = cgs__invoke_writer(dst, octal_sv);                                             \
        }                                                                                        \
        unum = (typeof(unum))(unum << (3 - extra_bits));                                         \
                                                                                                 \
        for (int i = 0; i < iters; i++)                                                          \
        {                                                                                        \
            high3       = cgs__highest_3bits_as_u8(unum);                                        \
            first_3bits = high3 >> (8 - 3);                                                      \
            if (i == (iters - 1) || !zero_pad || (first_3bits != 0))                             \
            {                                                                                    \
                zero_pad             = false;                                                    \
                CGS_StrView octal_sv = {.chars = &(char) {(char)('0' + first_3bits)}, .len = 1}; \
                err                  = cgs__invoke_writer(dst, octal_sv);                        \
            }                                                                                    \
            unum = (typeof(unum))(unum << 3);                                                    \
        }                                                                                        \
        return err;                                                                              \
    } while (0)

#define cgs__integer_b_Fmt_tostr(dst, num)                                          \
    do                                                                              \
    {                                                                               \
        CGS_Error err                           = {CGS_OK};                         \
        cgs__unsigned_of_size(sizeof(num)) unum = (typeof(unum))(num);              \
        size_t sz                               = sizeof(unum) * 8;                 \
        unsigned int written                    = 0;                                \
        unsigned int counter                    = (unsigned int)(sizeof(unum) * 8); \
        bool zero_pad                           = true;                             \
        while (written < sz && counter != 0)                                        \
        {                                                                           \
            bool bit = unum & (((typeof(unum))1) << ((sizeof(unum) * 8) - 1));      \
            if (bit)                                                                \
            {                                                                       \
                zero_pad            = false;                                        \
                CGS_StrView bit_str = {.chars = &(char) {'1'}, .len = 1};           \
                err                 = cgs__invoke_writer(dst, bit_str);             \
            }                                                                       \
            else if (!zero_pad || counter == 1)                                     \
            {                                                                       \
                CGS_StrView bit_str = {.chars = &(char) {'0'}, .len = 1};           \
                err                 = cgs__invoke_writer(dst, bit_str);             \
            }                                                                       \
            unum = (typeof(unum))(unum << 1);                                       \
            counter -= 1;                                                           \
        }                                                                           \
        return err;                                                                 \
    } while (0)

// clang-format off
#define CGS__X(ty, extra)                                                                                                \
    CGS_API CGS_Error cgs__Integer_d_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_d_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        cgs__integer_d_Fmt_tostr(dst, obj.obj, fmt_arg);                                                                 \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_x_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_x_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        cgs__integer_x_Fmt_tostr(dst, obj.obj, cgs__byte_to_hex);                                                        \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_o_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_o_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        cgs__integer_o_Fmt_tostr(dst, obj.obj);                                                                          \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_b_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_b_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        cgs__integer_b_Fmt_tostr(dst, obj.obj);                                                                          \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_X_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_X_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        cgs__integer_x_Fmt_tostr(dst, obj.obj, cgs__byte_to_heX);                                                        \
    }                                                                                                                    \
                                                                                                                         \
    CGS_API CGS_Error cgs__Integer_d_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)           \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        return cgs__Integer_d_Fmt_##ty##_tostr(dst, *(CGS__Integer_d_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_x_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)           \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        return cgs__Integer_x_Fmt_##ty##_tostr(dst, *(CGS__Integer_x_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_o_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)           \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        return cgs__Integer_o_Fmt_##ty##_tostr(dst, *(CGS__Integer_o_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_b_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)           \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        return cgs__Integer_b_Fmt_##ty##_tostr(dst, *(CGS__Integer_b_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                    \
    CGS_API CGS_Error cgs__Integer_X_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)           \
    {                                                                                                                    \
        (void)fmt_arg;                                                                                                   \
        return cgs__Integer_X_Fmt_##ty##_tostr(dst, *(CGS__Integer_X_Fmt_##ty *)obj, fmt_arg);                           \
    }

CGS__INTEGER_TYPES(CGS__X, ignore)

#undef CGS__X

#define cgs__floating_fmt(fmt_strlit)                                \
    char buf[64];                                                    \
    int len = snprintf(buf, 64, fmt_strlit, obj.precision, obj.obj); \
    if (len < 0)                                                     \
        return (CGS_Error) {CGS_ENCODING_ERROR};                     \
    return cgs__invoke_writer(                                       \
        dst,                                                         \
        (CGS_StrView) {                                              \
            .chars = buf,                                            \
            .len   = (unsigned int)len,                              \
        }                                                            \
    );

#define CGS__X(ty, extra)                                                                                                  \
    CGS_API CGS_Error cgs__Floating_f_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_f_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*f")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_g_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_g_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*g")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_e_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_e_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*e")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_a_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_a_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*a")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_F_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_F_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*F")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_G_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_G_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*G")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_E_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_E_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*E")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_A_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_A_Fmt_##ty obj, CGS_StrView fmt_arg) \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        cgs__floating_fmt("%.*A")                                                                                          \
    }                                                                                                                      \
                                                                                                                           \
    CGS_API CGS_Error cgs__Floating_f_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_f_Fmt_##ty##_tostr(dst, *(CGS__Floating_f_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_g_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_g_Fmt_##ty##_tostr(dst, *(CGS__Floating_g_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_e_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_e_Fmt_##ty##_tostr(dst, *(CGS__Floating_e_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_a_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_a_Fmt_##ty##_tostr(dst, *(CGS__Floating_a_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_F_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_F_Fmt_##ty##_tostr(dst, *(CGS__Floating_F_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_G_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_G_Fmt_##ty##_tostr(dst, *(CGS__Floating_G_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_E_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_E_Fmt_##ty##_tostr(dst, *(CGS__Floating_E_Fmt_##ty *)obj, fmt_arg);                           \
    }                                                                                                                      \
    CGS_API CGS_Error cgs__Floating_A_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)            \
    {                                                                                                                      \
        (void)fmt_arg;                                                                                                     \
        return cgs__Floating_A_Fmt_##ty##_tostr(dst, *(CGS__Floating_A_Fmt_##ty *)obj, fmt_arg);                           \
    }
// clang-format on

CGS__FLOATING_TYPES(CGS__X, ignore, CGS__X)

#undef CGS__X

CGS_API CGS_Error cgs__bool_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__bool_tostr(dst, *(bool *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__cstr_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__cstr_tostr(dst, *(char **)obj, fmt_arg);
}
CGS_API CGS_Error cgs__ucstr_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__ucstr_tostr(dst, *(unsigned char **)obj, fmt_arg);
}
CGS_API CGS_Error cgs__char_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__char_tostr(dst, *(char *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__schar_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__schar_tostr(dst, *(signed char *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__uchar_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__uchar_tostr(dst, *(unsigned char *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__short_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__short_tostr(dst, *(short *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__ushort_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__ushort_tostr(dst, *(unsigned short *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__int_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__int_tostr(dst, *(int *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__uint_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__uint_tostr(dst, *(unsigned int *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__long_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__long_tostr(dst, *(long *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__ulong_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__ulong_tostr(dst, *(unsigned long *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__llong_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__llong_tostr(dst, *(long long *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__ullong_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__ullong_tostr(dst, *(unsigned long long *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__float_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__float_tostr(dst, *(float *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__double_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__double_tostr(dst, *(double *)obj, fmt_arg);
}

CGS_API CGS_Error cgs__dstr_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__dstr_tostr(dst, *(CGS_DStr *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__dstr_ptr_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__dstr_ptr_tostr(dst, *(CGS_DStr **)obj, fmt_arg);
}
CGS_API CGS_Error cgs__strv_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__strv_tostr(dst, *(CGS_StrView *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__zstrv_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__zstrv_tostr(dst, *(CGS_ZStrView *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__strbuf_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__strbuf_tostr(dst, *(CGS_StrBuf *)obj, fmt_arg);
}
CGS_API CGS_Error cgs__strbuf_ptr_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__strbuf_ptr_tostr(dst, *(CGS_StrBuf **)obj, fmt_arg);
}
CGS_API CGS_Error cgs__mutstr_ref_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__mutstr_ref_tostr(dst, *(CGS_MutStrRef *)obj, fmt_arg);
}

CGS_API CGS_Error cgs__error_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__error_tostr(dst, *(CGS_Error *)obj, fmt_arg);
}

CGS_API CGS_Error cgs__arrayfmt_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__arrayfmt_tostr(dst, *(CGS_ArrayFmt *)obj, fmt_arg);
}

CGS_API CGS_Error cgs__alignfmt_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__alignfmt_tostr(dst, *(CGS_AlignFmt *)obj, fmt_arg);
}

CGS_API CGS_Error cgs__repeatfmt_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg)
{
    (void)fmt_arg;
    return cgs__repeatfmt_tostr(dst, *(CGS_RepeatFmt *)obj, fmt_arg);
}

#endif // CGS__STR_C_INCLUDED
