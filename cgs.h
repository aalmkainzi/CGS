#if !defined(CGS__H_INCLUDED) && !defined(ONLY_TOSTR)
#define CGS__H_INCLUDED

// clang-format off

#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#if !defined(CGS_API)
    #define CGS_API
#endif

#if __STDC_VERSION__ >= 202311L
    #define CGS__NODISCARD(...) [[nodiscard(__VA_ARGS__)]]
#elif defined(__GNUC__)
    #define CGS__NODISCARD(...) __attribute__((warn_unused_result))
#else
    #define CGS__NODISCARD(...)
#endif

#ifndef __clang__
    #define cgs__static_assertx(exp, msg) ((void)_Generic((char (*)[!!(exp) + 1])0, char (*)[2]: (msg)))
#else
    #define cgs__static_assertx(exp, msg) \
        ((void)sizeof(struct {            \
            _Static_assert(exp, msg);     \
            int dummy;                    \
        }))
#endif

// IF_DEF and ARG_n stuff
#define CGS__COMMA()              ,
#define CGS__ARG1_( _1, ... )     _1
#define CGS__ARG1( ... )          CGS__ARG1_( __VA_ARGS__ )
#define CGS__ARG2_( _1, _2, ... ) _2
#define CGS__ARG2( ... )          CGS__ARG2_( __VA_ARGS__ )
#define CGS__INCL( ... )          __VA_ARGS__
#define CGS__OMIT( ... )
#define CGS__OMIT1(a, ...)        __VA_ARGS__
#define CGS__IF_DEF( macro )      CGS__ARG2( CGS__COMMA macro () CGS__INCL, CGS__OMIT, )
// IF_DEF and ARG_n stuff end

// FOREACH stuff
#define CGS__PARENS ()

#define CGS__EXPAND(...)  CGS__EXPAND4(CGS__EXPAND4(CGS__EXPAND4(CGS__EXPAND4(__VA_ARGS__))))
#define CGS__EXPAND4(...) CGS__EXPAND3(CGS__EXPAND3(CGS__EXPAND3(CGS__EXPAND3(__VA_ARGS__))))
#define CGS__EXPAND3(...) CGS__EXPAND2(CGS__EXPAND2(CGS__EXPAND2(CGS__EXPAND2(__VA_ARGS__))))
#define CGS__EXPAND2(...) CGS__EXPAND1(CGS__EXPAND1(CGS__EXPAND1(CGS__EXPAND1(__VA_ARGS__))))
#define CGS__EXPAND1(...) __VA_ARGS__

#define CGS__FOREACH(macro, ...) __VA_OPT__(CGS__EXPAND(CGS__FOREACH_HELPER(macro, __VA_ARGS__)))
#define CGS__FOREACH_HELPER(macro, a1, ...) macro(a1) __VA_OPT__(CGS__FOREACH_REPEAT CGS__PARENS(macro, __VA_ARGS__))
#define CGS__FOREACH_REPEAT() CGS__FOREACH_HELPER
// FOREACH stuff end

#define CGS__VA_OR(otherwise, ...) \
__VA_ARGS__ CGS__IF_EMPTY(otherwise, __VA_ARGS__)

#define CGS__IF_EMPTY(then, ...) \
CGS__JOIN(CGS__IF_EMPTY_, __VA_OPT__(0))(then)

#define CGS__IF_EMPTY_(then) then
#define CGS__IF_EMPTY_0(then)

// macro overloading, from https://github.com/stclib/STC/blob/main/include/stc/common.h
#define CGS__MACRO_OVERLOAD(name, ...) \
CGS__JOIN(name ## _,CGS__NUMARGS(__VA_ARGS__))(__VA_ARGS__)
#define CGS__JOIN0(a, b) a ## b
#define CGS__JOIN(a, b) CGS__JOIN0(a, b)
#define CGS__NUMARGS(...) CGS__APPLY_ARG_N((__VA_ARGS__, CGS__RSEQ_N))
#define CGS__APPLY_ARG_N(args) CGS__ARG_N args
#define CGS__RSEQ_N 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1,
#define CGS__ARG_N(_1,_2,_3,_4,_5,_6,_7,_8,_9,_10,_11,_12,_13,_14,_15,_16,_17,_18,_19,_20,N,...) N

#define cgs__has_type(exp, t) \
_Generic((exp), t: true, default: false)

#define cgs__is_array_of(exp, ty) \
cgs__has_type((typeof(exp)*){}, typeof(ty)(*)[sizeof(exp)/sizeof(ty)])

#define cgs__coerce_fallback(exp, ty, fallback) \
_Generic(exp, \
    ty: (exp), \
    default: (fallback) \
)

#define cgs__coerce(exp, t) \
cgs__coerce_fallback(exp, t, (t){})

#define cgs__coerce4(exp, t1, t2, t3, t4) \
_Generic(exp, t1: exp, t2: exp, t3: exp, t4: exp, default: (t1){})

#define cgs__coerce_cstr(exp) \
cgs__coerce4(exp, char*, const char*, unsigned char*, const unsigned char*)

#define cgs__coerce_not(exp, not_ty, fallback_ty) \
_Generic(exp, \
    not_ty: (fallback_ty){}, \
    default: (exp) \
)

#define cgs__coerce_not_str_generic_assoc(T, name, arg) \
T: (arg){},

#define cgs__coerce_not_str(exp, fallback_ty)                          \
_Generic(exp,                                                          \
    CGS__T_ALL_STRINGS(cgs__coerce_not_str_generic_assoc, fallback_ty) \
    default: (exp)                                                     \
)

#define CGS__CARR_LEN(carr) (sizeof(carr) / sizeof((carr)[0]))

#define CGS__T_APPENDABLE_STRINGS(macro, arg) \
macro(CGS_DStr*    , dstr_ptr  , arg)         \
macro(CGS_StrBuf*  , strbuf_ptr, arg)         \
macro(CGS_MutStrRef, mutstr_ref, arg)

// @ Type: nulstr_t
// @ Description:
//  Refers to null terminated string type. Can be any of:
// - mutstr_t
// - const char*
// - const unsigned char*
// - CGS_ZStrView
// - CGS_StrBuf
// - const CGS_StrBuf*
// - CGS_DStr
// - const CGS_DStr*
#define CGS__T_NULL_TERMINATED_STRINGS(macro, arg) \
CGS__T_APPENDABLE_STRINGS(macro, arg)              \
macro(char*               , cstr      , arg)       \
macro(unsigned char*      , ucstr     , arg)       \
macro(const char*         , cstr      , arg)       \
macro(const unsigned char*, ucstr     , arg)       \
macro(CGS_ZStrView        , strv      , arg)       \
macro(CGS_DStr            , dstr      , arg)       \
macro(CGS_StrBuf          , strbuf    , arg)       \
macro(const CGS_DStr*     , dstr_ptr  , arg)       \
macro(const CGS_StrBuf*   , strbuf_ptr, arg)

// @ Type: mutstr_t
// @ Description:
// Refers to a mutable string type, can be any of:
// - char*
// - unsigned char*
// - char[] (using sizeof as the capacity)
// - unsigned char[] (using sizeof as the capacity)
// - CGS_StrBuf*
// - CGS_DStr*
// - CGS_MutStrRef
#define CGS__T_MUTABLE_STRINGS(macro, arg) \
CGS__T_APPENDABLE_STRINGS(macro, arg)      \
macro(char*         , cstr , arg)          \
macro(unsigned char*, ucstr, arg)          \

// @ Type: anystr_t
// @ Description:
// Refers to a read-only string type, can be any of:
// - mutstr_t
// - const char*
// - const unsigned char*
// - CGS_StrView
// - CGS_ZStrView
// - CGS_StrBuf
// - const CGS_StrBuf*
// - CGS_DStr
// - const CGS_DStr*
#define CGS__T_ALL_STRINGS(macro, arg)      \
CGS__T_NULL_TERMINATED_STRINGS(macro, arg)  \
macro(CGS_StrView, strv, arg)               \

#define cgs__strv_type_erasure(anystr) \
_Generic(anystr, \
    CGS_ZStrView: cgs__strv_zstrv1(cgs__coerce((anystr), CGS_ZStrView)), \
    default: anystr \
)

// @ Type: writer_t
// @ Description:
//  Refers to an appendable type. Can be any of:
// - mutstr_t
// - char[] (using sizeof as the capacity)
// - unsigned char[] (using sizeof as the capacity)
// - FILE*
// - unsigned int* (sums the number of chars to be written)
// - CGS_Writer*
// - CGS_ChainWriter*
// - CGS_CustomWriter*

typedef struct CGS__INCOMPAT {char c;} CGS__INCOMPAT; // used in generic association to not match with anything

// @ Type: CGS_Allocation
// @ Description:
//  pointer + size_t
typedef struct CGS_Allocation
{
    void *ptr;
    size_t n;
} CGS_Allocation;

typedef struct CGS_Allocator CGS_Allocator;

typedef CGS_Allocation(*cgs_alloc_func)  (struct CGS_Allocator*, size_t alignment, size_t n);
typedef void          (*cgs_dealloc_func)(struct CGS_Allocator*, void *ptr, size_t n);
typedef CGS_Allocation(*cgs_realloc_func)(struct CGS_Allocator*, void *ptr, size_t alignment, size_t old_size, size_t new_size);

// @ Type: CGS_Allocator
// @ Description:
//  A type containing allocation callbacks, a pointer to this type is used as an allocation
//  interface. Custom allocators that need bookkeeping data can have this type as their first member.
// @ Examples:
//  1.
//  struct ArenaAllocator
//  {
//      CGS_Allocator base;
//      void *arena_mem;
//      size_t arena_offset;
//  } arena_allocator = {.base = arena_allocator_base()};
//  CGS_Allocator *allocator = (CGS_Allocator*) arena_allocator;
//  CGS_DStr str = cgs_dup(allocator, "hello world");
struct CGS_Allocator
{
    cgs_alloc_func alloc;
    cgs_dealloc_func dealloc;
    cgs_realloc_func realloc;
};

typedef struct CGS_Buffer
{
    char *ptr;
    unsigned int cap;
} CGS_Buffer;

CGS_API CGS_Allocation cgs__allocator_invoke_alloc(CGS_Allocator *allocator, size_t alignment, size_t obj_size, size_t nb);
CGS_API void cgs__allocator_invoke_dealloc(CGS_Allocator *allocator, void *ptr, size_t obj_size, size_t nb);
CGS_API CGS_Allocation cgs__allocator_invoke_realloc(CGS_Allocator *allocator, void *ptr, size_t alignment, size_t obj_size, size_t old_nb, size_t new_nb);

// @ API: cgs_get_default_allocator
// @ Synopsis:
//  CGS_Allocator *cgs_get_default_allocator();
// @ Description:
//  Returns the a pointer to the default allocator, stored as a thread local global object.
// @ Return:
//  The default CGS_Allocator*.
CGS_API CGS_Allocator *cgs_get_default_allocator();

// @ API: cgs_alloc
// @ Synopsis:
//  CGS_Allocation cgs_alloc(CGS_Allocation *allocator, typename T, size_t n);
// @ Description:
//  Invokes the alloc callback of the allocator to allocate `sizeof(T) * n` bytes,
//  with `alignof(T)`
// @ Return:
//  The CGS_Allocation returned from the CGS_Allocator's alloc callback.
#define cgs_alloc(allocator, T, n) \
cgs__allocator_invoke_alloc(allocator, _Alignof(T), sizeof((T){}), (n))

// @ API: cgs_dealloc
// @ Synopsis:
//  CGS_Allocation cgs_dealloc(CGS_Allocation *allocator, void *p, typename T, size_t n);
// @ Description:
//  Invokes the dealloc callback of the allocator to deallocate `p` of size `sizeof(T) * n`.
// @ Return:
//  none.
#define cgs_dealloc(allocator, ptr, T, n) \
cgs__allocator_invoke_dealloc((allocator), (ptr), sizeof((T){}), (n))

// @ API: cgs_realloc
// @ Synopsis:
//  CGS_Allocation cgs_realloc(CGS_Allocation *allocator, void *p, typename T, size_t old_n, size_t new_n);
// @ Description:
//  Invokes the realloc callback of the allocator to reallocate `p`, with
//  previous size `sizeof(T) * old_n`, and new size `sizeof(T) * new_n`, and with an
//  aligment of `alignof(T)`
// @ Return:
//  The CGS_Allocation returned from the CGS_Allocator's realloc callback.
#define cgs_realloc(allocator, ptr, T, old_n, new_n) \
cgs__allocator_invoke_realloc((allocator), (ptr), _Alignof(T), sizeof((T){}), (old_n), (new_n))

// @ API: cgs_alloc_bytes
// @ Synopsis:
//  CGS_Allocation cgs_alloc_bytes(CGS_Allocation *allocator, size_t n);
// @ Description:
//  Invokes the alloc callback of the allocator to allocate `n` bytes with an aligment of
// `alignof(max_align_t)`,
// @ Return:
//  The CGS_Allocation returned from the CGS_Allocator's alloc callback.
#define cgs_alloc_bytes(allocator, n) \
cgs__allocator_invoke_alloc((allocator), _Alignof(max_align_t), 1, (n))

// @ API: cgs_dealloc_bytes
// @ Synopsis:
//  CGS_Allocation cgs_dealloc_bytes(CGS_Allocation *allocator, void *p, size_t n);
// @ Description:
//  Invokes the dealloc callback of the allocator to deallocate `p` of size `n`.
// @ Return:
//  none.
#define cgs_dealloc_bytes(allocator, ptr, n) \
cgs__allocator_invoke_dealloc((allocator), (ptr), 1, (n))

// @ API: cgs_realloc_bytes
// @ Synopsis:
//  CGS_Allocation cgs_realloc_bytes(CGS_Allocation *allocator, void *p, size_t old_n, size_t new_n);
// @ Description:
//  Invokes the realloc callback of the allocator to reallocate `p`, with previous size `old_n`,
//  and new size `new_n`, and with an aligment of `alignof(max_align_t)`
// @ Return:
//  The CGS_Allocation returned from the CGS_Allocator's realloc callback.
#define cgs_realloc_bytes(allocator, ptr, old_n, new_n, actual) \
cgs__allocator_invoke_realloc((allocator), (ptr), _Alignof(max_align_t), 1, (old_n), (new_n))

// @ Type: CGS_DStr
// @ Description:
//  Dynamic string. Holds an instance of CGS_Allocator.
typedef struct CGS_DStr
{
    char *chars;
    CGS_Allocator *allocator;
    unsigned int cap;
    unsigned int len;
} CGS_DStr;

// @ Type: CGS_StrBuf
// @ Description:
//  General purpose non-dynamic string buffer.
typedef struct CGS_StrBuf
{
    char *chars;
    unsigned int cap;
    unsigned int len;
} CGS_StrBuf;

// @ Type: CGS_StrView
// @ Description:
//  Used to view into other strings.
typedef struct CGS_StrView
{
    const char *chars;
    unsigned int len;
} CGS_StrView;

// @ Type: CGS_ZStrView
// @ Description:
//  Used to view into null terminated strings. Guaranteed that `chars[len] == '\0'`.
typedef struct CGS_ZStrView
{
    const char *chars;
    unsigned int len;
} CGS_ZStrView;

// @ Type: CGS_StrViewArray
// @ Description:
//  An array of the CGS_StrView, returned by cgs_split.
typedef struct CGS_StrViewArray
{
    CGS_StrView *strs;
    unsigned int cap;
    unsigned int len;
} CGS_StrViewArray;

enum CGS__MutStrType
{
    CGS__DSTR_TY = 0,
    CGS__STRBUF_TY,
    CGS__BUF_TY
};

// @ Type: CGS_MutStrRef
// @ Description:
//  A reference to any mutstr_t type, constructed with cgs_mutstr_ref.
typedef struct CGS_MutStrRef
{
    unsigned char ty;
    union
    {
        CGS_Buffer buf;
        CGS_DStr *dstr;
        CGS_StrBuf *strbuf;
    } str;
} CGS_MutStrRef;

#define CGS__ERROR_NAMES(X)   \
    X(OK)                     \
    X(DST_TOO_SMALL)          \
    X(ALLOC_ERROR)            \
    X(INDEX_OUT_OF_BOUNDS)    \
    X(BAD_RANGE)              \
    X(NOT_FOUND)              \
    X(BAD_TOKEN)              \
    X(ALIASING_NOT_SUPPORTED) \
    X(ENCODING_ERROR)         \
    X(IO_ERROR)               \
    X(CALLBACK_EXIT)          \
    X(TOO_MANY_ARGS)          \
    X(NOT_ENOUGH_ARGS)        \
    X(BAD_FORMAT)

enum CGS__ErrorCode
{
#define CGS__PREPEND(e) CGS_##e,

    CGS__ERROR_NAMES(CGS__PREPEND)

#undef CGS__PREPEND
};

// @ Type: CGS_Error
// @ Description:
//  A struct containing an error code.
typedef struct CGS_Error
{
    unsigned char ec;
} CGS_Error;

// @ Type: CGS_Writer
// @ Description:
//  A struct containing a write callback. A pointer to this type is the type-erased version of
//  any writer_t type.
typedef struct CGS_Writer
{
    CGS_Error (* const write)(struct CGS_Writer *dst, CGS_StrView str);
} CGS_Writer;

typedef struct CGS_FileWriter
{
    CGS_Writer base;
    FILE *file;
} CGS_FileWriter;

typedef struct CGS_LenWriter
{
    CGS_Writer base;
    unsigned int len;
} CGS_LenWriter;

typedef struct CGS_LenPtrWriter
{
    CGS_Writer base;
    unsigned int *len;
} CGS_LenPtrWriter;

typedef struct CGS_DStrWriter
{
    CGS_Writer base;
    CGS_DStr *dstr;
} CGS_DStrWriter;

typedef struct CGS_StrBufWriter
{
    CGS_Writer base;
    CGS_StrBuf *strbuf;
} CGS_StrBufWriter;

typedef struct CGS_CStrWriter
{
    CGS_Writer base;
    CGS_Buffer buf;
} CGS_CStrWriter;

typedef struct CGS_MutStrRefWriter
{
    CGS_Writer base;
    void *any;
    unsigned int cap_opt;
} CGS_MutStrRefWriter;

// @ Type: CGS_ChainWriter
// @ Description:
//  A pointer to this type is a valid writer_t type, and it writes two writer_t types.
//
//  A CGS_Writer pointer to it can be constructed with cgs_writer_ptr(writer_t a, writer_t b).
typedef struct CGS_ChainWriter
{
    CGS_Writer base;
    CGS_Writer *a;
    CGS_Writer *b;
} CGS_ChainWriter;

typedef struct CGS_CustomWriter
{
    CGS_Writer base;
    void *ctx;
} CGS_CustomWriter;

typedef struct CGS__FixedMutStrRef
{
    char *chars;
    unsigned int *len;
    unsigned int cap;
} CGS__FixedMutStrRef;

typedef struct CGS_ArrayFmt
{
    void *array;
    size_t nb;
    size_t elm_size;
    
    CGS_Error(*elm_tostr)(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
    
    CGS_StrView open;
    CGS_StrView close;
    CGS_StrView separator;
    CGS_StrView trailing_separator;
} CGS_ArrayFmt;

typedef enum CGS__AlignModeEnum
{
    CGS__ALIGNMODE_CENTER,
    CGS__ALIGNMODE_LEFT,
    CGS__ALIGNMODE_RIGHT
} CGS__AlignModeEnum;

typedef struct CGS__AlignModeStruct
{
    unsigned char align_mode;
} CGS__AlignModeStruct;

#define CGS_ALIGN_CENTER (CGS__AlignModeStruct){CGS__ALIGNMODE_CENTER}
#define CGS_ALIGN_LEFT   (CGS__AlignModeStruct){CGS__ALIGNMODE_LEFT}
#define CGS_ALIGN_RIGHT  (CGS__AlignModeStruct){CGS__ALIGNMODE_RIGHT}

#define CGS__ALIGN_CENTER           CGS_ALIGN_CENTER
#define CGS__ALIGN_LEFT             CGS_ALIGN_LEFT
#define CGS__ALIGN_RIGHT            CGS_ALIGN_RIGHT

#define CGS__ALIGN_CGS_ALIGN_CENTER CGS_ALIGN_CENTER
#define CGS__ALIGN_CGS_ALIGN_LEFT   CGS_ALIGN_LEFT
#define CGS__ALIGN_CGS_ALIGN_RIGHT  CGS_ALIGN_RIGHT

typedef struct CGS__AlignFmt
{
    const void *obj;
    CGS_Error(*tostr_p)(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
    unsigned int width;
    CGS__AlignModeStruct align_mode;
    char fill_char;
} CGS__AlignFmt;

typedef struct CGS__RepeatFmt
{
    const void *obj;
    CGS_Error(*tostr_p)(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
    unsigned int n;
} CGS__RepeatFmt;

typedef struct CGS__DStrAppendAllocator
{
    CGS_Allocator base;
    struct CGS_DStr *owner;
} CGS__DStrAppendAllocator;

// @ Type: CGS_AppenderState
// @ Description:
//  The state needed for cgs_appender.
typedef struct CGS_AppenderState
{
    CGS_DStr appender_dstr;
    CGS__DStrAppendAllocator dstr_append_allocator;
    CGS_StrBuf appender_buf;
} CGS_AppenderState;

// @ Type: CGS_Result
// @ Description:
//  CGS_Result(T) is a type containing both T and a CGS_Error.
#define CGS_Result(T) \
struct CGS__Result_##T { typeof(T) val; CGS_Error err; }

#define CGS_Tuple(T, U) \
struct CGS__Tuple_T_##T##U_##U { typeof(T) a; typeof(U) b; }

#define cgs__fmutstr_ref(s, ...) \
CGS__MACRO_OVERLOAD(cgs__fmutstr_ref, s __VA_OPT__(,) __VA_ARGS__)

#define cgs__fmutstr_ref_1_generic_assoc(T, name, arg) \
typeof(T)*: cgs__##name##_as_fmutstr_ref(cgs__coerce((arg), T)),

#define cgs__mutstr_ref_as_fmutstr_ref(s) \
cgs__mutstr_ref_as_fmutstr_ref2(s, &(unsigned int){})

#define cgs__cstr_as_fmutstr_ref(s) \
cgs__buf_as_fmutstr_ref(cgs__buf_from_cstr(s), &(unsigned int){})

#define cgs__ucstr_as_fmutstr_ref(s) \
cgs__buf_as_fmutstr_ref(cgs__buf_from_ucstr(s), &(unsigned int){})

#define cgs__fmutstr_ref_1(s) \
_Generic((typeof(s)*)0, \
    CGS__T_MUTABLE_STRINGS(cgs__fmutstr_ref_1_generic_assoc, s) \
    CGS_Buffer*                         : cgs__buf_as_fmutstr_ref(cgs__coerce((s), CGS_Buffer), &(unsigned int){}), \
    char(*)[sizeof(typeof(s))]          : cgs__buf_as_fmutstr_ref(cgs__buf_from_carr(cgs__coerce((s), char*), sizeof(typeof(s))), &(unsigned int){}), \
    unsigned char(*)[sizeof(typeof(s))] : cgs__buf_as_fmutstr_ref(cgs__buf_from_ucarr(cgs__coerce((s), unsigned char*), sizeof(typeof(s))), &(unsigned int){}) \
)

#define cgs__fmutstr_ref_2(s, lenp) \
_Generic((typeof(s)*)0, \
    char**                              : cgs__buf_as_fmutstr_ref(cgs__buf_from_cstr(cgs__coerce((s), char*)), lenp), \
    unsigned char**                     : cgs__buf_as_fmutstr_ref(cgs__buf_from_ucstr(cgs__coerce((s), unsigned char*)), lenp), \
    char(*)[sizeof(typeof(s))]          : cgs__buf_as_fmutstr_ref(cgs__buf_from_carr(cgs__coerce((s), char*), sizeof(typeof(s))), lenp), \
    unsigned char(*)[sizeof(typeof(s))] : cgs__buf_as_fmutstr_ref(cgs__buf_from_ucarr(cgs__coerce((s), unsigned char*), sizeof(typeof(s))), lenp), \
    CGS_Buffer*                         : cgs__buf_as_fmutstr_ref(cgs__coerce((s), CGS_Buffer), lenp), \
    CGS_MutStrRef*                      : cgs__mutstr_ref_as_fmutstr_ref2(cgs__coerce((s), CGS_MutStrRef), lenp) \
)

#define cgs__fmutstr_ref_zero_len(s, ...) \
CGS__MACRO_OVERLOAD(cgs__fmutstr_ref_zero_len, s __VA_OPT__(,) __VA_ARGS__)

#define cgs__fmutstr_ref_zero_len_1(s) \
_Generic((typeof(s)*)0, \
    CGS_DStr**                          : cgs__dstr_ptr_as_fmutstr_ref(cgs__coerce((s), CGS_DStr*)), \
    CGS_Buffer*                         : cgs__buf_as_fmutstr_ref_zero_len(cgs__coerce((s), CGS_Buffer), &(unsigned int){}), \
    CGS_StrBuf**                        : cgs__strbuf_ptr_as_fmutstr_ref(cgs__coerce((s), CGS_StrBuf*)), \
    char**                              : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_cstr(cgs__coerce((s), char*)), &(unsigned int){}), \
    unsigned char**                     : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_ucstr(cgs__coerce((s), unsigned char*)), &(unsigned int){}), \
    CGS_MutStrRef*                      : cgs__mutstr_ref_as_fmutstr_ref_zero_len(cgs__coerce((s), CGS_MutStrRef), &(unsigned int){}), \
    char(*)[sizeof(typeof(s))]          : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_carr(cgs__coerce((s), char*), sizeof(typeof(s))), &(unsigned int){}), \
    unsigned char(*)[sizeof(typeof(s))] : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_ucarr(cgs__coerce((s), unsigned char*), sizeof(typeof(s))), &(unsigned int){}) \
)

#define cgs__fmutstr_ref_zero_len_2(s, lenp) \
_Generic((typeof(s)*)0, \
    CGS_Buffer*                         : cgs__buf_as_fmutstr_ref_zero_len(cgs__coerce((s), CGS_Buffer), lenp), \
    char**                              : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_cstr(cgs__coerce((s), char*)), lenp), \
    unsigned char**                     : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_ucstr(cgs__coerce((s), unsigned char*)), lenp), \
    CGS_MutStrRef*                      : cgs__mutstr_ref_as_fmutstr_ref_zero_len(cgs__coerce((s), CGS_MutStrRef), lenp), \
    char(*)[sizeof(typeof(s))]          : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_carr(cgs__coerce((s), char*), sizeof(typeof(s))), lenp), \
    unsigned char(*)[sizeof(typeof(s))] : cgs__buf_as_fmutstr_ref_zero_len(cgs__buf_from_ucarr(cgs__coerce((s), unsigned char*), sizeof(typeof(s))), lenp) \
)

// @ API: cgs_len
// @ Synopsis:
//  unsigned cgs_len(anystr_t src);
// @ Description:
//  The length of `src`.
// @ Return:
// Calls `strlen` if `src` is `[const] [unsigned] char *`. Returns the `len` member otherwise.
#define cgs_len(anystr)                                                                                       \
_Generic(anystr,                                                                                              \
    char*                : (unsigned) strlen(cgs__coerce_fallback(anystr, char*, "")),                        \
    unsigned char*       : (unsigned) strlen((char*) cgs__coerce_fallback(anystr, unsigned char*, "")),       \
    CGS_DStr             : ((void)0, cgs__coerce((anystr), CGS_DStr).len),                                    \
    CGS_DStr*            : ((void)0, cgs__coerce((anystr), CGS_DStr*)->len),                                  \
    CGS_StrView          : ((void)0, cgs__coerce((anystr), CGS_StrView).len),                                 \
    CGS_ZStrView         : ((void)0, cgs__coerce((anystr), CGS_ZStrView).len),                                \
    CGS_StrBuf           : ((void)0, cgs__coerce((anystr), CGS_StrBuf).len),                                  \
    CGS_StrBuf*          : ((void)0, cgs__coerce((anystr), CGS_StrBuf*)->len),                                \
    CGS_MutStrRef        : ((void)0, cgs__mutstr_ref_len(cgs__coerce((anystr), CGS_MutStrRef))),              \
    const char*          : (unsigned) strlen(cgs__coerce_fallback(anystr, const char*, "")),                  \
    const unsigned char* : (unsigned) strlen((char*) cgs__coerce_fallback(anystr, const unsigned char*, "")), \
    const CGS_DStr*      : ((void)0, cgs__coerce((anystr), const CGS_DStr*)->len),                            \
    const CGS_StrBuf*    : ((void)0, cgs__coerce((anystr), const CGS_StrBuf*)->len)                           \
)

#define cgs__cap_generic_assoc(T, name, arg) \
typeof(T)*: cgs__##name##_cap,

// @ API: cgs_cap
// @ Synopsis:
//  unsigned cgs_cap(anystr_t src);
// @ Description:
//  The capacity of `src`.
// @ Return:
// Calls `strlen` if `src` is `[const] [unsigned] char *`. If `src` is a CGS_StrView/CGS_ZStrView
// returns its len. Returns the `cap` member otherwise.
#define cgs_cap(anystr)                                               \
_Generic((typeof(anystr)*)0,                                          \
    CGS__T_ALL_STRINGS(cgs__cap_generic_assoc, anystr)                \
    char(*)[sizeof(anystr)]: cgs__return_as_u32,                      \
    unsigned char(*)[sizeof(anystr)]: cgs__return_as_u32              \
)(_Generic((typeof(anystr)*){},                                       \
    char(*)[sizeof(typeof(anystr))]: sizeof(typeof(anystr)),          \
    unsigned char(*)[sizeof(typeof(anystr))]: sizeof(typeof(anystr)), \
    default: cgs__strv_type_erasure(anystr)                           \
))

#define cgs__chars_generic_assoc(T, name, arg) \
T: cgs__##name##_as_cstr,

// @ API: cgs_chars
// @ Synopsis:
//  char *cgs_chars(nulstr_t src);
// @ Description:
//  Takes a nulstr_t string type and returns a pointer to its chars.
// @ Return:
// A pointer to the chars of `src`.
#define cgs_chars(anystr) \
_Generic(anystr, \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__chars_generic_assoc, anystr) \
    CGS__INCOMPAT: 0 \
)(cgs__strv_type_erasure(anystr))

#define cgs_equal(anystr1, anystr2) \
cgs__strv_equal(cgs__strv_1(anystr1), cgs__strv_1(anystr2))

// @ API: cgs_dup
// @ Synopsis:
//  CGS_DStr cgs_dup(anystr_t src, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Alias for cgs_dstr_init_from.
// @ Return:
//  the newly allocated CGS_DStr.
#define cgs_dup(anystr_src, ...) \
cgs_dstr_init_from((anystr_src), __VA_ARGS__)

// @ API:
//  cgs_copy
// @ Synopsis:
//   CGS_Error cgs_copy(mutstr_t dst, anystr_t src);
// @ Description:
//   Copies the src string into the dst string.
// @ Return:
//   If the dst is fixed and its capacity is smaller than the length of src, CGS_DST_TOO_SMALL is returned.
//   If the dst is a CGS_DStr and an allocation error occured, that error is returned.
#define cgs_copy(mutstr_dst, anystr_src) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_copy(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_src)), \
    CGS_DStr*     : cgs__dstr_copy(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_src)), \
    default       : cgs__fmutstr_ref_copy(cgs__fmutstr_ref_zero_len(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_src)) \
)

// @ API: cgs_putc
// @ Synopsis:
//  CGS_Error cgs_putc(CGS_Writer *dst, char c);
// @ Description:
//  Writes a char to dst.
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_putc(writer_dst, c) \
cgs__invoke_writer(cgs_writer_ptr(writer_dst), (CGS_StrView){.chars = &(char){c}, .len = 1})

// @ API: cgs_append
// @ Synopsis:
//  CGS_Error cgs_append(CGS_Writer *dst, anystr_t src);
// @ Description:
//  Writes a string to dst.
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_append(writer_dst, anystr_src) \
cgs__invoke_writer(cgs_writer_ptr(writer_dst), cgs__strv_1(anystr_src))

// @ API: cgs_appendln
// @ Synopsis:
//  CGS_Error cgs_appendln(CGS_Writer *dst, anystr_t src);
// @ Description:
//  Writes a string to dst followed by a newline (two invocations of the writer's callback).
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_appendln(writer_dst, anystr_src) \
cgs__invoke_writer_ln(cgs_writer_ptr(writer_dst), cgs__strv_1(anystr_src))

// @ API: cgs_fwrite
// @ Synopsis:
//  CGS_Error cgs_fwrite(FILE *dst, anystr_t src);
// @ Description:
//  Identical to cgs_append, but restricted to FILE*.
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_fwrite(stream, anystr_src) \
cgs_append(_Generic(stream,FILE*:stream), anystr_src)

// @ API: cgs_fwriteln
// @ Synopsis:
//  CGS_Error cgs_fwriteln(FILE *dst, anystr_t src);
// @ Description:
//  Identical to cgs_appendln, but restricted to FILE*.
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_fwriteln(stream, anystr_src) \
cgs_appendln(_Generic(stream,FILE*:stream), anystr_src)

// @ API: cgs_write
// @ Synopsis:
//  CGS_Error cgs_write(anystr_t src);
// @ Description:
//  Same as calling cgs_fwrite on stdout.
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_write(anystr_src) \
cgs_fwrite(stdout, anystr_src)

// @ API: cgs_writeln
// @ Synopsis:
//  CGS_Error cgs_writeln(anystr_t src);
// @ Description:
//  Same as calling cgs_fwriteln on stdout.
// @ Return:
//  The CGS_Error returned from the writer's callback.
#define cgs_writeln(anystr_src) \
cgs_fwriteln(stdout, anystr_src)

// @ API: cgs_fwrite_tostr
// @ Synopsis:
//  CGS_Error cgs_fwrite_tostr(FILE *dst, T obj);
// @ Description:
//  Identical to cgs_append_tostr, but restricted to FILE*.
// @ Return:
//  The CGS_Error returned from the tostr callback.
#define cgs_fwrite_tostr(stream, obj) \
cgs_append_tostr(_Generic(stream,FILE*:stream), obj)

// @ API: cgs_fwriteln_tostr
// @ Synopsis:
//  CGS_Error cgs_fwriteln_tostr(FILE *dst, T obj);
// @ Description:
//  Identical to cgs_appendln_tostr, but restricted to FILE*.
// @ Return:
//  If the tostr callback returns not CGS_OK, that error is returned, otherwise the CGS_Error returned from writing the newline is returned.
#define cgs_fwriteln_tostr(stream, obj) \
cgs_appendln_tostr(_Generic(stream,FILE*:stream), obj)

// @ API: cgs_write_tostr
// @ Synopsis:
//  CGS_Error cgs_write_tostr(T obj);
// @ Description:
// Same as calling cgs_fwrite_tostr with stdout.
// @ Return:
//  The CGS_Error returned from the tostr callback.
#define cgs_write_tostr(obj) \
cgs_fwrite_tostr(stdout, obj)

// @ API: cgs_writeln_tostr
// @ Synopsis:
//  CGS_Error cgs_writeln_tostr(T obj);
// @ Description:
// Same as calling cgs_fwriteln_tostr with stdout.
// @ Return:
//  If the tostr callback returns not CGS_OK, that error is returned, otherwise the CGS_Error returned from writing the newline is returned.
#define cgs_writeln_tostr(obj) \
cgs_fwriteln_tostr(stdout, obj)

// @ API: cgs_insert
// @ Synopsis:
//  CGS_Error cgs_insert(mutstr_t dst, anystr_t src, unsigned idx);
// @ Description:
//  Inserts the `src` string into `dst` at the specified index. If `dst` is not a CGS_DStr, and its
//  capacity is not big enough, then this function only inserts up to that capacity.
// @ Return:
//  If the index is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is returned.
//  If `dst` is *not* a CGS_DStr and its capacity is not big enough for the insertion, then
//  CGS_DST_TOO_SMALL is returned. If `dst` is a CGS_DStr and its capacity was not large enough
//  for the insertion, and an allocation error occured, then CGS_ALLOC_ERROR is returned.
#define cgs_insert(mutstr_dst, anystr_src, idx) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_insert(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_src), idx), \
    CGS_DStr*     : cgs__dstr_insert(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_src), idx), \
    default       : cgs__fmutstr_ref_insert(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_src), idx) \
)

// @ API: cgs_prepend
// @ Synopsis:
//  CGS_Error cgs_prepend(mutstr_t dst, anystr_t src);
// @ Description:
//  Same as calling cgs_insert at index 0.
// @ Return:
//  If `dst` is *not* a CGS_DStr and its capacity is not big enough for the prepend, then
//  CGS_DST_TOO_SMALL is returned. If `dst` is a CGS_DStr and its capacity was not large enough
//  for the insertion, and an allocation error occured, then CGS_ALLOC_ERROR is returned.
#define cgs_prepend(mutstr_dst, anystr_src) \
cgs_insert(mutstr_dst, anystr_src, 0)

// @ API: cgs_find
// @ Synopsis:
//  1. CGS_Result(unsigned) cgs_find(anystr_t hay, anystr_t needle);
//  2. CGS_Result(unsigned) cgs_find(anystr_t hay, char needle);
// @ Description:
//  Finds the first instance of `needle` inside `hay`.
// @ Return:
//  If the `needle` is not found, the CGS_NOT_FOUND is returned. Otherwise, the index of `needle`
//  within `hay` is returned.
#define cgs_find(anystr_hay, anystr_needle) \
cgs__find(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_count
// @ Synopsis:
//  1. unsigned cgs_count(anystr_t hay, anystr_t needle);
//  2. unsigned cgs_count(anystr_t hay, char needle);
// @ Description:
//  Counts the non-overlapping occurrences of `needle` inside `hay`.
// @ Return:
//  The count.
#define cgs_count(anystr_hay, anystr_needle) \
cgs__count(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_spn
// @ Synopsis:
//  CGS_Result(CGS_StrView) cgs_spn(anystr_t src, anystr_t charset);
// @ Description:
//  Finds the longest leading section in `src` that only contains characters found in `charset`.
// @ Return:
//  A CGS_StrView of that leading section.
#define cgs_spn(anystr, anystr_charset) \
cgs__strv_spn(cgs__strv_1(anystr), cgs__strv_1(anystr_charset))

// @ API: cgs_cspn
// @ Synopsis:
//  CGS_Result(CGS_StrView) cgs_cspn(anystr_t src, anystr_t charset);
// @ Description:
//  Finds the longest leading section in `src` that only contains characters *not* found in `charset`.
// @ Return:
//  A CGS_StrView of that leading section.
#define cgs_cspn(anystr, anystr_charset) \
cgs__strv_cspn(cgs__strv_1(anystr), cgs__strv_1(anystr_charset))

// @ API: cgs_trim_view
// @ Synopsis:
//  CGS_StrView cgs_trim_view(anystr_t src);
// @ Description:
//  none.
// @ Return:
//  A CGS_StrView into `src` without leading or trailing isspace characters.
#define cgs_trim_view(anystr) \
cgs__trim_view(cgs__strv_1(anystr))

// @ API: cgs_trim
// @ Synopsis:
//  CGS_StrView cgs_trim(mutstr_t src);
// @ Description:
//  Removes all leading and trailing isspace characters from `src`.
// @ Return:
//  CGS_OK
#define cgs_trim(mutstr) \
cgs__trim(cgs__fmutstr_ref(mutstr))

// @ API: cgs_clear
// @ Synopsis:
//  CGS_Error cgs_clear(mutstr_t src);
// @ Description:
//  Set the length of `src` to zero, and, if the capacity is at least 1, sets the first byte to '\0'.
// @ Return:
//  CGS_OK
#define cgs_clear(mutstr) \
cgs__fmutstr_ref_clear(cgs__fmutstr_ref_zero_len(mutstr)) \

// @ API: cgs_starts_with
// @ Synopsis:
//  1. bool cgs_starts_with(anystr_t src, anystr_t start);
//  2. bool cgs_starts_with(anystr_t src, char start);
// @ Description:
//  Checks if `src` starts with `start`.
// @ Return:
//  `true` if it does, `false` if it doesn't.
#define cgs_starts_with(anystr_hay, anystr_needle) \
cgs__strv_starts_with(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_ends_with
// @ Synopsis:
//  1. bool cgs_ends_with(anystr_t src, anystr_t end);
//  2. bool cgs_ends_with(anystr_t src, char end);
// @ Description:
//  Checks if `src` ends with `end`.
// @ Return:
//  `true` if it does, `false` if it doesn't.
#define cgs_ends_with(anystr_hay, anystr_needle) \
cgs__strv_ends_with(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_map_chars
// @ Synopsis:
//  CGS_Error cgs_map_chars(mutstr_t base, cgs_char_map_fn map_fn, void *arg = NULL);
// @ Description:
//  Calls `map_fn` on each char of `base` until done, or until `map_fn` returns false.
// @ Return:
//  If `map_fn` returns false, CGS_CALLBACK_EXIT is returned, CGS_OK otherwise.
#define cgs_map_chars(mutstr, map_func, ...) \
cgs__map_chars(cgs__fmutstr_ref(mutstr), map_func, CGS__VA_OR(NULL, __VA_ARGS__))

// @ API: cgs_tolower
// @ Synopsis:
//  CGS_Error cgs_tolower(mutstr_t base);
// @ Description:
//  Calls `tolower` on each char of `base`.
// @ Return:
//  none.
#define cgs_tolower(mutstr) \
cgs__chars_tolower(cgs__fmutstr_ref(mutstr))

// @ API: cgs_toupper
// @ Synopsis:
//  CGS_Error cgs_toupper(mutstr_t base);
// @ Description:
//  Calls `toupper` on each char of `base`.
// @ Return:
//  none.
#define cgs_toupper(mutstr) \
cgs__chars_toupper(cgs__fmutstr_ref(mutstr))

// @ API: cgs_replace
// @ Synopsis:
//  CGS_Result(unsigned) cgs_replace(mutstr_t base, anystr_t target, anystr_t replacement);
// @ Description:
//  Replaces every instance of `target` found in `base` with `replacement`.
// @ Return:
//  If no error occured, the number of replacements is returned. If no instance found,
//  CGS_NOT_FOUND is returned. If either `target` or `replacement` are views into `base`, then
//  CGS_ALIASING_NOT_SUPPORTED is returned. If `base` is not a CGS_DStr, and its capacity is not
//  big enough for a replacement, then CGS_DST_TOO_SMALL is returned. If `base` is a CGS_DStr and
//  a failed reallocation occured, then CGS_ALLOC_ERROR is returned.
#define cgs_replace(mutstr_dst, anystr_target, anystr_replacement) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_replace(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    CGS_DStr*     : cgs__dstr_replace(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    default       : cgs__fmutstr_ref_replace(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)) \
)

// @ API: cgs_replace_first
// @ Synopsis:
//  CGS_Error cgs_replace_first(mutstr_t base, anystr_t target, anystr_t replacement);
// @ Description:
//  Replaces the first instance of `target` found in `base` with `replacement`.
// @ Return:
//  If no instance found, CGS_NOT_FOUND is returned. If `base` is not a CGS_DStr and its capacity
//  is not big enough for the replacement, then CGS_DST_TOO_SMALL is returned. If `base` is a
//  CGS_DStr and a failed reallocation occured, then CGS_ALLOC_ERROR is returned.
#define cgs_replace_first(mutstr_dst, anystr_target, anystr_replacement) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_replace_first(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    CGS_DStr*     : cgs__dstr_replace_first(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    default       : cgs__fmutstr_ref_replace_first(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)) \
)

// @ API: cgs_replace_range
// @ Synopsis:
//  CGS_Error cgs_replace_range(mutstr_t base, unsigned begin, unsigned end, anystr_t replacement);
// @ Description:
//  Erases the range [begin, end) and inserts `replacement` at `begin`.
// @ Return:
//  If begin is greater than or equal length of `base`, CGS_INDEX_OUT_OF_BOUNDS is returned. If
//  `end` is greater than `begin`, CGS_BAD_RANGE is returned. If `base` is not a CGS_DStr and its
//  capacity not big enough for the replacement, then CGS_DST_TOO_SMALL is returned. If `base` is
//  a CGS_DStr and a failed reallocation occured, then CGS_ALLOC_ERROR is returned.
#define cgs_replace_range(mutstr_dst, begin, end, anystr_replacement) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_replace_range(cgs__coerce((mutstr_dst), CGS_MutStrRef), begin, end, cgs__strv_1(anystr_replacement)), \
    CGS_DStr*     : cgs__dstr_replace_range(cgs__coerce((mutstr_dst), CGS_DStr*), begin, end, cgs__strv_1(anystr_replacement)), \
    default       : cgs__fmutstr_ref_replace_range(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), begin, end, cgs__strv_1(anystr_replacement)) \
)

// @ API: cgs_split
// @ Synopsis:
//  CGS_StrViewArray cgs_split(anystr_t base, anystr_t delim, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Splits `base` by `delim`. Empty substrings are kept.
// @ Return:
//  An allocated CGS_StrViewArray of views into `base`.
#define cgs_split(anystr, anystr_delim, ...) \
cgs__strv_split(cgs__strv_1(anystr), cgs__strv_1(anystr_delim), CGS__VA_OR(cgs_get_default_allocator(), __VA_ARGS__))

typedef struct CGS__SplitForeachIter
{
    CGS_StrView *base;
    CGS_StrView *view;
    CGS_StrView delim;
    bool next_done;
    bool done;
} CGS__SplitForeachIter;

// @ API: cgs_split_foreach
// @ Synopsis:
//  for cgs_split_foreach(anystr_t base, anystr_t delim, Name name);
// @ Description:
//  Splits `base` by `delim`. Empty substrings are kept.
// @ Return:
//  Expands into a loop header, `name` is a CGS_StrView of the next substring.
#define cgs_split_foreach(base, delim, name) \
for (bool _b = true; _b; _b = false) \
for (CGS_StrView cgs__base = cgs__strv_1(base); _b; _b = false) \
for (CGS_StrView name = {}; _b; _b = false) \
for (CGS__SplitForeachIter cgs__iter = cgs__split_foreach_begin(&cgs__base, &name, cgs__strv_1(delim)); !cgs__iter.done; cgs__split_foreach_next(&cgs__iter))

#define cgs_join(mutstr_dst, strv_arr, anystr_delim) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__strv_arr_join(cgs__coerce((mutstr_dst), CGS_MutStrRef), strv_arr, cgs__strv_1(anystr_delim)), \
    CGS_DStr*     : cgs__strv_arr_join_into_dstr(cgs__coerce((mutstr_dst), CGS_DStr*), strv_arr, cgs__strv_1(anystr_delim)), \
    default       : cgs__strv_arr_join_into_fmutstr_ref(cgs__fmutstr_ref_zero_len(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), strv_arr, cgs__strv_1(anystr_delim)) \
)

// @ API: cgs_next_token
// @ Synopsis:
//  CGS_Result(CGS_StrView) cgs_next_token(CGS_StrView *walk, anystr_t delim_charset);
// @ Description:
//  Finds the next non-empty, maximal sequence of characters in `*walk` that contains no
//  chars found in `delim_charset`, and advances `*walk` to just past that sequence.
//  The delimiter ending the sequence, if any, is not consumed.
// @ Return:
//  On success, returns a CGS_StrView of that sequence.
//  If no such sequence exists, returns CGS_NOT_FOUND.
#define cgs_next_token(strv_ptr, delim_set) \
cgs__next_token(strv_ptr, cgs__strv_1(delim_set))

// @ API: cgs_skip
// @ Synopsis:
//  1. CGS_StrView cgs_skip(anystr_t src, char delim);
//  2. void cgs_skip(CGS_StrView *walk, char delim);
// @ Description:
//  1. Skips leading instances of `delim` in `src`.
//  2. Skips leading instances of `delim` in `*walk`.
// @ Return:
//  1. A CGS_StrView of `src` after all leading `delim`s have been skipped.
//  2. none.
// @ Examples:
//  1.
//    CGS_StrView s = cgs_skip("    hello world", ' ');
//    assert(cgs_equal(s, "hello world"));
//  2.
//    CGS_StrView walk = cgs_strv("    hello world");
//    cgs_skip(&walk, ' ');
//    assert(cgs_equal(walk, "hello world"));
#define cgs_skip(anystr_src, delim) \
_Generic(anystr_src, \
    CGS_StrView *: cgs__skip_walk(cgs__coerce(anystr_src, CGS_StrView*), delim), \
    default: cgs__skip(cgs__strv_1(cgs__coerce_not(anystr_src, CGS_StrView *, CGS_StrView)), delim) \
)

// @ API: cgs_skip_any
// @ Synopsis:
//  1. CGS_StrView cgs_skip_any(anystr_t src, anystr_t charset);
//  2. void cgs_skip_any(CGS_StrView *walk, anystr_t charset);
// @ Description:
//  1. Skips leading instances of `delim` in `src`.
//  2. Skips leading instances of `delim` in `*walk`.
// @ Return:
//  1. A CGS_StrView of `src` after all leading characters that exist in `charset` have been
//     skipped.
//  2. none.
// @ Examples:
//  1.
//    CGS_StrView s = cgs_skip_any("\n\n    hello world", " \n");
//    assert(cgs_equal(s, "hello world"));
//  2.
//    CGS_StrView walk = cgs_strv("\n\n    hello world");
//    cgs_skip_any(&walk, " \n");
//    assert(cgs_equal(walk, "hello world"));
#define cgs_skip_any(anystr_src, delim_set) \
_Generic(anystr_src, \
    CGS_StrView *: cgs__skip_any_walk(cgs__coerce(anystr_src, CGS_StrView*), cgs__strv_1(delim_set)), \
    default: cgs__skip_any(cgs__strv_1(cgs__coerce_not(anystr_src, CGS_StrView *, CGS_StrView)), cgs__strv_1(delim_set)) \
)

// @ API: cgs_advance
// @ Synopsis:
//  void cgs_advance(CGS_StrView *walk, unsigned int by);
// @ Description:
//  Moves `*walk` forward `by` chars.
// @ Return:
//  none.
// @ Examples:
//  1.
//  CGS_StrView s = cgs_strv("> command");
//  if (cgs_starts_with(s, "> "))
//    cgs_advance(&s, 2);
//  assert(cgs_equal(s, "command"));
#define cgs_advance(strv_ptr, by) \
cgs__advance(strv_ptr, by)

// @ API: cgs_starts_with_tokens
// @ Synopsis:
//  CGS_Result(unsigned) cgs_starts_with_tokens(anystr_t src, anystr_t delim_charset, ...anystr_t tokens);
// @ Description:
//  Checks whether `src` begins with the sequence `tokens`, allowing characters from
//  `delim_charset` to appear before and between them.
//
//  - Any number of delims, including none, may precede each token.
//  - Tokens are otherwise matched exactly (case-sensitive).
//  - A token consisting of a single delim is an *explicit delim token*: it requires one or
//    more delims (any of them) and consumes the whole run. As the first token it may instead
//    match the start of `src`, and as the last token the end of `src`.
//  - Never matches: any other token that starts or ends with a delim, or two consecutive
//    explicit delim tokens.
// @ Return:
//  `.err.ec`: CGS_OK if `src` begins with `tokens`, otherwise CGS_NOT_FOUND.
//
//  `.val`: A length measured from the start of `src`:
//
//  - on CGS_OK, to the end of the match, excluding a trailing explicit delim run.
//  - on CGS_NOT_FOUND, to the end of the last token that did match (0 if none).
// @ Examples:
//  1.
//  CGS_Result(unsigned) a = cgs_starts_with_tokens("#include <a.h>", " \t", "#", "include");
//  CGS_Result(unsigned) b = cgs_starts_with_tokens("  #  include <a.h>", " \t", "#", "include");
//  assert(a.err.ec == CGS_OK && a.val == 8);
//  assert(b.err.ec == CGS_OK && b.val == 12);
//  2.
//  CGS_Result(unsigned) a = cgs_starts_with_tokens("else \t if (x)", " \t", "else", " ", "if", " ");
//  CGS_Result(unsigned) b = cgs_starts_with_tokens("elseif (x)", " \t", "else", " ", "if", " ");
//  CGS_Result(unsigned) c = cgs_starts_with_tokens("else iffy", " \t", "else", " ", "if", " ");
//  assert(a.err.ec == CGS_OK && a.val == 9);
//  assert(b.err.ec == CGS_NOT_FOUND && b.val == 4);
//  assert(c.err.ec == CGS_NOT_FOUND && c.val == 7);
//  3.
//  CGS_Result(unsigned) r = cgs_starts_with_tokens("SELECT * FORM users", " ", "SELECT", "*", "FROM");
//  assert(r.err.ec == CGS_NOT_FOUND && r.val == 8);
#define cgs_starts_with_tokens(anystr_src, delim_set, ...) \
cgs__starts_with_tokens(cgs__strv_1(anystr_src), cgs__strv_1(delim_set), cgs_strv_arr(__VA_ARGS__))

// @ API: cgs_find_tokens
// @ Synopsis:
//  CGS_Result(CGS_StrView) cgs_find_tokens(anystr_t src, anystr_t delim_charset, ...anystr_t tokens);
// @ Description:
//  Finds the first occurrence of the sequence `tokens` in `src`, using the matching rules of
//  cgs_starts_with_tokens. Characters from `delim_charset` may appear between the tokens.
//
//  A match may begin or end in the middle of a word. To require a boundary, make the first
//  and/or last token an *explicit delim token* (a single delim). A first one matches a delim
//  or the start of `src`, and a last one matches a delim or the end of `src`.
// @ Return:
//  `.err.ec`: CGS_OK if a match is found, otherwise CGS_NOT_FOUND.
//
//  `.val`:
//  - On CGS_OK, a view into `src` from the first to the last matched ordinary token, excluding
//  delims matched by a leading or trailing explicit delim token.
//  - On CGS_NOT_FOUND, an empty view.
// @ Examples:
//  1.
//  auto a = cgs_find_tokens("x = max(a, b);", " \t", "max", "(");
//  auto b = cgs_find_tokens("x = max \t (a, b);", " \t", "max", "(");
//  assert(a.err.ec == CGS_OK && cgs_equal(a.val, "max("));
//  assert(b.err.ec == CGS_OK && cgs_equal(b.val, "max \t ("));
//  2.
//  auto a = cgs_find_tokens("print(x);", " ", "int");
//  auto b = cgs_find_tokens("print(x);", " ", " ", "int", " ");
//  auto c = cgs_find_tokens("static int i;", " ", " ", "int", " ");
//  assert(a.err.ec == CGS_OK);         // found inside "print"
//  assert(b.err.ec == CGS_NOT_FOUND);  // no standalone "int"
//  assert(c.err.ec == CGS_OK && cgs_equal(c.val, "int"));
//  3.
//  auto r = cgs_find_tokens("SELECT * FROM t ORDER \n BY id", " \n", "ORDER", "BY");
//  assert(r.err.ec == CGS_OK && cgs_equal(r.val, "ORDER \n BY"));
#define cgs_find_tokens(anystr_src, delim_set, ...) \
cgs__find_tokens(cgs__strv_1(anystr_src), cgs__strv_1(delim_set), cgs_strv_arr(__VA_ARGS__))

// @ API: cgs_del
// @ Synopsis:
//  CGS_Error cgs_del(mutstr_t base, unsigned int begin, unsigned int end);
// @ Description:
//  Erases the range [begin, end) in `base`.
// @ Return:
//  - If `begin` or `end` is greater than the length of `base`, CGS_INDEX_OUT_OF_BOUNDS is returned.
//  - If `begin` is greater than `end`, CGS_BAD_RANGE is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_del(mutstr_dst, begin, end) \
cgs__fmutstr_ref_delete_range(cgs__fmutstr_ref(mutstr_dst), begin, end)

// @ API: cgs_fread_until
// @ Synopsis:
//  CGS_Error cgs_fread_until(mutstr_t dst, FILE *stream, int delim);
// @ Description:
//  Clears `dst`. Reads from `stream` into `dst`, up to and including the first occurrence of
//  `delim`. `delim` is a byte value in [0, 255], or EOF to read to the end of the stream.
// @ Return:
//  - If `delim` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If the stream ends before `delim` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from `stream` fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_fread_until(mutstr_dst, stream, delim) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_fread_until(cgs__coerce((mutstr_dst), CGS_MutStrRef), stream, delim), \
    CGS_DStr*     : cgs__dstr_fread_until(cgs__coerce((mutstr_dst), CGS_DStr*), stream, delim), \
    default       : cgs__fmutstr_ref_fread_until(cgs__fmutstr_ref_zero_len(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), stream, delim) \
)

// @ API: cgs_append_fread_until
// @ Synopsis:
//  CGS_Error cgs_append_fread_until(mutstr_t dst, FILE *stream, int delim);
// @ Description:
//  Reads from `stream` and appends to `dst`, up to and including the first occurrence of
//  `delim`. `delim` is a byte value in [0, 255], or EOF to read to the end of the stream.
// @ Return:
//  - If `delim` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If the stream ends before `delim` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from `stream` fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_append_fread_until(mutstr_dst, stream, delim) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_append_fread_until(cgs__coerce((mutstr_dst), CGS_MutStrRef), stream, delim), \
    CGS_DStr*     : cgs__dstr_append_fread_until(cgs__coerce((mutstr_dst), CGS_DStr*), stream, delim), \
    default       : cgs__fmutstr_ref_append_fread_until(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), stream, delim) \
)

// @ API: cgs_fread_line
// @ Synopsis:
//  CGS_Error cgs_fread_line(mutstr_t dst, FILE *stream);
// @ Description:
//  Clears `dst`. Reads a line from `stream` into `dst`, up to and including the first `'\n'`.
//  Identical to cgs_fread_until(dst, stream, '\n').
// @ Return:
//  - If `'\n'` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If the stream ends before `'\n'` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from `stream` fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_fread_line(mutstr_dst, stream) \
cgs_fread_until(mutstr_dst, stream, '\n')

// @ API: cgs_append_fread_line
// @ Synopsis:
//  CGS_Error cgs_append_fread_line(mutstr_t dst, FILE *stream);
// @ Description:
//  Reads a line from `stream` and appends it to `dst`, up to and including the first `'\n'`.
//  Identical to cgs_append_fread_until(dst, stream, '\n').
// @ Return:
//  - If `'\n'` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If the stream ends before `'\n'` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from `stream` fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_append_fread_line(mutstr_dst, stream) \
cgs_append_fread_until(mutstr_dst, stream, '\n')

// @ API: cgs_read_line
// @ Synopsis:
//  CGS_Error cgs_read_line(mutstr_t dst);
// @ Description:
//  Clears `dst`. Reads a line from stdin into `dst`, up to and including the first `'\n'`.
//  Identical to cgs_fread_line(dst, stdin).
// @ Return:
//  - If `'\n'` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If stdin ends before `'\n'` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from stdin fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_read_line(mutstr_dst) \
cgs_fread_line(mutstr_dst, stdin)

// @ API: cgs_append_read_line
// @ Synopsis:
//  CGS_Error cgs_append_read_line(mutstr_t dst);
// @ Description:
//  Reads a line from stdin and appends it to `dst`, up to and including the first `'\n'`.
//  Identical to cgs_append_fread_line(dst, stdin).
// @ Return:
//  - If `'\n'` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If stdin ends before `'\n'` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from stdin fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_append_read_line(mutstr_dst) \
cgs_append_fread_line(mutstr_dst, stdin)

// @ API: cgs_read_until
// @ Synopsis:
//  CGS_Error cgs_read_until(mutstr_t dst, int delim);
// @ Description:
//  Clears `dst`. Reads from stdin into `dst`, up to and including the first occurrence of
//  `delim`. `delim` is a byte value in [0, 255], or EOF to read to the end of stdin.
//  Identical to cgs_fread_until(dst, stdin, delim).
// @ Return:
//  - If `delim` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If stdin ends before `delim` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from stdin fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_read_until(mutstr_dst, delim) \
cgs_fread_until(mutstr_dst, stdin, delim)

// @ API: cgs_append_read_until
// @ Synopsis:
//  CGS_Error cgs_append_read_until(mutstr_t dst, int delim);
// @ Description:
//  Reads from stdin and appends to `dst`, up to and including the first occurrence of
//  `delim`. `delim` is a byte value in [0, 255], or EOF to read to the end of stdin.
//  Identical to cgs_append_fread_until(dst, stdin, delim).
// @ Return:
//  - If `delim` is reached and everything fits in `dst`, CGS_OK is returned.
//  - If stdin ends before `delim` is found, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If reading from stdin fails, CGS_IO_ERROR is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERR is returned.
#define cgs_append_read_until(mutstr_dst, delim) \
cgs_append_fread_until(mutstr_dst, stdin, delim)

#define cgs__writer_impl(writer)  \
_Generic((typeof(writer)*)0,  \
    CGS_Writer*      : (writer),  \
    CGS_FileWriter*  : (writer),  \
    CGS_LenWriter*   : (writer),  \
    CGS_DStrWriter*  : (writer),  \
    CGS_CStrWriter*  : (writer),  \
    CGS_ChainWriter* : (writer),  \
    CGS_CustomWriter*: (writer),  \
    cgs__convert_to_writer_generic_associations(writer, CGS__EXPAND1) \
)

#define cgs_writer(writer, ...) \
__VA_OPT__( cgs__chain_writer(writer, __VA_ARGS__) ) \
CGS__IF_EMPTY(cgs__writer_impl(writer), __VA_ARGS__)

#define cgs__writer_ptr_impl(writer) \
(CGS_Writer*)                      \
_Generic((typeof(writer)*)0,   \
    CGS_Writer**      : (writer),  \
    CGS_FileWriter**  : (writer),  \
    CGS_LenWriter**   : (writer),  \
    CGS_DStrWriter**  : (writer),  \
    CGS_CStrWriter**  : (writer),  \
    CGS_ChainWriter** : (writer),  \
    CGS_CustomWriter**: (writer),  \
    cgs__convert_to_writer_generic_associations(writer, cgs__local_ref) \
)

// @ API: cgs_writer_ptr
// @ Synopsis:
//  1. CGS_Writer *cgs_writer_ptr(writer_t writer);
//  2. CGS_Writer *cgs_writer_ptr(writer_t a, writer_t b);
// @ Description:
// 1. Converts the writer_t into a CGS_Writer.
// 2. Combines `a` and `b` into a CGS_ChainWriter, which writes to both.
// @ Return:
//  A pointer to a CGS_Writer. The pointer is valid until the end of the current scope.
#define cgs_writer_ptr(writer, ...) \
__VA_OPT__( \
    (CGS_Writer*) cgs__local_ref( \
        cgs__chain_writer(writer, __VA_ARGS__) \
    ) \
) \
CGS__IF_EMPTY( \
    cgs__writer_ptr_impl(writer), \
    __VA_ARGS__ \
)

#define cgs__convert_to_writer_generic_associations(writer, macro)                                                                                                                                                     \
    CGS_DStr**                                  : macro((CGS_DStrWriter){.base = {.write = cgs__DStrWriter_write}, .dstr = cgs__coerce((writer), CGS_DStr*)}),                                                         \
    CGS_StrBuf**                                : macro((CGS_StrBufWriter){.base = {.write = cgs__StrBufWriter_write}, .strbuf = cgs__coerce((writer), CGS_StrBuf*)}),                                                 \
    CGS_MutStrRef*                              : macro(cgs__mutstr_ref_to_writer(cgs__coerce((writer), CGS_MutStrRef))),                                                                                              \
    char(*)[sizeof(typeof(writer))]         : macro((CGS_CStrWriter){.base = {.write = cgs__CStrWriter_write}, .buf = {.cap = sizeof(typeof(writer)), .ptr = (char*) cgs__coerce((writer), char*)}}),          \
    unsigned char(*)[sizeof(typeof(writer))]: macro((CGS_CStrWriter){.base = {.write = cgs__CStrWriter_write}, .buf = {.cap = sizeof(typeof(writer)), .ptr = (char*) cgs__coerce((writer), unsigned char*)}}), \
    FILE**                                      : macro((CGS_FileWriter){.base = {.write = cgs__FileWriter_write}, .file = cgs__coerce((writer), FILE*)}),                                                             \
    unsigned int**                              : macro((CGS_LenPtrWriter){.base = {.write = cgs__LenPtrWriter_write}, .len = cgs__coerce((writer), unsigned int*)})                                                   \

#define cgs__local_ref(...) \
(&(typeof(__VA_ARGS__)[]){__VA_ARGS__}[0])

#define cgs_len_writer() \
(CGS_LenWriter){.base = {.write = cgs__LenWriter_write}}

#define cgs__chain_writer(writer_1, writer_2) \
(CGS_ChainWriter){.base = {.write = cgs__ChainWriter_write}, .a = cgs__writer_ptr_impl(writer_1), .b = cgs__writer_ptr_impl(writer_2)}

// @ API: cgs_strv_arr_from
// @ Synopsis:
//  1. CGS_StrViewArray cgs_strv_arr_from(CGS_StrView arr[N]);
//  2. CGS_StrViewArray cgs_strv_arr_from(CGS_StrView *arr, unsigned int n);
// @ Description:
//  1. Constructs a CGS_StrViewArray from `arr`, using the same length.
//  2. Constructs a CGS_StrViewArray from `arr`, using `n` as the length.
// @ Return:
//  The CGS_StrViewArray.
#define cgs_strv_arr_from(strv_carr, ...)                                                                                                                    \
cgs__strv_arr_from(                                                                                                                                          \
    strv_carr,                                                                                                                                               \
    CGS__VA_OR((                                                                                                                                             \
        cgs__static_assertx(cgs__is_array_of((strv_carr), CGS_StrView), "Must pass StrView[N] or StrView* with length argument"), CGS__CARR_LEN(strv_carr)), \
        __VA_ARGS__                                                                                                                                          \
    )                                                                                                                                                        \
)

#define CGS__STRV_COMMA(anystr) \
cgs__strv_1(anystr),

// @ API: cgs_strv_arr
// @ Synopsis:
//  CGS_StrViewArray cgs_strv_arr(...anystr_t);
// @ Description:
//  Converts each passed string into a CGS_StrView and collects them into an array.
// @ Return:
//  A CGS_StrViewArray containing views into the passed strings.
//  The array is valid until the end of the current scope.
#define cgs_strv_arr(...)                                                                 \
(                                                                                         \
(CGS_StrViewArray) {                                                                      \
    .len  = CGS__CARR_LEN(((CGS_StrView[]){CGS__FOREACH(CGS__STRV_COMMA, __VA_ARGS__)})), \
    .cap  = CGS__CARR_LEN(((CGS_StrView[]){CGS__FOREACH(CGS__STRV_COMMA, __VA_ARGS__)})), \
    .strs = (CGS_StrView[]){CGS__FOREACH(CGS__STRV_COMMA, __VA_ARGS__)}                   \
}                                                                                         \
)

// @ API: cgs_strbuf_init_from_cstr
// @ Synopsis:
//  1. CGS_StrBuf cgs_strbuf_init_from_cstr([unsigned] char cstr[N]);
//  2. CGS_StrBuf cgs_strbuf_init_from_cstr([unsigned] char *cstr, unsigned int n);
//  3. CGS_StrBuf cgs_strbuf_init_from_cstr([unsigned] char *cstr);
// @ Description:
//  1. Determines the length of `cstr` using strlen. The capacity is the size of the passed array.
//  2. Same as (1), but the capacity is `n`.
//  3. Same as (1), but the capacity is the length of `cstr` + 1.
// @ Return:
//  The constructed CGS_StrBuf.
#define cgs_strbuf_init_from_cstr(cstr, ...) \
CGS__MACRO_OVERLOAD(cgs__strbuf_init_from_cstr, cstr __VA_OPT__(,) __VA_ARGS__)

#define cgs__strbuf_init_from_cstr_1(cstr)                                                                         \
_Generic(&(typeof(cstr)){},                                                                                        \
    char(*)[sizeof(typeof(cstr))]          : cgs__strbuf_from_cstr_cap((const char*)(cstr), sizeof(typeof(cstr))), \
    unsigned char(*)[sizeof(typeof(cstr))] : cgs__strbuf_from_cstr_cap((const char*)(cstr), sizeof(typeof(cstr))), \
    char**                                 : cgs__strbuf_from_cstr((const char*)(cstr)),                           \
    unsigned char**                        : cgs__strbuf_from_cstr((const char*)(cstr))                            \
)

#define cgs__strbuf_init_from_cstr_2(cstr, cap) \
cgs__strbuf_from_cstr_cap(_Generic((cstr), char*:(char*)(cstr), unsigned char*:(char*)(cstr)), cap)

// @ API: cgs_strbuf_init_from_buf
// @ Synopsis:
//  1. CGS_StrBuf cgs_strbuf_init_from_buf([unsigned] char buf[N]);
//  2. CGS_StrBuf cgs_strbuf_init_from_buf([unsigned] char *buf, unsigned int n);
// @ Description:
//  1. Creates an empty string buffer over `buf` by setting its first byte to `'\0'`. The capacity
//     is the size of the passed array.
//  2. Same as (1), but the capacity is `n`.
// @ Return:
//  The constructed CGS_StrBuf.
#define cgs_strbuf_init_from_buf(buf, ...) \
CGS__MACRO_OVERLOAD(cgs__strbuf_init_from_buf, buf __VA_OPT__(,) __VA_ARGS__)

#define cgs__carr_to_buf(carr) \
_Generic(&(typeof(carr)){}, \
    char(*)[sizeof(typeof(carr))]: (CGS_Buffer){.ptr = (char*) (carr), .cap = sizeof(carr)}, \
    unsigned char(*)[sizeof(typeof(carr))]: (CGS_Buffer){.ptr = (char*) (carr), .cap = sizeof(carr)}, \
    CGS_Buffer*: (carr) \
)

#define cgs__strbuf_init_from_buf_1(buf) \
cgs__strbuf_from_buf(cgs__carr_to_buf(buf))

#define cgs__strbuf_init_from_buf_2(buf, cap_) \
cgs__strbuf_from_buf((CGS_Buffer){.ptr = (char*) _Generic(buf,char*:(buf),unsigned char*:(buf),void*:(buf)), .cap = (cap_)})

#define cgs__cstr_to_buf(carr, ...) \
CGS__MACRO_OVERLOAD(cgs__cstr_to_buf, carr __VA_OPT__(,) __VA_ARGS__)

#define cgs__cstr_to_buf_1(carr) \
_Generic((typeof(carr)*){}, \
    char(*)[sizeof(typeof(carr))]: (CGS_Buffer){.ptr = (char*) (carr), .cap = sizeof(carr)}, \
    unsigned char(*)[sizeof(typeof(carr))]: (CGS_Buffer){.ptr = (char*) (carr), .cap = sizeof(carr)} \
)

#define cgs__cstr_to_buf_2(carr_or_ptr, cap_) \
((void)_Generic(carr_or_ptr, \
    char(*)[sizeof(typeof(carr_or_ptr))]: 0, \
    unsigned char(*)[sizeof(typeof(carr_or_ptr))]: 0, \
    char*: 0, \
    unsigned char*: 0 \
), \
(CGS_Buffer){.ptr = (char*) (carr_or_ptr), .cap = (cap_)})

// @ API: cgs_mutstr_ref
// @ Synopsis:
//  1. CGS_MutStrRef cgs_mutstr_ref(mutstr_t s);
//  2. CGS_MutStrRef cgs_mutstr_ref([unsigned] char *cstr, unsigned int cap);
// @ Description:
//  1. Creates a type-erased mutable reference to `s`.
//  If `s` is a CGS_DStr*, the reference can reallocate it, just as if the CGS_DStr* were passed
//  directly.
//  2. Same as (1) for `cstr`, but the capacity is `cap`.
// @ Return:
//  A CGS_MutStrRef referring to the passed string. It is valid only as long as that string is.
#define cgs_mutstr_ref(mutstr, ...) \
CGS__JOIN(cgs__mutstr_ref, __VA_OPT__(2))((mutstr) __VA_OPT__(,) __VA_ARGS__)

#define cgs__mutstr_ref(mutstr)                                                                                                                   \
_Generic((typeof(mutstr)*){},                                                                                                                     \
char**                                   : cgs__cstr_as_mutstr_ref,                                                                               \
unsigned char**                          : cgs__ucstr_as_mutstr_ref,                                                                              \
CGS_DStr**                               : cgs__dstr_ptr_as_mutstr_ref,                                                                           \
CGS_StrBuf**                             : cgs__strbuf_ptr_as_mutstr_ref,                                                                         \
CGS_MutStrRef*                           : cgs__mutstr_ref_as_mutstr_ref,                                                                         \
char(*)[sizeof(typeof(mutstr))]          : cgs__buf_as_mutstr_ref,                                                                                \
unsigned char(*)[sizeof(typeof(mutstr))] : cgs__buf_as_mutstr_ref                                                                                 \
)(_Generic((typeof(mutstr)*){},                                                                                                                   \
    char(*)[sizeof(typeof(mutstr))]          : (CGS_Buffer){.ptr =         cgs__coerce((mutstr), char*),          .cap = sizeof(typeof(mutstr))}, \
    unsigned char(*)[sizeof(typeof(mutstr))] : (CGS_Buffer){.ptr = (char*) cgs__coerce((mutstr), unsigned char*), .cap = sizeof(typeof(mutstr))}, \
    default                                  : (mutstr)                                                                                           \
))

#define cgs__mutstr_ref2(carr_or_ptr, cap_) \
(CGS_MutStrRef){.ty = CGS__BUF_TY, .str.buf = cgs__cstr_to_buf(carr_or_ptr, cap_)} \

// @ API: cgs_appender
// @ Synopsis:
//  CGS_MutStrRef cgs_appender(mutstr_t s, CGS_AppenderState *state);
// @ Description:
//  Creates an initially empty string over the unused space at the end of `s`. Writes to it go
//  directly into the buffer of `s`, but the length of `s` is only updated once you call
//  cgs_commit_appender(s, appender). If `s` is a CGS_DStr*, writing to the appender can
//  reallocate it. Don't modify `s` directly between creating the appender and committing it.
// @ Return:
//  A CGS_MutStrRef that writes into the tail of `s`. It is valid only as long as both `s` and
//  `state` are.
#define cgs_appender(mutstr_owner, appender_state) \
cgs__make_appender_mutstr_ref(cgs_mutstr_ref(mutstr_owner), (appender_state))

// @ API: cgs_commit_appender
// @ Synopsis:
//  CGS_Error cgs_commit_appender(mutstr_t s, CGS_MutStrRef appender);
// @ Description:
//  Updates the length of `s` to include what was written to `appender`, which must have been
//  created from `s` by calling cgs_appender(s, &state).
// @ Return:
//  CGS_OK.
#define cgs_commit_appender(mutstr_owner, appender) \
cgs__mutstr_ref_commit_appender(cgs_mutstr_ref(mutstr_owner), appender)

// @ API: cgs_strv
// @ Synopsis:
//  1. CGS_StrView cgs_strv(anystr_t str);
//  2. CGS_StrView cgs_strv(anystr_t str, unsigned int from);
//  3. CGS_StrView cgs_strv(anystr_t str, unsigned int from, unsigned int to_exclusive);
// @ Description:
//  1. Creates a view of the whole of `str`.
//  2. Same as (1), but the view starts at index `from`.
//  3. Same as (2), but the view covers the range [from, to_exclusive).
// @ Return:
//  The constructed CGS_StrView. It is valid only as long as the data it views.
#define cgs_strv(anystr, ...) \
CGS__MACRO_OVERLOAD(cgs__strv, anystr __VA_OPT__(,) __VA_ARGS__)

#define cgs__strv_generic_assoc(T, name, arg) \
T: cgs__strv_##name##arg,

#define cgs__strv_1(anystr)                        \
_Generic(anystr,                                   \
    CGS__T_ALL_STRINGS(cgs__strv_generic_assoc, 1) \
    CGS__INCOMPAT: 0                               \
)(cgs__strv_type_erasure(anystr))

#define cgs__strv_2(anystr, begin, ...)            \
_Generic(anystr,                                   \
    CGS__T_ALL_STRINGS(cgs__strv_generic_assoc, 2) \
    CGS__INCOMPAT: 0                               \
)(cgs__strv_type_erasure(anystr), begin)

#define cgs__strv_3(anystr, begin, end)            \
_Generic(anystr,                                   \
    CGS__T_ALL_STRINGS(cgs__strv_generic_assoc, 3) \
    CGS__INCOMPAT: 0                               \
)(cgs__strv_type_erasure(anystr), begin, end)

#define cgs__strv_allow_char_generic_assoc(T, name, arg) \
T: cgs__strv_##name##1(cgs__strv_type_erasure(cgs__coerce((arg), T))),

#define cgs__strv_1_allow_char(anystr_or_char) \
_Generic(anystr_or_char, \
    CGS__T_ALL_STRINGS(cgs__strv_allow_char_generic_assoc, anystr_or_char) \
    default: (CGS_StrView){.chars = (&(char){cgs__coerce_not_str(anystr_or_char, char)}), .len = 1} \
)

// @ API: cgs_zstrv
// @ Synopsis:
//  1. CGS_ZStrView cgs_zstrv(nulstr_t base);
//  2. CGS_ZStrView cgs_zstrv(nulstr_t base, unsigned int begin);
// @ Description:
//  1. Creates a view of the whole of `base`.
//  2. Same as (1), but the view starts at index `begin`.
// @ Return:
//  The constructed CGS_ZStrView. It is valid only as long as the data it views.
#define cgs_zstrv(nstr, ...) \
CGS__MACRO_OVERLOAD(cgs__zstrv, nstr __VA_OPT__(,) __VA_ARGS__)

#define cgs__zstrv_generic_assoc(T, name, arg) \
T: cgs__zstrv_##name##arg,

#define cgs__zstrv_1(nstr) \
_Generic(nstr, \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__zstrv_generic_assoc, 1) \
    CGS__INCOMPAT: 0 \
)(nstr)

#define cgs__zstrv_2(nstr, begin) \
_Generic(nstr, \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__zstrv_generic_assoc, 2) \
    CGS__INCOMPAT: 0 \
)(nstr, begin)

// @ API: cgs_dstr_init
// @ Synopsis:
//  CGS_DStr cgs_dstr_init(unsigned int initial_cap = 0, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Creates an empty CGS_DStr with room for at least `initial_cap` characters. `allocator` is used
//  for its allocations.
// @ Return:
//  The constructed CGS_DStr. Release it with cgs_dstr_deinit(&dstr) when done.
#define cgs_dstr_init(...) \
__VA_OPT__(CGS__MACRO_OVERLOAD(cgs__dstr_init, __VA_ARGS__)) \
CGS__IF_EMPTY(cgs__dstr_init_0() __VA_OPT__(,) __VA_ARGS__)

#define cgs__dstr_init_0() \
cgs__dstr_init(0, cgs_get_default_allocator())

#define cgs__dstr_init_1(cap) \
cgs__dstr_init((cap), cgs_get_default_allocator())

#define cgs__dstr_init_2(cap, allocator) \
cgs__dstr_init((cap), (allocator))

// @ API: cgs_dstr_init_from
// @ Synopsis:
//  CGS_DStr cgs_dstr_init_from(anystr_t src, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Creates a dynamic string holding a copy of `src`. `allocator` is used for its allocations.
// @ Return:
//  The constructed CGS_DStr. Release it with cgs_dstr_deinit(&dstr) when done.
#define cgs_dstr_init_from(anystr_src, ...) \
cgs__dstr_init_from(cgs__strv_1(anystr_src), CGS__VA_OR(cgs_get_default_allocator(), __VA_ARGS__))

// @ API: cgs_dstr_deinit
// @ Synopsis:
//  void cgs_dstr_deinit(CGS_DStr *dstr);
// @ Description:
//  Releases the memory owned by `dstr` using its allocator. Any views or references into it become
//  invalid.
// @ Return:
//  none.
#define cgs_dstr_deinit(dstr) \
cgs__dstr_deinit(dstr)

// @ API: cgs_dstr_shrink_to_fit
// @ Synopsis:
//  CGS_Error cgs_dstr_shrink_to_fit(CGS_DStr *dstr);
// @ Description:
//  Reduces the capacity of `dstr` to the minimum needed for its current contents. This may
//  reallocate, invalidating any view into it.
// @ Return:
//  - If reallocation fails, CGS_ALLOC_ERR is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_dstr_shrink_to_fit(dstr) \
cgs__dstr_shrink_to_fit(dstr)

// @ API: cgs_dstr_ensure_cap
// @ Synopsis:
//  CGS_Error cgs_dstr_ensure_cap(CGS_DStr *dstr, unsigned int cap);
// @ Description:
//  Grows `dstr` so that its capacity is at least `cap`, leaving its contents unchanged. Does
//  nothing if the capacity is already large enough. Growing may reallocate, invalidating any
//  views into it.
// @ Return:
//  - If reallocation fails, CGS_ALLOC_ERR is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_dstr_ensure_cap(dstr, new_cap) \
cgs__dstr_ensure_cap(dstr, new_cap)

// helper macro
#define cgs__tostr_each(x) \
cgs__get_tostr_func(typeof(x))(cgs__as_writer, x, (CGS_StrView){}); \

#define cgs__tostr_foreach_arg(...) \
__VA_OPT__( \
CGS__FOREACH(cgs__tostr_each, __VA_ARGS__); \
)

// @ API: cgs_append_tostr_many
// @ Synopsis:
//  void cgs_append_tostr_many(writer_t dst, ...T);
// @ Description:
//  For each argument in order, invokes the tostr registered for its type, appending to `dst`.
//  Each argument can be of any type T that has a registered tostr.
// @ Return:
//  none.
#define cgs_append_tostr_many(writer_dst, ...) \
do \
{ \
    CGS_Writer *cgs__as_writer = cgs_writer_ptr(writer_dst); \
    (void)cgs__as_writer; \
    cgs__tostr_foreach_arg(__VA_ARGS__); \
} while(0)

// @ API: cgs_tostr_many
// @ Synopsis:
//  void cgs_tostr_many(mutstr_t dst, ...T);
// @ Description:
//  Clears `dst`. For each argument in order, invokes the tostr registered for its type,
//  appending to `dst`. Each argument can be of any type T that has a registered tostr.
// @ Return:
//  none.
#define cgs_tostr_many(mutstr_dst, ...) \
do \
{ \
    CGS_MutStrRef cgs__dst_as_mutstr_ref = cgs_mutstr_ref(mutstr_dst); \
    cgs_clear(cgs__dst_as_mutstr_ref); \
    CGS_Writer *cgs__as_writer = cgs_writer_ptr(cgs__dst_as_mutstr_ref); \
    cgs__tostr_foreach_arg(__VA_ARGS__); \
} while(0)

#define cgs__arg_count_each(a) \
+1

#define cgs__as_ptr(a) \
(void*)&(typeof(((void)0,a))[]){(a),}[0]

#define cgs__as_ptr_elm(a) \
cgs__as_ptr(a),

#define cgs__tostr_p_func_elm(a) \
(CGS_Error(*)(CGS_Writer*, const void*, CGS_StrView))cgs__get_tostr_p_func(typeof(a)),

#define cgs__fmt_helper(fmt_func, writer, fmt, ...)                                                                   \
    __VA_OPT__(fmt_func(                                                                                              \
            writer,                                                                                                   \
            cgs__zstrv_1(fmt),                                                                                        \
            0 CGS__FOREACH(cgs__arg_count_each, __VA_ARGS__),                                                         \
            (void*[]){CGS__FOREACH(cgs__as_ptr_elm, __VA_ARGS__)},                                                    \
            (CGS_Error(*[])(CGS_Writer*, const void*, CGS_StrView)){CGS__FOREACH(cgs__tostr_p_func_elm, __VA_ARGS__)} \
        )                                                                                                             \
    )                                                                                                                 \
    CGS__IF_EMPTY(                                                                                                    \
        (fmt_func(cgs_writer_ptr(writer), cgs__zstrv_1(fmt), 0, NULL, NULL)),                                         \
        __VA_ARGS__                                                                                                   \
    )

#define cgs_appendf(writer_dst, fmt, ...) \
cgs__fmt_helper(cgs__append_fmt, cgs_writer_ptr(writer_dst), fmt, __VA_ARGS__)

#define cgs_appendfln(writer_dst, fmt, ...) \
cgs__fmt_helper(cgs__appendln_fmt_, cgs_writer_ptr(writer_dst), fmt, __VA_ARGS__)

#define cgs_fmt(mutstr_dst, fmt, ...) \
cgs__fmt_helper(cgs__append_fmt, cgs_writer_ptr(cgs__clear_and_return(cgs_mutstr_ref(mutstr_dst))), fmt, __VA_ARGS__)

#define cgs_fprintf(f, fmt, ...) \
cgs_appendf(_Generic(f, FILE*:f), fmt, __VA_ARGS__)

#define cgs_fprintfln(f, fmt, ...) \
cgs_appendfln(_Generic(f, FILE*:f), fmt, __VA_ARGS__)

#define cgs_printf(fmt, ...) \
cgs_fprintf(stdout, fmt, __VA_ARGS__)

#define cgs_printfln(fmt, ...) \
cgs_fprintfln(stdout, fmt, __VA_ARGS__)

#define cgs_sprintf(mutstr_dst, fmt, ...) \
cgs_fmt(mutstr_dst, fmt, __VA_ARGS__)

#define cgs_sprintfln(mutstr_dst, fmt, ...) \
cgs__fmt_helper(cgs__appendln_fmt_, cgs_writer_ptr(cgs__clear_and_return(cgs_mutstr_ref(mutstr_dst))), fmt, __VA_ARGS__)

#define cgs_asprintf(allocator_or_fmt, ...)                                                                                                               \
cgs__fmt_helper(                                                                                                                                          \
    _Generic(allocator_or_fmt, CGS_Allocator*: cgs__asprintf_with_allocator, default: cgs__asprintf),                                                     \
    cgs_writer_ptr(cgs__local_ref(                                                                                                                        \
        cgs_dstr_init(0, _Generic(allocator_or_fmt, CGS_Allocator*: cgs__coerce((allocator_or_fmt), CGS_Allocator*), default: cgs_get_default_allocator())) \
    )),                                                                                                                                                   \
    _Generic(allocator_or_fmt, CGS_Allocator*: (CGS__asprintf_FMT_ARG(allocator_or_fmt, __VA_ARGS__)), default: cgs__coerce_cstr(allocator_or_fmt)),      \
    __VA_ARGS__                                                                                                                                           \
)

// if allocator:
//  if __VA_ARGS__ empty: error
//  if __VA_ARGS__ not empty: use ARG1 as fmt
#define CGS__asprintf_FMT_ARG(allocator, ...) \
__VA_OPT__(CGS__ARG1(__VA_ARGS__)) \
CGS__IF_EMPTY( \
    (cgs__static_assertx(_Generic(allocator, CGS_Allocator*: 0, default: 1), "Missing `const char *fmt` argument"), \
    cgs__coerce_cstr(allocator)), \
    __VA_ARGS__ \
)

typedef char               cgs__c;
typedef signed char        cgs__sc;
typedef unsigned char      cgs__uc;
typedef short              cgs__s;
typedef unsigned short     cgs__us;
typedef int                cgs__i;
typedef unsigned int       cgs__ui;
typedef long               cgs__l;
typedef unsigned long      cgs__ul;
typedef long long          cgs__ll;
typedef unsigned long long cgs__ull;

#define CGS__MCALL(macro, arglist) macro arglist

#define CGS__INTEGER_TYPES(CGS__X, extra, ...) \
CGS__X(cgs__c , extra) \
CGS__X(cgs__sc, extra) \
CGS__X(cgs__uc, extra) \
CGS__X(cgs__s , extra) \
CGS__X(cgs__us, extra) \
CGS__X(cgs__i , extra) \
CGS__X(cgs__ui, extra) \
CGS__X(cgs__l , extra) \
CGS__X(cgs__ul, extra) \
CGS__X(cgs__ll, extra) \
CGS__MCALL(CGS__VA_OR(CGS__X, __VA_ARGS__), (cgs__ull, extra))

#define CGS__FLOATING_TYPES(CGS__X, extra, last_call) \
CGS__X(float, extra) \
last_call(double, extra)

#define CGS__X(ty, extra) \
typedef struct CGS__Integer_d_Fmt_##ty \
{ \
    ty obj; \
} CGS__Integer_d_Fmt_##ty; \
typedef struct CGS__Integer_x_Fmt_##ty \
{ \
    ty obj; \
} CGS__Integer_x_Fmt_##ty; \
typedef struct CGS__Integer_o_Fmt_##ty \
{ \
    ty obj; \
} CGS__Integer_o_Fmt_##ty; \
typedef struct CGS__Integer_b_Fmt_##ty \
{ \
    ty obj; \
} CGS__Integer_b_Fmt_##ty; \
typedef struct CGS__Integer_X_Fmt_##ty \
{ \
    ty obj; \
} CGS__Integer_X_Fmt_##ty;

CGS__INTEGER_TYPES(CGS__X, ignore)

#undef CGS__X

#define CGS__X(ty, extra) \
typedef struct CGS__Floating_f_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_f_Fmt_##ty; \
typedef struct CGS__Floating_g_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_g_Fmt_##ty; \
typedef struct CGS__Floating_e_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_e_Fmt_##ty; \
typedef struct CGS__Floating_a_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_a_Fmt_##ty; \
typedef struct CGS__Floating_F_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_F_Fmt_##ty; \
typedef struct CGS__Floating_G_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_G_Fmt_##ty; \
typedef struct CGS__Floating_E_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_E_Fmt_##ty; \
typedef struct CGS__Floating_A_Fmt_##ty \
{ \
    ty obj; \
    int precision; \
} CGS__Floating_A_Fmt_##ty;

CGS__FLOATING_TYPES(CGS__X, ignore, CGS__X)

#undef CGS__X

#define CGS__X_IS_TY(ty, extra) \
ty: 1,

#define CGS__IS_FLOATING(obj) \
_Generic(obj, \
CGS__FLOATING_TYPES(CGS__X_IS_TY, ignore, CGS__X_IS_TY) \
default: 0)

#define CGS__IS_INTEGER(obj) \
_Generic(obj, \
CGS__INTEGER_TYPES(CGS__X_IS_TY, ignore) \
default: 0)

#define CGS__INTEGER_FMT_GENERIC_ASSOCIATIONS(ty, extra) \
ty: \
_Generic((char(*)[CGS__ARG2 extra]){}, \
char(*)['d']: (CGS__Integer_d_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['x']: (CGS__Integer_x_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['o']: (CGS__Integer_o_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['b']: (CGS__Integer_b_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['X']: (CGS__Integer_X_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
default: 0),

#define CGS__3_VA_OR(otherwise, a,b, ...) \
CGS__VA_OR(otherwise, __VA_ARGS__)

#define CGS__FLOATING_FMT_LAST_GENERIC_ASSOC(ty, extra) \
ty: \
_Generic((char(*)[CGS__ARG2 extra]){}, \
char(*)['f']: (CGS__Floating_f_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, ( 6, CGS__EXPAND1 extra))}, \
char(*)['g']: (CGS__Floating_g_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, ( 6, CGS__EXPAND1 extra))}, \
char(*)['e']: (CGS__Floating_e_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, ( 6, CGS__EXPAND1 extra))}, \
char(*)['a']: (CGS__Floating_a_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, (-1, CGS__EXPAND1 extra))}, \
char(*)['F']: (CGS__Floating_F_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, ( 6, CGS__EXPAND1 extra))}, \
char(*)['G']: (CGS__Floating_G_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, ( 6, CGS__EXPAND1 extra))}, \
char(*)['E']: (CGS__Floating_E_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, ( 6, CGS__EXPAND1 extra))}, \
char(*)['A']: (CGS__Floating_A_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty), CGS__MCALL(CGS__3_VA_OR, (-1, CGS__EXPAND1 extra))}, \
default: 0)

#define CGS__FLOATING_FMT_GENERIC_ASSOC(ty, extra) \
CGS__FLOATING_FMT_LAST_GENERIC_ASSOC(ty, extra),

// @ API: cgs_nfmt
// @ Synopsis:
//  1. cgs_nfmt_t(T, fmt_char) cgs_nfmt(T num, constexpr char fmt_char);
//  2. cgs_nfmt_t(F, fmt_char) cgs_nfmt(F num, constexpr char fmt_char, int precision);
// @ Description:
//  1. Wraps `num` so that its tostr formats it according to `fmt_char`. For integers, `fmt_char`
//  is one of 'd', 'x', 'X', 'o' or 'b'. For float and double, it is one of 'f', 'F', 'e', 'E',
//  'g', 'G', 'a' or 'A'.
//  2. Same as (1), but only for float and double, using `precision`.
// @ Return:
//  An object holding the number and, for float and double, the precision. The conversion
//  character is part of its type. It can be passed wherever a type with a tostr is accepted.
#define cgs_nfmt(x, fmt_chr, ...) \
( \
    cgs__static_assertx( (CGS__IS_FLOATING(x) && (fmt_chr == 'f' || fmt_chr == 'g' || fmt_chr == 'e' || fmt_chr == 'a' || fmt_chr == 'F' || fmt_chr == 'G' || fmt_chr == 'E' || fmt_chr == 'A')  ) || (CGS__IS_INTEGER(x) && (fmt_chr == 'd' || fmt_chr == 'x' || fmt_chr == 'o' || fmt_chr == 'b' || fmt_chr == 'X')), "Incorrect formatting char for the type"), \
    cgs__static_assertx((CGS__IS_FLOATING(x) || (1 __VA_OPT__(-1))), "nfmt Integers dont take a third parameter"), \
    _Generic((x), \
        CGS__INTEGER_TYPES(CGS__INTEGER_FMT_GENERIC_ASSOCIATIONS, (x, fmt_chr)) \
        CGS__FLOATING_TYPES(CGS__FLOATING_FMT_GENERIC_ASSOC, (x, fmt_chr __VA_OPT__(,) __VA_ARGS__), CGS__FLOATING_FMT_LAST_GENERIC_ASSOC) \
    ) \
)

// @ Type: cgs_nfmt_t(T, fmt_char)
// @ Description:
//  Refers to the type returned by cgs_nfmt for a number of type T and the conversion character
//  `fmt_char`. The conversion character is part of the type, so `fmt_char` must be a
//  compile-time constant.
#define cgs_nfmt_t(ty, fmt_chr) \
typeof(cgs_nfmt((ty)0, fmt_chr))

// @ API: cgs_arrfmt
// @ Synopsis:
//  1. CGS_ArrayFmt cgs_arrfmt(T *array, unsigned int nb);
//  2. CGS_ArrayFmt cgs_arrfmt(T *array, unsigned int nb, anystr_t open, anystr_t close, anystr_t separator, anystr_t trailing_separator = "");
// @ Description:
//  1. Wraps the first `nb` elements of `array` so that its tostr formats them using the tostr
//     of T. The output is enclosed in `"{"` and `"}"`, with `", "` between elements.
//  2. Same as (1), but uses `open`, `close` and `separator`. `trailing_separator` is written
//     after the last element, before `close`.
// @ Return:
//  A CGS_ArrayFmt. Neither the elements nor the strings are copied, so it is valid only as long
//  as they are. It can be passed wherever a type with a tostr is accepted.
#define cgs_arrfmt(array, nb, ...) \
CGS__IF_EMPTY(cgs__arrfmt_, __VA_ARGS__) \
__VA_OPT__(cgs__arrfmt_2) \
(array, nb __VA_OPT__(,) __VA_ARGS__)

#define cgs__arrfmt_(array_, nb_) \
((CGS_ArrayFmt){ \
    .array = (array_), \
    .nb = (nb_), \
    .elm_size = sizeof((array_)[0]), \
    .elm_tostr = cgs__get_tostr_p_func(typeof((array_)[0])), \
    .open = cgs__strv_1("{"), \
    .close = cgs__strv_1("}"), \
    .separator = cgs__strv_1(", "), \
    .trailing_separator = cgs__strv_1("") \
})

#define cgs__arrfmt_2(array_, nb_, open_, close_, seperator_, ...) \
((CGS_ArrayFmt){ \
    .array = (array_), \
    .nb = (nb_), \
    .elm_size = sizeof((array_)[0]), \
    .elm_tostr = cgs__get_tostr_p_func(typeof((array_)[0])), \
    .open = cgs__strv_1(open_), \
    .close = cgs__strv_1(close_), \
    .separator = cgs__strv_1(seperator_), \
    .trailing_separator = cgs__strv_1(CGS__VA_OR("", __VA_ARGS__)) \
})

// @ API: cgs_alignfmt
// @ Synopsis:
//  CGS__AlignFmt cgs_alignfmt(T obj, align_mode, unsigned int width, char fill_char = ' ');
// @ Description:
//  Wraps `obj` so that its tostr formats it using the tostr of T, aligned within a field of
//  `width` characters and padded with `fill_char`. `align_mode` must be one of: LEFT, RIGHT or
//  CENTER.
// @ Return:
//  An object with a registered tostr. It holds a pointer to a local copy of `obj`, so it is
//  valid only until the end of the current scope.
#define cgs_alignfmt(obj_, align_mode_, width_, ...) \
((CGS__AlignFmt){ \
    .obj = cgs__as_ptr(obj_), \
    .tostr_p = cgs__get_tostr_p_func(typeof(obj_)), \
    .align_mode = CGS__ALIGN_##align_mode_, \
    .width = width_, \
    .fill_char = CGS__VA_OR(' ', __VA_ARGS__) \
})

// @ API: cgs_repeatfmt
// @ Synopsis:
//  CGS__RepeatFmt cgs_repeatfmt(T obj, unsigned int n);
// @ Description:
//  Wraps `obj` so that its tostr formats it `n` times in a row using the tostr of T.
// @ Return:
//  An object with a registered tostr. It holds a pointer to a local copy of `obj`, so it is
//  valid only until the end of the current scope.
#define cgs_repeatfmt(obj_, n_) \
((CGS__RepeatFmt){ \
    .obj = cgs__as_ptr(obj_), \
    .tostr_p = cgs__get_tostr_p_func(typeof(obj_)), \
    .n = n_, \
})

#define CGS__INTEGER_TOSTR_GENERIC_ASSOC(ty, extra)        \
CGS__Integer_d_Fmt_##ty : cgs__Integer_d_Fmt_##ty##_tostr, \
CGS__Integer_x_Fmt_##ty : cgs__Integer_x_Fmt_##ty##_tostr, \
CGS__Integer_o_Fmt_##ty : cgs__Integer_o_Fmt_##ty##_tostr, \
CGS__Integer_b_Fmt_##ty : cgs__Integer_b_Fmt_##ty##_tostr, \
CGS__Integer_X_Fmt_##ty : cgs__Integer_X_Fmt_##ty##_tostr, \

#define CGS__FLOATING_TOSTR_LAST_GENERIC_ASSOC(ty, extra)    \
CGS__Floating_f_Fmt_##ty : cgs__Floating_f_Fmt_##ty##_tostr, \
CGS__Floating_g_Fmt_##ty : cgs__Floating_g_Fmt_##ty##_tostr, \
CGS__Floating_e_Fmt_##ty : cgs__Floating_e_Fmt_##ty##_tostr, \
CGS__Floating_a_Fmt_##ty : cgs__Floating_a_Fmt_##ty##_tostr, \
CGS__Floating_F_Fmt_##ty : cgs__Floating_F_Fmt_##ty##_tostr, \
CGS__Floating_G_Fmt_##ty : cgs__Floating_G_Fmt_##ty##_tostr, \
CGS__Floating_E_Fmt_##ty : cgs__Floating_E_Fmt_##ty##_tostr, \
CGS__Floating_A_Fmt_##ty : cgs__Floating_A_Fmt_##ty##_tostr

#define CGS__INTEGER_TOSTR_P_GENERIC_ASSOC(ty, extra)        \
CGS__Integer_d_Fmt_##ty : cgs__Integer_d_Fmt_##ty##_tostr_p, \
CGS__Integer_x_Fmt_##ty : cgs__Integer_x_Fmt_##ty##_tostr_p, \
CGS__Integer_o_Fmt_##ty : cgs__Integer_o_Fmt_##ty##_tostr_p, \
CGS__Integer_b_Fmt_##ty : cgs__Integer_b_Fmt_##ty##_tostr_p, \
CGS__Integer_X_Fmt_##ty : cgs__Integer_X_Fmt_##ty##_tostr_p,

#define CGS__FLOATING_TOSTR_P_LAST_GENERIC_ASSOC(ty, extra)    \
CGS__Floating_f_Fmt_##ty : cgs__Floating_f_Fmt_##ty##_tostr_p, \
CGS__Floating_g_Fmt_##ty : cgs__Floating_g_Fmt_##ty##_tostr_p, \
CGS__Floating_e_Fmt_##ty : cgs__Floating_e_Fmt_##ty##_tostr_p, \
CGS__Floating_a_Fmt_##ty : cgs__Floating_a_Fmt_##ty##_tostr_p, \
CGS__Floating_F_Fmt_##ty : cgs__Floating_F_Fmt_##ty##_tostr_p, \
CGS__Floating_G_Fmt_##ty : cgs__Floating_G_Fmt_##ty##_tostr_p, \
CGS__Floating_E_Fmt_##ty : cgs__Floating_E_Fmt_##ty##_tostr_p, \
CGS__Floating_A_Fmt_##ty : cgs__Floating_A_Fmt_##ty##_tostr_p

#define CGS__FLOATING_TOSTR_GENERIC_ASSOC(ty, extra) \
CGS__FLOATING_TOSTR_LAST_GENERIC_ASSOC(ty, extra),

#define CGS__FLOATING_TOSTR_P_GENERIC_ASSOC(ty, extra) \
CGS__FLOATING_TOSTR_P_LAST_GENERIC_ASSOC(ty, extra),

#define CGS__DEFAULT_TOSTR_GENERIC_ASSOCIATIONS              \
bool                      : cgs__bool_tostr,                 \
char*                     : cgs__cstr_tostr,                 \
unsigned char*            : cgs__ucstr_tostr,                \
char                      : cgs__char_tostr,                 \
signed char               : cgs__schar_tostr,                \
unsigned char             : cgs__uchar_tostr,                \
short                     : cgs__short_tostr,                \
unsigned short            : cgs__ushort_tostr,               \
int                       : cgs__int_tostr,                  \
unsigned int              : cgs__uint_tostr,                 \
long                      : cgs__long_tostr,                 \
unsigned long             : cgs__ulong_tostr,                \
long long                 : cgs__llong_tostr,                \
unsigned long long        : cgs__ullong_tostr,               \
float                     : cgs__float_tostr,                \
double                    : cgs__double_tostr,               \
CGS_DStr                  : cgs__dstr_tostr,                 \
CGS_DStr*                 : cgs__dstr_ptr_tostr,             \
CGS_StrView               : cgs__strv_tostr,                 \
CGS_ZStrView              : cgs__zstrv_tostr,                \
CGS_StrBuf                : cgs__strbuf_tostr,               \
CGS_StrBuf*               : cgs__strbuf_ptr_tostr,           \
CGS_MutStrRef             : cgs__mutstr_ref_tostr,           \
const char*               : cgs__cstr_tostr,                 \
const unsigned char*      : cgs__ucstr_tostr,                \
const CGS_DStr*           : cgs__dstr_ptr_tostr,             \
const CGS_StrBuf*         : cgs__strbuf_ptr_tostr,           \
CGS_Error                 : cgs__error_tostr,                \
CGS_ArrayFmt              : cgs__arrayfmt_tostr,             \
CGS__AlignFmt             : cgs__alignfmt_tostr,             \
CGS__RepeatFmt            : cgs__repeatfmt_tostr,            \
CGS__INTEGER_TYPES(CGS__INTEGER_TOSTR_GENERIC_ASSOC, ignore) \
CGS__FLOATING_TYPES(CGS__FLOATING_TOSTR_GENERIC_ASSOC, ignore, CGS__FLOATING_TOSTR_LAST_GENERIC_ASSOC)

#define CGS__DEFAULT_TOSTR_P_GENERIC_ASSOCIATIONS               \
bool                       : cgs__bool_tostr_p,                 \
char*                      : cgs__cstr_tostr_p,                 \
unsigned char*             : cgs__ucstr_tostr_p,                \
char                       : cgs__char_tostr_p,                 \
signed char                : cgs__schar_tostr_p,                \
unsigned char              : cgs__uchar_tostr_p,                \
short                      : cgs__short_tostr_p,                \
unsigned short             : cgs__ushort_tostr_p,               \
int                        : cgs__int_tostr_p,                  \
unsigned int               : cgs__uint_tostr_p,                 \
long                       : cgs__long_tostr_p,                 \
unsigned long              : cgs__ulong_tostr_p,                \
long long                  : cgs__llong_tostr_p,                \
unsigned long long         : cgs__ullong_tostr_p,               \
float                      : cgs__float_tostr_p,                \
double                     : cgs__double_tostr_p,               \
CGS_DStr                   : cgs__dstr_tostr_p,                 \
CGS_DStr*                  : cgs__dstr_ptr_tostr_p,             \
CGS_StrView                : cgs__strv_tostr_p,                 \
CGS_ZStrView               : cgs__zstrv_tostr_p,                \
CGS_StrBuf                 : cgs__strbuf_tostr_p,               \
CGS_StrBuf*                : cgs__strbuf_ptr_tostr_p,           \
CGS_MutStrRef              : cgs__mutstr_ref_tostr_p,           \
const char*                : cgs__cstr_tostr_p,                 \
const unsigned char*       : cgs__ucstr_tostr_p,                \
const CGS_DStr*            : cgs__dstr_ptr_tostr_p,             \
const CGS_StrBuf*          : cgs__strbuf_ptr_tostr_p,           \
CGS_Error                  : cgs__error_tostr_p,                \
CGS_ArrayFmt               : cgs__arrayfmt_tostr_p,             \
CGS__AlignFmt              : cgs__alignfmt_tostr_p,             \
CGS__RepeatFmt             : cgs__repeatfmt_tostr_p,            \
CGS__INTEGER_TYPES(CGS__INTEGER_TOSTR_P_GENERIC_ASSOC, ignore)  \
CGS__FLOATING_TYPES(CGS__FLOATING_TOSTR_P_GENERIC_ASSOC, ignore, CGS__FLOATING_TOSTR_P_LAST_GENERIC_ASSOC)

#define CGS__TOSTR_FUNCS_GENERIC_ASSOCIATIONS                      \
CGS__IF_DEF(CGS__TOSTR1) (cgs__tostr_type_1 : cgs__tostr_func_1,)  \
CGS__IF_DEF(CGS__TOSTR2) (cgs__tostr_type_2 : cgs__tostr_func_2,)  \
CGS__IF_DEF(CGS__TOSTR3) (cgs__tostr_type_3 : cgs__tostr_func_3,)  \
CGS__IF_DEF(CGS__TOSTR4) (cgs__tostr_type_4 : cgs__tostr_func_4,)  \
CGS__IF_DEF(CGS__TOSTR5) (cgs__tostr_type_5 : cgs__tostr_func_5,)  \
CGS__IF_DEF(CGS__TOSTR6) (cgs__tostr_type_6 : cgs__tostr_func_6,)  \
CGS__IF_DEF(CGS__TOSTR7) (cgs__tostr_type_7 : cgs__tostr_func_7,)  \
CGS__IF_DEF(CGS__TOSTR8) (cgs__tostr_type_8 : cgs__tostr_func_8,)  \
CGS__IF_DEF(CGS__TOSTR9) (cgs__tostr_type_9 : cgs__tostr_func_9,)  \
CGS__IF_DEF(CGS__TOSTR10)(cgs__tostr_type_10: cgs__tostr_func_10,) \
CGS__IF_DEF(CGS__TOSTR11)(cgs__tostr_type_11: cgs__tostr_func_11,) \
CGS__IF_DEF(CGS__TOSTR12)(cgs__tostr_type_12: cgs__tostr_func_12,) \
CGS__IF_DEF(CGS__TOSTR13)(cgs__tostr_type_13: cgs__tostr_func_13,) \
CGS__IF_DEF(CGS__TOSTR14)(cgs__tostr_type_14: cgs__tostr_func_14,) \
CGS__IF_DEF(CGS__TOSTR15)(cgs__tostr_type_15: cgs__tostr_func_15,) \
CGS__IF_DEF(CGS__TOSTR16)(cgs__tostr_type_16: cgs__tostr_func_16,) \
CGS__IF_DEF(CGS__TOSTR17)(cgs__tostr_type_17: cgs__tostr_func_17,) \
CGS__IF_DEF(CGS__TOSTR18)(cgs__tostr_type_18: cgs__tostr_func_18,) \
CGS__IF_DEF(CGS__TOSTR19)(cgs__tostr_type_19: cgs__tostr_func_19,) \
CGS__IF_DEF(CGS__TOSTR20)(cgs__tostr_type_20: cgs__tostr_func_20,) \
CGS__IF_DEF(CGS__TOSTR21)(cgs__tostr_type_21: cgs__tostr_func_21,) \
CGS__IF_DEF(CGS__TOSTR22)(cgs__tostr_type_22: cgs__tostr_func_22,) \
CGS__IF_DEF(CGS__TOSTR23)(cgs__tostr_type_23: cgs__tostr_func_23,) \
CGS__IF_DEF(CGS__TOSTR24)(cgs__tostr_type_24: cgs__tostr_func_24,) \
CGS__IF_DEF(CGS__TOSTR25)(cgs__tostr_type_25: cgs__tostr_func_25,) \
CGS__IF_DEF(CGS__TOSTR26)(cgs__tostr_type_26: cgs__tostr_func_26,) \
CGS__IF_DEF(CGS__TOSTR27)(cgs__tostr_type_27: cgs__tostr_func_27,) \
CGS__IF_DEF(CGS__TOSTR28)(cgs__tostr_type_28: cgs__tostr_func_28,) \
CGS__IF_DEF(CGS__TOSTR29)(cgs__tostr_type_29: cgs__tostr_func_29,) \
CGS__IF_DEF(CGS__TOSTR30)(cgs__tostr_type_30: cgs__tostr_func_30,) \
CGS__IF_DEF(CGS__TOSTR31)(cgs__tostr_type_31: cgs__tostr_func_31,) \
CGS__IF_DEF(CGS__TOSTR32)(cgs__tostr_type_32: cgs__tostr_func_32,) \
CGS__DEFAULT_TOSTR_GENERIC_ASSOCIATIONS

#define CGS__TOSTR_P_FUNCS_GENERIC_ASSOCIATIONS                      \
CGS__IF_DEF(CGS__TOSTR1) (cgs__tostr_type_1 : cgs__tostr_p_func_1,)  \
CGS__IF_DEF(CGS__TOSTR2) (cgs__tostr_type_2 : cgs__tostr_p_func_2,)  \
CGS__IF_DEF(CGS__TOSTR3) (cgs__tostr_type_3 : cgs__tostr_p_func_3,)  \
CGS__IF_DEF(CGS__TOSTR4) (cgs__tostr_type_4 : cgs__tostr_p_func_4,)  \
CGS__IF_DEF(CGS__TOSTR5) (cgs__tostr_type_5 : cgs__tostr_p_func_5,)  \
CGS__IF_DEF(CGS__TOSTR6) (cgs__tostr_type_6 : cgs__tostr_p_func_6,)  \
CGS__IF_DEF(CGS__TOSTR7) (cgs__tostr_type_7 : cgs__tostr_p_func_7,)  \
CGS__IF_DEF(CGS__TOSTR8) (cgs__tostr_type_8 : cgs__tostr_p_func_8,)  \
CGS__IF_DEF(CGS__TOSTR9) (cgs__tostr_type_9 : cgs__tostr_p_func_9,)  \
CGS__IF_DEF(CGS__TOSTR10)(cgs__tostr_type_10: cgs__tostr_p_func_10,) \
CGS__IF_DEF(CGS__TOSTR11)(cgs__tostr_type_11: cgs__tostr_p_func_11,) \
CGS__IF_DEF(CGS__TOSTR12)(cgs__tostr_type_12: cgs__tostr_p_func_12,) \
CGS__IF_DEF(CGS__TOSTR13)(cgs__tostr_type_13: cgs__tostr_p_func_13,) \
CGS__IF_DEF(CGS__TOSTR14)(cgs__tostr_type_14: cgs__tostr_p_func_14,) \
CGS__IF_DEF(CGS__TOSTR15)(cgs__tostr_type_15: cgs__tostr_p_func_15,) \
CGS__IF_DEF(CGS__TOSTR16)(cgs__tostr_type_16: cgs__tostr_p_func_16,) \
CGS__IF_DEF(CGS__TOSTR17)(cgs__tostr_type_17: cgs__tostr_p_func_17,) \
CGS__IF_DEF(CGS__TOSTR18)(cgs__tostr_type_18: cgs__tostr_p_func_18,) \
CGS__IF_DEF(CGS__TOSTR19)(cgs__tostr_type_19: cgs__tostr_p_func_19,) \
CGS__IF_DEF(CGS__TOSTR20)(cgs__tostr_type_20: cgs__tostr_p_func_20,) \
CGS__IF_DEF(CGS__TOSTR21)(cgs__tostr_type_21: cgs__tostr_p_func_21,) \
CGS__IF_DEF(CGS__TOSTR22)(cgs__tostr_type_22: cgs__tostr_p_func_22,) \
CGS__IF_DEF(CGS__TOSTR23)(cgs__tostr_type_23: cgs__tostr_p_func_23,) \
CGS__IF_DEF(CGS__TOSTR24)(cgs__tostr_type_24: cgs__tostr_p_func_24,) \
CGS__IF_DEF(CGS__TOSTR25)(cgs__tostr_type_25: cgs__tostr_p_func_25,) \
CGS__IF_DEF(CGS__TOSTR26)(cgs__tostr_type_26: cgs__tostr_p_func_26,) \
CGS__IF_DEF(CGS__TOSTR27)(cgs__tostr_type_27: cgs__tostr_p_func_27,) \
CGS__IF_DEF(CGS__TOSTR28)(cgs__tostr_type_28: cgs__tostr_p_func_28,) \
CGS__IF_DEF(CGS__TOSTR29)(cgs__tostr_type_29: cgs__tostr_p_func_29,) \
CGS__IF_DEF(CGS__TOSTR30)(cgs__tostr_type_30: cgs__tostr_p_func_30,) \
CGS__IF_DEF(CGS__TOSTR31)(cgs__tostr_type_31: cgs__tostr_p_func_31,) \
CGS__IF_DEF(CGS__TOSTR32)(cgs__tostr_type_32: cgs__tostr_p_func_32,) \
CGS__DEFAULT_TOSTR_P_GENERIC_ASSOCIATIONS

struct cgs__fail_type { int dummy; };
typedef void(*cgs__tostr_fail)(struct cgs__fail_type*);

#define cgs__get_tostr_func(ty) \
_Generic((ty){}, \
    CGS__TOSTR_FUNCS_GENERIC_ASSOCIATIONS \
)

#define cgs__get_tostr_func_with_default(ty) \
_Generic((ty){}, \
    CGS__TOSTR_FUNCS_GENERIC_ASSOCIATIONS, \
    default: (cgs__tostr_fail){} \
)

#define cgs__get_tostr_p_func(ty) \
_Generic((ty){}, \
    CGS__TOSTR_P_FUNCS_GENERIC_ASSOCIATIONS \
)

// @ API: cgs_tostr
// @ Synopsis:
//  CGS_Error cgs_tostr(mutstr_t dst, T src);
// @ Description:
//  Clears `dst`, then invokes the tostr registered for the type of `src`, appending to `dst`.
// @ Return:
//  The CGS_Error returned by the tostr of `src`.
#define cgs_tostr(dst, src) \
cgs__get_tostr_func(typeof(src))(cgs_writer_ptr(cgs__clear_and_return(cgs_mutstr_ref(dst))), (src), (CGS_StrView){})

// @ API: cgs_append_tostr
// @ Synopsis:
//  CGS_Error cgs_append_tostr(writer_t dst, T src);
// @ Description:
//  Invokes the tostr registered for the type of `src`, appending to `dst`.
// @ Return:
//  The CGS_Error returned by the tostr of `src`.
#define cgs_append_tostr(dst, src) \
cgs__get_tostr_func(typeof(src))(cgs_writer_ptr(dst), (src), (CGS_StrView){})

// @ API: cgs_appendln_tostr
// @ Synopsis:
//  CGS_Error cgs_appendln_tostr(writer_t dst, T src);
// @ Description:
//  Invokes the tostr registered for the type of `src`, appending to `dst`, then appends '\n'.
// @ Return:
//  The CGS_Error returned by the tostr of `src`.
#define cgs_appendln_tostr(dst, src) \
cgs__invoke_appendln_tostr(cgs_writer_ptr(dst), cgs__as_ptr(src), cgs__get_tostr_p_func(typeof(src)))

// @ API: cgs_has_tostr
// @ Synopsis:
//  bool cgs_has_tostr(typename T);
// @ Description:
//  Checks whether a tostr is registered for the type T.
// @ Return:
//  true if T has a registered tostr, otherwise false.
#define cgs_has_tostr(ty) \
(!cgs__has_type(cgs__get_tostr_func_with_default(typeof(ty)), cgs__tostr_fail))

#define cgs_tostr_p(dst, srcp) \
cgs__get_tostr_p_func(typeof(*(srcp)))(cgs_writer_ptr(dst), (srcp), (CGS_StrView){})

// @ API: cgs_tostr_len
// @ Synopsis:
//  unsigned int cgs_tostr_len(T src);
// @ Description:
//  Invokes the tostr registered for the type of `src` to measure its output, without writing
//  it anywhere.
// @ Return:
//  The length that would have been written.
#define cgs_tostr_len(src) \
cgs__invoke_tostr_len((CGS_Error(*)(CGS_Writer*,const void*, CGS_StrView)) cgs__get_tostr_p_func(typeof(src)), &(typeof(src)[]){src}[0])

#define cgs_tostr_p_len(srcp) \
cgs__invoke_tostr_len((CGS_Error(*)(CGS_Writer*,const void*, CGS_StrView)) cgs__get_tostr_p_func(typeof(*(srcp))), (srcp))

#define CGS__DECL_TOSTR_FUNC(n) \
typedef typeof(CGS__MCALL(CGS__ARG1, ADD_TOSTR)) cgs__tostr_type_##n; \
static inline CGS_Error cgs__tostr_func_##n (CGS_Writer *dst, cgs__tostr_type_##n obj, CGS_StrView fmt_arg) \
{ \
    _Static_assert(cgs__has_type(CGS__MCALL(CGS__ARG2, ADD_TOSTR), typeof(CGS_Error(*)(CGS_Writer*, cgs__tostr_type_##n, CGS_StrView))), "tostr functions must have signature `CGS_Error(CGS_Writer *dst, T src, CGS_StrView fmt_arg)`"); \
    return CGS__MCALL(CGS__ARG2, ADD_TOSTR) (dst, obj, fmt_arg); \
} \
static inline CGS_Error cgs__tostr_p_func_##n (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg) \
{ \
    return cgs__tostr_func_##n(dst, * (cgs__tostr_type_##n*) obj, fmt_arg); \
}

CGS_API CGS_StrView cgs__strv_cstr1(const char *str);
CGS_API CGS_StrView cgs__strv_ucstr1(const unsigned char *str);
CGS_API CGS_StrView cgs__strv_dstr1(CGS_DStr str);
CGS_API CGS_StrView cgs__strv_dstr_ptr1(const CGS_DStr *str);
CGS_API CGS_StrView cgs__strv_strv1(CGS_StrView str);
CGS_API CGS_StrView cgs__strv_zstrv1(CGS_ZStrView str);
CGS_API CGS_StrView cgs__strv_strbuf1(CGS_StrBuf str);
CGS_API CGS_StrView cgs__strv_strbuf_ptr1(const CGS_StrBuf *str);
CGS_API CGS_StrView cgs__strv_mutstr_ref1(CGS_MutStrRef str);

CGS_API CGS_StrView cgs__strv_cstr2(const char *str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_ucstr2(const unsigned char *str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_dstr2(CGS_DStr str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_dstr_ptr2(const CGS_DStr *str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_strv2(CGS_StrView str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_zstrv2(CGS_ZStrView str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_strbuf2(CGS_StrBuf str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_strbuf_ptr2(const CGS_StrBuf *str, unsigned int begin);
CGS_API CGS_StrView cgs__strv_mutstr_ref2(CGS_MutStrRef str, unsigned int begin);

CGS_API CGS_StrView cgs__strv_cstr3(const char *str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_ucstr3(const unsigned char *str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_dstr3(CGS_DStr str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_dstr_ptr3(const CGS_DStr *str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_strv3(CGS_StrView str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_zstrv3(CGS_ZStrView str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_strbuf3(CGS_StrBuf str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_strbuf_ptr3(const CGS_StrBuf *str, unsigned int begin, unsigned int end);
CGS_API CGS_StrView cgs__strv_mutstr_ref3(CGS_MutStrRef str, unsigned int begin, unsigned int end);

CGS_API CGS_ZStrView cgs__zstrv_cstr1(const char *str);
CGS_API CGS_ZStrView cgs__zstrv_ucstr1(const unsigned char *str);
CGS_API CGS_ZStrView cgs__zstrv_dstr1(CGS_DStr str);
CGS_API CGS_ZStrView cgs__zstrv_dstr_ptr1(const CGS_DStr *str);
CGS_API CGS_ZStrView cgs__zstrv_strv1(CGS_ZStrView str);
CGS_API CGS_ZStrView cgs__zstrv_strbuf1(CGS_StrBuf str);
CGS_API CGS_ZStrView cgs__zstrv_strbuf_ptr1(const CGS_StrBuf *str);
CGS_API CGS_ZStrView cgs__zstrv_mutstr_ref1(CGS_MutStrRef str);

CGS_API CGS_ZStrView cgs__zstrv_cstr2(const char *str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_ucstr2(const unsigned char *str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_dstr2(CGS_DStr str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_dstr_ptr2(const CGS_DStr *str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_strv2(CGS_ZStrView str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_strbuf2(CGS_StrBuf str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_strbuf_ptr2(const CGS_StrBuf *str, unsigned int begin);
CGS_API CGS_ZStrView cgs__zstrv_mutstr_ref2(CGS_MutStrRef str, unsigned int begin);

CGS_API CGS_StrBuf cgs__strbuf_from_cstr_cap(const char *ptr, unsigned int cap);
CGS_API CGS_StrBuf cgs__strbuf_from_cstr(const char *ptr);
CGS_API CGS_StrBuf cgs__strbuf_from_buf(CGS_Buffer buf);

CGS_API CGS_Buffer cgs__buf_from_cstr(const char *str);
CGS_API CGS_Buffer cgs__buf_from_ucstr(const unsigned char *str);
CGS_API CGS_Buffer cgs__buf_from_carr(const char *str, size_t cap);
CGS_API CGS_Buffer cgs__buf_from_ucarr(const unsigned char *str, size_t cap);

CGS_API CGS_MutStrRef cgs__cstr_as_mutstr_ref(const char *str);
CGS_API CGS_MutStrRef cgs__ucstr_as_mutstr_ref(const unsigned char *str);
CGS_API CGS_MutStrRef cgs__buf_as_mutstr_ref(CGS_Buffer str);
CGS_API CGS_MutStrRef cgs__dstr_ptr_as_mutstr_ref(const CGS_DStr *str);
CGS_API CGS_MutStrRef cgs__strbuf_ptr_as_mutstr_ref(const CGS_StrBuf *str);
CGS_API CGS_MutStrRef cgs__mutstr_ref_as_mutstr_ref(CGS_MutStrRef str);

CGS_API CGS__FixedMutStrRef cgs__buf_as_fmutstr_ref(CGS_Buffer buf, unsigned int *len_ptr);
CGS_API CGS__FixedMutStrRef cgs__buf_as_fmutstr_ref_zero_len(CGS_Buffer buf, unsigned int *len_ptr);
CGS_API CGS__FixedMutStrRef cgs__strbuf_ptr_as_fmutstr_ref(CGS_StrBuf *strbuf);
CGS_API CGS__FixedMutStrRef cgs__mutstr_ref_as_fmutstr_ref2(CGS_MutStrRef mutstr_ref, unsigned int *len_ptr);
CGS_API CGS__FixedMutStrRef cgs__mutstr_ref_as_fmutstr_ref_zero_len(CGS_MutStrRef mutstr_ref, unsigned int *len_ptr);
CGS_API CGS__FixedMutStrRef cgs__dstr_ptr_as_fmutstr_ref(CGS_DStr *dstr);

CGS_API CGS_MutStrRef cgs__make_appender_mutstr_ref(CGS_MutStrRef owner, CGS_AppenderState *state);
CGS_API CGS_Error cgs__mutstr_ref_commit_appender(CGS_MutStrRef owner, CGS_MutStrRef appender);

CGS_API char *cgs__cstr_as_cstr(const char *str);
CGS_API char *cgs__ucstr_as_cstr(const unsigned char *str);
CGS_API char *cgs__dstr_as_cstr(CGS_DStr str);
CGS_API char *cgs__dstr_ptr_as_cstr(const CGS_DStr *str);
CGS_API char *cgs__strv_as_cstr(CGS_StrView str);
CGS_API char *cgs__strbuf_as_cstr(CGS_StrBuf str);
CGS_API char *cgs__strbuf_ptr_as_cstr(const CGS_StrBuf *str);
CGS_API char *cgs__mutstr_ref_as_cstr(CGS_MutStrRef str);

CGS_API unsigned int cgs__strv_cap(CGS_StrView sv);
CGS_API unsigned int cgs__dstr_cap(CGS_DStr str);
CGS_API unsigned int cgs__dstr_ptr_cap(const CGS_DStr *str);
CGS_API unsigned int cgs__strbuf_cap(CGS_StrBuf str);
CGS_API unsigned int cgs__strbuf_ptr_cap(const CGS_StrBuf *str);
CGS_API unsigned int cgs__mutstr_ref_cap(CGS_MutStrRef str);
CGS_API unsigned int cgs__mutstr_ref_len(CGS_MutStrRef str);

CGS__NODISCARD("discarding a new DStr may cause a memory leak")
CGS_API CGS_DStr  cgs__dstr_init(unsigned int cap, CGS_Allocator *allocator);
CGS__NODISCARD("discarding a new DStr may cause a memory leak")
CGS_API CGS_DStr  cgs__dstr_init_from(CGS_StrView from, CGS_Allocator *allocator);
CGS_API void      cgs__dstr_deinit(CGS_DStr *dstr);
CGS_API CGS_Error cgs__dstr_append(CGS_DStr *dstr, CGS_StrView src);
CGS_API CGS_Error cgs__dstr_prepend_strv(CGS_DStr *dstr, CGS_StrView src);
CGS_API CGS_Error cgs__dstr_insert(CGS_DStr *dstr, CGS_StrView src, unsigned int idx);
CGS_API CGS_Error cgs__dstr_fread_until(CGS_DStr *dstr, FILE *stream, int delim);
CGS_API CGS_Error cgs__dstr_append_fread_until(CGS_DStr *dstr, FILE *stream, int delim);
CGS_API CGS_Error cgs__dstr_shrink_to_fit(CGS_DStr *dstr);
CGS_API CGS_Error cgs__dstr_ensure_cap(CGS_DStr *dstr, unsigned int at_least);

CGS_API CGS_Error cgs__strv_arr_join(CGS_MutStrRef dst, CGS_StrViewArray strs, CGS_StrView delim);

CGS_API CGS_Result(CGS_StrView) cgs__next_token(CGS_StrView *base, CGS_StrView delim_set);
CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_StrView             cgs__skip(CGS_StrView src, char delim);
CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_StrView             cgs__skip_any(CGS_StrView src, CGS_StrView delim_set);
CGS_API void                    cgs__skip_walk(CGS_StrView *src, char delim);
CGS_API void                    cgs__skip_any_walk(CGS_StrView *src, CGS_StrView delim_set);
CGS_API CGS_Result(unsigned)    cgs__starts_with_tokens(CGS_StrView src, CGS_StrView delim_set, CGS_StrViewArray tokens);
CGS_API CGS_Result(CGS_StrView) cgs__find_tokens(CGS_StrView src, CGS_StrView delim_set, CGS_StrViewArray tokens);
CGS_API void                    cgs__advance(CGS_StrView *v, unsigned int by);

CGS_API CGS_Error            cgs__mutstr_ref_putc(CGS_MutStrRef dst, char c);
CGS_API CGS_Error            cgs__mutstr_ref_copy(CGS_MutStrRef dst, CGS_StrView src);
CGS_API CGS_Error            cgs__mutstr_ref_append(CGS_MutStrRef dst, CGS_StrView src);
CGS_API CGS_Error            cgs__mutstr_ref_delete_range(CGS_MutStrRef str, unsigned int begin, unsigned int end);
CGS_API CGS_Error            cgs__mutstr_ref_insert(CGS_MutStrRef dst, CGS_StrView src, unsigned int idx);
CGS_API CGS_Result(unsigned) cgs__mutstr_ref_replace(CGS_MutStrRef str, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__mutstr_ref_replace_first(CGS_MutStrRef str, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__mutstr_ref_replace_range(CGS_MutStrRef str, unsigned int begin, unsigned int end, CGS_StrView replacement);
CGS_API CGS_Error            cgs__mutstr_ref_clear(CGS_MutStrRef str);

CGS_API CGS_Error            cgs__fmutstr_ref_putc(CGS__FixedMutStrRef dst, char c);
CGS_API CGS_Error            cgs__fmutstr_ref_copy(CGS__FixedMutStrRef dst, CGS_StrView src);
CGS_API CGS_Error            cgs__fmutstr_ref_append(CGS__FixedMutStrRef dst, CGS_StrView src);
CGS_API CGS_Error            cgs__fmutstr_ref_delete_range(CGS__FixedMutStrRef str, unsigned int begin, unsigned int end);
CGS_API CGS_Error            cgs__fmutstr_ref_insert(CGS__FixedMutStrRef dst, CGS_StrView src, unsigned int idx);
CGS_API CGS_Result(unsigned) cgs__fmutstr_ref_replace(CGS__FixedMutStrRef str, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__fmutstr_ref_replace_first(CGS__FixedMutStrRef str, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__fmutstr_ref_replace_range(CGS__FixedMutStrRef str, unsigned int begin, unsigned int end, CGS_StrView replacement);
CGS_API CGS_Error            cgs__fmutstr_ref_clear(CGS__FixedMutStrRef str);
CGS_API CGS_Error            cgs__strv_arr_join_into_fmutstr_ref(CGS__FixedMutStrRef dst, CGS_StrViewArray strs, CGS_StrView delim);

CGS_API CGS_Error            cgs__dstr_putc(CGS_DStr *dst, char c);
CGS_API CGS_Error            cgs__dstr_copy(CGS_DStr *dstr, CGS_StrView src);
CGS_API CGS_Result(unsigned) cgs__dstr_replace(CGS_DStr *dstr, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__dstr_replace_first(CGS_DStr *dstr, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__dstr_replace_range(CGS_DStr *dstr, unsigned int begin, unsigned int end, CGS_StrView replacement);
CGS_API CGS_Error            cgs__strv_arr_join_into_dstr(CGS_DStr *dstr, CGS_StrViewArray strs, CGS_StrView delim);

CGS__NODISCARD("str_split returns a heap allocated array")
CGS_API CGS_StrViewArray      cgs__strv_split(CGS_StrView str, CGS_StrView delim, CGS_Allocator* allocator);
CGS_API CGS_Error             cgs__strv_split_iter(CGS_StrView str, CGS_StrView delim, bool(*cb)(CGS_StrView found, void *ctx), void *ctx);
CGS_API CGS__SplitForeachIter cgs__split_foreach_begin(CGS_StrView *base, CGS_StrView *view, CGS_StrView delim);
CGS_API void                  cgs__split_foreach_next(CGS__SplitForeachIter *iter);

CGS_API CGS_StrViewArray cgs__strv_arr_from(const CGS_StrView *carr, unsigned int nb);

CGS_API bool                 cgs__strv_equal(CGS_StrView str1, CGS_StrView str2);
CGS_API CGS_Result(unsigned) cgs__find(CGS_StrView hay, CGS_StrView needle);
CGS_API unsigned int         cgs__count(CGS_StrView hay, CGS_StrView needle);
CGS_API CGS_StrView          cgs__trim_view(CGS_StrView str);
CGS_API CGS_Error            cgs__trim(CGS__FixedMutStrRef str);
CGS_API CGS_StrView          cgs__strv_cspn(CGS_StrView src, CGS_StrView charset);
CGS_API CGS_StrView          cgs__strv_spn(CGS_StrView src, CGS_StrView charset);
CGS_API bool                 cgs__strv_starts_with(CGS_StrView hay, CGS_StrView needle);
CGS_API bool                 cgs__strv_ends_with(CGS_StrView hay, CGS_StrView needle);

CGS_API CGS_Error cgs__map_chars(CGS__FixedMutStrRef str, bool(*map)(char *c,void *arg), void *arg);
CGS_API void      cgs__chars_tolower(CGS__FixedMutStrRef str);
CGS_API void      cgs__chars_toupper(CGS__FixedMutStrRef str);

CGS_API CGS_Error cgs__mutstr_ref_fread_until(CGS_MutStrRef dst, FILE *stream, int delim);
CGS_API CGS_Error cgs__mutstr_ref_append_fread_until(CGS_MutStrRef dst, FILE *stream, int delim);

CGS_API CGS_Error cgs__fmutstr_ref_fread_until(CGS__FixedMutStrRef dst, FILE *stream, int delim);
CGS_API CGS_Error cgs__fmutstr_ref_append_fread_until(CGS__FixedMutStrRef dst, FILE *stream, int delim);

CGS_API unsigned int cgs__fprint_strv(FILE *stream, CGS_StrView str);
CGS_API unsigned int cgs__fprintln_strv(FILE *stream, CGS_StrView str);

CGS_API CGS_Error cgs__append_fmt(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));
CGS_API CGS_Error cgs__appendln_fmt_(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));
CGS_API CGS_DStr cgs__asprintf(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));
CGS_API CGS_DStr cgs__asprintf_with_allocator(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));

CGS_API CGS_MutStrRefWriter cgs__mutstr_ref_to_writer(CGS_MutStrRef ref);

// tostr callbacks
CGS_API CGS_Error cgs__bool_tostr  (CGS_Writer *dst, bool                 obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__cstr_tostr  (CGS_Writer *dst, const char          *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ucstr_tostr (CGS_Writer *dst, const unsigned char *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__char_tostr  (CGS_Writer *dst, char                 obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__schar_tostr (CGS_Writer *dst, signed char          obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__uchar_tostr (CGS_Writer *dst, unsigned char        obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__short_tostr (CGS_Writer *dst, short                obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ushort_tostr(CGS_Writer *dst, unsigned short       obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__int_tostr   (CGS_Writer *dst, int                  obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__uint_tostr  (CGS_Writer *dst, unsigned int         obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__long_tostr  (CGS_Writer *dst, long                 obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ulong_tostr (CGS_Writer *dst, unsigned long        obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__llong_tostr (CGS_Writer *dst, long long            obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ullong_tostr(CGS_Writer *dst, unsigned long long   obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__float_tostr (CGS_Writer *dst, float                obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__double_tostr(CGS_Writer *dst, double               obj, CGS_StrView fmt_arg);

CGS_API CGS_Error cgs__dstr_tostr      (CGS_Writer *dst, CGS_DStr          obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__dstr_ptr_tostr  (CGS_Writer *dst, const CGS_DStr   *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__strv_tostr      (CGS_Writer *dst, CGS_StrView       obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__zstrv_tostr     (CGS_Writer *dst, CGS_ZStrView      obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__strbuf_tostr    (CGS_Writer *dst, CGS_StrBuf        obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__strbuf_ptr_tostr(CGS_Writer *dst, const CGS_StrBuf *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__mutstr_ref_tostr(CGS_Writer *dst, CGS_MutStrRef     obj, CGS_StrView fmt_arg);

CGS_API CGS_Error cgs__error_tostr     (CGS_Writer *dst, CGS_Error      obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__arrayfmt_tostr  (CGS_Writer *dst, CGS_ArrayFmt   obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__alignfmt_tostr  (CGS_Writer *dst, CGS__AlignFmt  obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__repeatfmt_tostr (CGS_Writer *dst, CGS__RepeatFmt obj, CGS_StrView fmt_arg);

// tostr_p callbacks
CGS_API CGS_Error cgs__bool_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__cstr_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ucstr_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__char_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__schar_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__uchar_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__short_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ushort_tostr_p    (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__int_tostr_p       (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__uint_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__long_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ulong_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__llong_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__ullong_tostr_p    (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__float_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__double_tostr_p    (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);

CGS_API CGS_Error cgs__dstr_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__dstr_ptr_tostr_p  (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__strv_tostr_p      (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__zstrv_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__strbuf_tostr_p    (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__strbuf_ptr_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__mutstr_ref_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);

CGS_API CGS_Error cgs__error_tostr_p     (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__arrayfmt_tostr_p  (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__alignfmt_tostr_p  (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__repeatfmt_tostr_p (CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);

// writer callbacks
CGS_API CGS_Error cgs__DStrWriter_write  (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__StrBufWriter_write(CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__CStrWriter_write  (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__FileWriter_write  (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__LenWriter_write   (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__LenPtrWriter_write(CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__ChainWriter_write (CGS_Writer *dst, CGS_StrView str);

#define CGS__X(ty, extra)                                                                                                 \
    CGS_API CGS_Error cgs__Integer_d_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_d_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Integer_x_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_x_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Integer_o_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_o_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Integer_b_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_b_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Integer_X_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Integer_X_Fmt_##ty obj, CGS_StrView fmt_arg); \
                                                                                                                          \
    CGS_API CGS_Error cgs__Integer_d_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);           \
    CGS_API CGS_Error cgs__Integer_x_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);           \
    CGS_API CGS_Error cgs__Integer_o_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);           \
    CGS_API CGS_Error cgs__Integer_b_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);           \
    CGS_API CGS_Error cgs__Integer_X_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);

CGS__INTEGER_TYPES(CGS__X, ignore)

#undef CGS__X

#define CGS__X(ty, extra)                                                                                                   \
    CGS_API CGS_Error cgs__Floating_f_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_f_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_g_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_g_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_e_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_e_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_a_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_a_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_F_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_F_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_G_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_G_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_E_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_E_Fmt_##ty obj, CGS_StrView fmt_arg); \
    CGS_API CGS_Error cgs__Floating_A_Fmt_##ty##_tostr(CGS_Writer *dst, CGS__Floating_A_Fmt_##ty obj, CGS_StrView fmt_arg); \
                                                                                                                            \
    CGS_API CGS_Error cgs__Floating_f_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_g_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_e_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_a_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_F_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_G_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_E_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);            \
    CGS_API CGS_Error cgs__Floating_A_Fmt_##ty##_tostr_p(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);

CGS__FLOATING_TYPES(CGS__X, ignore, CGS__X)

#undef CGS__X

// clang-format on

static inline CGS_MutStrRef cgs__clear_and_return(CGS_MutStrRef dst)
{
    cgs_clear(dst);
    return dst;
}

static inline unsigned int cgs__return_as_u32(size_t a)
{
    return (unsigned int)a;
}

static inline unsigned int cgs__cstr_cap(const char *s)
{
    return (unsigned int)strlen(s);
}

static inline unsigned int cgs__ucstr_cap(const unsigned char *s)
{
    return (unsigned int)strlen((const char *)s);
}

static inline unsigned int cgs__strv_len(CGS_StrView sv)
{
    return sv.len;
}

static inline CGS_Error cgs__invoke_writer(CGS_Writer *dst, CGS_StrView str)
{
    return dst->write(dst, str);
}

static inline CGS_Error cgs__invoke_writer_ln(CGS_Writer *dst, CGS_StrView str)
{
    CGS_Error err = dst->write(dst, str);
    if (err.ec == CGS_OK)
        err = dst->write(dst, (CGS_StrView) {.chars = (char *)"\n", .len = 1});
    return err;
}

static inline CGS_Error cgs__writer_putc(CGS_Writer *dst, char c)
{
    return dst->write(dst, (CGS_StrView) {.chars = &c, .len = 1});
}

static inline unsigned int cgs__invoke_tostr_len(CGS_Error (*tostr_p)(CGS_Writer *, const void *, CGS_StrView fmt_arg), const void *obj)
{
    CGS_LenWriter len_writer = cgs_len_writer();
    tostr_p((CGS_Writer *)&len_writer, obj, (CGS_StrView) {});
    return len_writer.len;
}

static inline CGS_Error
cgs__invoke_appendln_tostr(CGS_Writer *writer, const void *obj, CGS_Error (*tostr_p)(CGS_Writer *, const void *, CGS_StrView))
{
    CGS_Error err1 = tostr_p(writer, obj, (CGS_StrView) {});
    CGS_Error err2 = cgs_putc(writer, '\n');
    return err1.ec == CGS_OK ? err2 : err1;
}

#endif // CGS__H_INCLUDED

#ifdef ADD_TOSTR

_Static_assert(cgs__has_type(cgs__get_tostr_func_with_default(CGS__ARG1 ADD_TOSTR), cgs__tostr_fail), "Type already has a tostr");

    #if !defined(CGS__TOSTR1)
        #define CGS__TOSTR1
CGS__DECL_TOSTR_FUNC(1)
    #elif !defined(CGS__TOSTR2)
        #define CGS__TOSTR2
CGS__DECL_TOSTR_FUNC(2)
    #elif !defined(CGS__TOSTR3)
        #define CGS__TOSTR3
CGS__DECL_TOSTR_FUNC(3)
    #elif !defined(CGS__TOSTR4)
        #define CGS__TOSTR4
CGS__DECL_TOSTR_FUNC(4)
    #elif !defined(CGS__TOSTR5)
        #define CGS__TOSTR5
CGS__DECL_TOSTR_FUNC(5)
    #elif !defined(CGS__TOSTR6)
        #define CGS__TOSTR6
CGS__DECL_TOSTR_FUNC(6)
    #elif !defined(CGS__TOSTR7)
        #define CGS__TOSTR7
CGS__DECL_TOSTR_FUNC(7)
    #elif !defined(CGS__TOSTR8)
        #define CGS__TOSTR8
CGS__DECL_TOSTR_FUNC(8)
    #elif !defined(CGS__TOSTR9)
        #define CGS__TOSTR9
CGS__DECL_TOSTR_FUNC(9)
    #elif !defined(CGS__TOSTR10)
        #define CGS__TOSTR10
CGS__DECL_TOSTR_FUNC(10)
    #elif !defined(CGS__TOSTR11)
        #define CGS__TOSTR11
CGS__DECL_TOSTR_FUNC(11)
    #elif !defined(CGS__TOSTR12)
        #define CGS__TOSTR12
CGS__DECL_TOSTR_FUNC(12)
    #elif !defined(CGS__TOSTR13)
        #define CGS__TOSTR13
CGS__DECL_TOSTR_FUNC(13)
    #elif !defined(CGS__TOSTR14)
        #define CGS__TOSTR14
CGS__DECL_TOSTR_FUNC(14)
    #elif !defined(CGS__TOSTR15)
        #define CGS__TOSTR15
CGS__DECL_TOSTR_FUNC(15)
    #elif !defined(CGS__TOSTR16)
        #define CGS__TOSTR16
CGS__DECL_TOSTR_FUNC(16)
    #elif !defined(CGS__TOSTR17)
        #define CGS__TOSTR17
CGS__DECL_TOSTR_FUNC(17)
    #elif !defined(CGS__TOSTR18)
        #define CGS__TOSTR18
CGS__DECL_TOSTR_FUNC(18)
    #elif !defined(CGS__TOSTR19)
        #define CGS__TOSTR19
CGS__DECL_TOSTR_FUNC(19)
    #elif !defined(CGS__TOSTR20)
        #define CGS__TOSTR20
CGS__DECL_TOSTR_FUNC(20)
    #elif !defined(CGS__TOSTR21)
        #define CGS__TOSTR21
CGS__DECL_TOSTR_FUNC(21)
    #elif !defined(CGS__TOSTR22)
        #define CGS__TOSTR22
CGS__DECL_TOSTR_FUNC(22)
    #elif !defined(CGS__TOSTR23)
        #define CGS__TOSTR23
CGS__DECL_TOSTR_FUNC(23)
    #elif !defined(CGS__TOSTR24)
        #define CGS__TOSTR24
CGS__DECL_TOSTR_FUNC(24)
    #elif !defined(CGS__TOSTR25)
        #define CGS__TOSTR25
CGS__DECL_TOSTR_FUNC(25)
    #elif !defined(CGS__TOSTR26)
        #define CGS__TOSTR26
CGS__DECL_TOSTR_FUNC(26)
    #elif !defined(CGS__TOSTR27)
        #define CGS__TOSTR27
CGS__DECL_TOSTR_FUNC(27)
    #elif !defined(CGS__TOSTR28)
        #define CGS__TOSTR28
CGS__DECL_TOSTR_FUNC(28)
    #elif !defined(CGS__TOSTR29)
        #define CGS__TOSTR29
CGS__DECL_TOSTR_FUNC(29)
    #elif !defined(CGS__TOSTR30)
        #define CGS__TOSTR30
CGS__DECL_TOSTR_FUNC(30)
    #elif !defined(CGS__TOSTR31)
        #define CGS__TOSTR31
CGS__DECL_TOSTR_FUNC(31)
    #elif !defined(CGS__TOSTR32)
        #define CGS__TOSTR32
CGS__DECL_TOSTR_FUNC(32)
    #else
        #error "Maximum number of tostr functions is 32"
    #endif

    #undef ADD_TOSTR

#endif
