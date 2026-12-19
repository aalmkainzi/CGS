// This file is generated from amalgamator.c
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
    #define cgs__static_assertx(expr, msg) ((void)_Generic((char (*)[!!(expr) + 1])0, char (*)[2]: (msg)))
#else
    #define cgs__static_assertx(expr, msg) \
        ((void)sizeof(struct {            \
            _Static_assert(expr, msg);     \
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

#define cgs__has_type(expr, t) \
_Generic((expr), t: true, default: false)

#define cgs__is_array_of(expr, ty) \
cgs__has_type((typeof(expr)*){}, typeof(ty)(*)[sizeof(expr)/sizeof(ty)])

#define cgs__coerce_fallback(expr, ty, fallback) \
_Generic(expr, \
    ty: (expr), \
    default: (fallback) \
)

#define cgs__coerce(expr, t) \
cgs__coerce_fallback(expr, t, (t){})

#define cgs__coerce4(expr, t1, t2, t3, t4) \
_Generic(expr, t1: expr, t2: expr, t3: expr, t4: expr, default: (t1){})

#define cgs__coerce_cstr(expr) \
cgs__coerce4(expr, char*, const char*, unsigned char*, const unsigned char*)

#define cgs__coerce_not(expr, not_ty, fallback_ty) \
_Generic(expr, \
    not_ty: (fallback_ty){}, \
    default: (expr) \
)

#define cgs__coerce_not3(expr, not1, not2, not3, fallback_ty) \
_Generic(expr, \
    not1: (fallback_ty){}, \
    not2: (fallback_ty){}, \
    not3: (fallback_ty){}, \
    default: expr \
)

#define cgs__coerce_not_str_generic_assoc(T, name, arg) \
T: (arg){},

#define cgs__coerce_not_str(expr, fallback_ty)                          \
_Generic(expr,                                                          \
    CGS__T_ALL_STRINGS(cgs__coerce_not_str_generic_assoc, fallback_ty) \
    default: (expr)                                                     \
)

#define CGS__CARR_LEN(carr) (sizeof(carr) / sizeof((carr)[0]))

#define CGS__T_APPENDABLE_STRINGS(macro, arg) \
macro(CGS_DStr*    , dstr_ptr  , arg)         \
macro(CGS_StrBuf*  , strbuf_ptr, arg)         \
macro(CGS_MutStrRef, mutstr_ref, arg)

// @ Type: zstr_t
// @ Description:
//  Refers to a null-terminated string type. Can be any of:
//  - mutstr_t
//  - const char*
//  - const unsigned char*
//  - CGS_ZStrView
//  - CGS_StrBuf
//  - const CGS_StrBuf*
//  - CGS_DStr
//  - const CGS_DStr*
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
//  Refers to a mutable string type. Can be any of:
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
//  Refers to a read-only string type. Can be any of:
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

// @ Type: writer_t
// @ Description:
//  Refers to an appendable type. Can be any of:
//  - char[] and unsigned char[] (using sizeof as the capacity)
//  - CGS_StrBuf*
//  - CGS_DStr*
//  - CGS_MutStrRef
//  - FILE*
//  - unsigned int* (sums the number of chars to be written)
//  - CGS_Writer*
//  - CGS_ChainWriter*
//  - CGS_CustomWriter*
#define CGS__T_WRITER_TYPES(macro, arg) \
    macro(CGS_Writer*            , arg) \
    macro(CGS_DStrWriter*        , arg) \
    macro(CGS_StrBufWriter*      , arg) \
    macro(CGS_CStrWriter*        , arg) \
    macro(CGS_MutStrRefWriter*   , arg) \
    macro(CGS_FileWriter*        , arg) \
    macro(CGS_LenWriter*         , arg) \
    macro(CGS_LenPtrWriter*      , arg) \
    macro(CGS_ChainWriter*       , arg) \
    macro(CGS_CustomWriter*      , arg)

// @ Type: stringable_t
// @ Description:
//  Refers to any type that has a registered tostr. A tostr is a function that writes the text
//  form of an object to a writer. It has this signature:
//  ```c++
//  CGS_Error tostr(CGS_Writer *dst, T obj, CGS_StrView spec);
//  ```
//
//  `spec` is the text in the parentheses of a format specifier such as `%[(spec)]`. If there is
//  none, it is a view with NULL `chars` and length 0. The error the tostr returns is passed on to
//  the caller, so it should return any error from writing to `dst`.
//
//  To make a type stringable, declare its tostr, define CGS_ADD_TOSTR as `T, my_type_tostr`,
//  then include cgs.h, again if it was already included.
//
//  By default, these types are stringable:
//  - anystr_t
//  - All standard integer types. char and unsigned char are written as characters, not decimals.
//  - float and double
//  - cgs_nfmt_t
//  - CGS_ArrayFmt
//  - CGS_AlignFmt
//  - CGS_RepeatFmt
//  - CGS_Error
// @ Examples:
//  1.
//  
//
//  typedef struct { int x, y; } Point;
//
//  CGS_Error point_tostr(CGS_Writer *dst, Point p, CGS_StrView spec)
//  {
//      return cgs_appendf(dst, "(%[], %[])", p.x, p.y);
//  }
//
//  #define CGS_ADD_TOSTR Point, point_tostr
//  #include "cgs.h"
//
//  int main()
//  {
//      cgs_printfln("%[]", (Point){1, 2}); // prints "(1, 2)"
//  }

typedef struct CGS__INCOMPAT {char c;} CGS__INCOMPAT; // used in generic association to not match with anything

// @ Type: CGS_Allocation
// @ Description:
//  The result of an allocation: a pointer to the allocated memory and its size in bytes.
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
//  A struct holding allocation callbacks. A pointer to it is used as an allocation interface.
//  Custom allocators that need bookkeeping data can have it as their first member.
// @ Examples:
//  1.
//  struct ArenaAllocator
//  {
//      CGS_Allocator base;
//      void *arena_mem;
//      size_t arena_offset;
//  } arena_allocator = {.base = arena_allocator_base()};
//  CGS_Allocator *allocator = (CGS_Allocator *)&arena_allocator;
//  CGS_DStr str = cgs_dup("hello world", allocator);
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
//  Gets a pointer to the default allocator, which is stored as a thread-local global object.
// @ Return:
//  The default CGS_Allocator*.
CGS_API CGS_Allocator *cgs_get_default_allocator();

// @ API: cgs_alloc
// @ Synopsis:
//  CGS_Allocation cgs_alloc(CGS_Allocator *allocator, typename T, size_t n);
// @ Description:
//  Invokes the alloc callback of `allocator` to allocate `sizeof(T) * n` bytes with an alignment
//  of `alignof(T)`.
// @ Return:
//  The CGS_Allocation returned by the alloc callback.
#define cgs_alloc(allocator, T, n) \
cgs__allocator_invoke_alloc(allocator, _Alignof(T), sizeof((T){}), (n))

// @ API: cgs_dealloc
// @ Synopsis:
//  void cgs_dealloc(CGS_Allocator *allocator, void *p, typename T, size_t n);
// @ Description:
//  Invokes the dealloc callback of `allocator` to deallocate `p` of size `sizeof(T) * n`.
// @ Return:
//  None.
#define cgs_dealloc(allocator, ptr, T, n) \
cgs__allocator_invoke_dealloc((allocator), (ptr), sizeof((T){}), (n))

// @ API: cgs_realloc
// @ Synopsis:
//  CGS_Allocation cgs_realloc(CGS_Allocator *allocator, void *p, typename T, size_t old_n, size_t new_n);
// @ Description:
//  Invokes the realloc callback of `allocator` to reallocate `p` from `sizeof(T) * old_n` bytes
//  to `sizeof(T) * new_n` bytes, with an alignment of `alignof(T)`.
// @ Return:
//  The CGS_Allocation returned by the realloc callback.
#define cgs_realloc(allocator, ptr, T, old_n, new_n) \
cgs__allocator_invoke_realloc((allocator), (ptr), _Alignof(T), sizeof((T){}), (old_n), (new_n))

// @ API: cgs_alloc_bytes
// @ Synopsis:
//  CGS_Allocation cgs_alloc_bytes(CGS_Allocator *allocator, size_t n);
// @ Description:
//  Invokes the alloc callback of `allocator` to allocate `n` bytes with an alignment of
//  `alignof(max_align_t)`.
// @ Return:
//  The CGS_Allocation returned by the alloc callback.
#define cgs_alloc_bytes(allocator, n) \
cgs__allocator_invoke_alloc((allocator), _Alignof(max_align_t), 1, (n))

// @ API: cgs_dealloc_bytes
// @ Synopsis:
//  void cgs_dealloc_bytes(CGS_Allocator *allocator, void *p, size_t n);
// @ Description:
//  Invokes the dealloc callback of `allocator` to deallocate `p` of size `n`.
// @ Return:
//  None.
#define cgs_dealloc_bytes(allocator, ptr, n) \
cgs__allocator_invoke_dealloc((allocator), (ptr), 1, (n))

// @ API: cgs_realloc_bytes
// @ Synopsis:
//  CGS_Allocation cgs_realloc_bytes(CGS_Allocator *allocator, void *p, size_t old_n, size_t new_n);
// @ Description:
//  Invokes the realloc callback of `allocator` to reallocate `p` from `old_n` bytes to `new_n`
//  bytes, with an alignment of `alignof(max_align_t)`.
// @ Return:
//  The CGS_Allocation returned by the realloc callback.
#define cgs_realloc_bytes(allocator, ptr, old_n, new_n) \
cgs__allocator_invoke_realloc((allocator), (ptr), _Alignof(max_align_t), 1, (old_n), (new_n))

// @ Type: CGS_DStr
// @ Description:
//  A dynamic string that grows as needed. It holds a pointer to the CGS_Allocator used for its
//  allocations, and it is always null-terminated.
//
//  If creating it fails, its `chars` is NULL and its length and capacity are 0. It can still be
//  modified or released, but it must not be read while its `chars` is NULL. A modification that
//  leaves it empty may leave its `chars` NULL.
typedef struct CGS_DStr
{
    char *chars;
    CGS_Allocator *allocator;
    unsigned int cap;
    unsigned int len;
} CGS_DStr;

// @ Type: CGS_StrBuf
// @ Description:
//  A string over a fixed-capacity buffer. It is always null-terminated.
//  Operations that don't fit in its capacity return CGS_DST_TOO_SMALL.
typedef struct CGS_StrBuf
{
    char *chars;
    unsigned int cap;
    unsigned int len;
} CGS_StrBuf;

// @ Type: CGS_StrView
// @ Description:
//  A view into part of another string. Not guaranteed to be null-terminated. It must not
//  partially overlap a mutable string passed to the same function.
typedef struct CGS_StrView
{
    const char *chars;
    unsigned int len;
} CGS_StrView;

// @ Type: CGS_ZStrView
// @ Description:
//  A view into the end of a null-terminated string. Guaranteed to be null-terminated.
typedef struct CGS_ZStrView
{
    const char *chars;
    unsigned int len;
} CGS_ZStrView;

// @ Type: CGS_StrViewArray
// @ Description:
//  An array of CGS_StrView, returned by cgs_split, cgs_strv_arr and cgs_strv_arr_from.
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

typedef struct CGS__FixedMutStrRef
{
    char *chars;
    unsigned int *len;
    unsigned int cap;
} CGS__FixedMutStrRef;

#define CGS__ERROR_NAMES(X) \
    X(OK)                   \
    X(DST_TOO_SMALL)        \
    X(ALLOC_ERROR)          \
    X(INDEX_OUT_OF_BOUNDS)  \
    X(BAD_RANGE)            \
    X(NOT_FOUND)            \
    X(ALIASING_ERROR)       \
    X(ENCODING_ERROR)       \
    X(IO_ERROR)             \
    X(CALLBACK_EXIT)        \
    X(TOO_MANY_ARGS)        \
    X(NOT_ENOUGH_ARGS)      \
    X(BAD_FORMAT)

enum CGS__ErrorCode
{
#define CGS__PREPEND(e) CGS_##e,

    CGS__ERROR_NAMES(CGS__PREPEND)

#undef CGS__PREPEND
};

// @ Type: CGS_Error
// @ Description:
//  A struct holding an error code in its `ec` member. The codes are:
//  - CGS_OK: no error.
//  - CGS_DST_TOO_SMALL: a fixed-capacity destination is too small. As much as fits is still
//    written, filling the destination to its capacity.
//  - CGS_ALLOC_ERROR: an allocation or reallocation failed.
//  - CGS_INDEX_OUT_OF_BOUNDS: an index was passed that is past the end.
//  - CGS_BAD_RANGE: a range starts after it ends.
//  - CGS_NOT_FOUND: what was searched for was not found.
//  - CGS_ALIASING_ERROR: an argument overlaps a destination that doesn't allow it.
//  - CGS_ENCODING_ERROR: a value could not be converted to text.
//  - CGS_IO_ERROR: reading from or writing to a stream failed.
//  - CGS_CALLBACK_EXIT: a callback asked to stop.
//  - CGS_TOO_MANY_ARGS: more arguments were passed than a format string uses.
//  - CGS_NOT_ENOUGH_ARGS: a format string uses more arguments than were passed.
//  - CGS_BAD_FORMAT: a format string is malformed.
typedef struct CGS_Error
{
    unsigned char ec;
} CGS_Error;

// @ Type: CGS_Writer
// @ Description:
//  The type-erased form of a writer_t object. It is a struct with a single member, the write
//  callback, which receives all data written to the writer:
//
//  ```c
//  CGS_Error (*write)(CGS_Writer *dst, CGS_StrView str);
//  ```
//
//  A pointer to this type is a valid writer_t, and any writer_t can be converted into one by
//  calling cgs_writer_ptr(writer).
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
    unsigned int cap_opt; // this is so CGS_CStrWriter can point to CGS_MutStrRefWriter
} CGS_MutStrRefWriter;

// @ Type: CGS_ChainWriter
// @ Description:
//  A writer that forwards everything written to it to two other writers. A pointer to it is a
//  valid writer_t.
//
//  A CGS_Writer pointer to one can be constructed by calling cgs_writer_ptr(a, b) with two
//  writer_t arguments.
// @ Examples:
//  1.
//  CGS_DStr log = cgs_dstr_init();
//  CGS_Writer *both = cgs_writer_ptr(stdout, &log);
//  cgs_appendf(both, "id: %[]\n", 42);
//  assert(cgs_equal(&log, "id: 42\n"));
typedef struct CGS_ChainWriter
{
    CGS_Writer base;
    CGS_Writer *a;
    CGS_Writer *b;
} CGS_ChainWriter;

// @ Type: CGS_CustomWriter
// @ Description:
//  A user-defined writer. Set `base` to a CGS_Writer holding your write callback, and `ctx` to
//  any data the callback needs. A pointer to a CGS_CustomWriter is a valid writer_t.
//
//  Since `base` is the first member, the callback can cast the CGS_Writer pointer it receives
//  to a CGS_CustomWriter pointer to reach `ctx`.
// @ Examples:
//  1.
//  static CGS_Error count_lines(CGS_Writer *dst, CGS_StrView data) {
//    unsigned int *lines = ((CGS_CustomWriter *)dst)->ctx;
//    *lines += cgs_count(data, "\n");
//    return (CGS_Error){CGS_OK};
//  }
//  unsigned int lines = 0;
//  CGS_CustomWriter writer = {.base = {.write = count_lines}, .ctx = &lines};
//  cgs_appendf(&writer, "id: %[]\n  email: %[]\n", 42, "a@b.c");
//  assert(lines == 2);
typedef struct CGS_CustomWriter
{
    CGS_Writer base;
    void *ctx;
} CGS_CustomWriter;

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

typedef struct CGS_AlignFmt
{
    const void *obj;
    CGS_Error(*tostr_p)(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
    unsigned int width;
    CGS__AlignModeStruct align_mode;
    char fill_char;
} CGS_AlignFmt;

typedef struct CGS_RepeatFmt
{
    const void *obj;
    CGS_Error(*tostr_p)(CGS_Writer *dst, const void *obj, CGS_StrView fmt_arg);
    unsigned int n;
} CGS_RepeatFmt;

typedef struct CGS__DStrAppendAllocator
{
    CGS_Allocator base;
    struct CGS_DStr *owner;
} CGS__DStrAppendAllocator;

// @ Type: CGS_AppenderState
// @ Description:
//  Storage for the bookkeeping of an appender created with cgs_appender. It must stay valid until
//  the appender is committed with cgs_commit_appender.
typedef struct CGS_AppenderState
{
    CGS_DStr appender_dstr;
    CGS__DStrAppendAllocator dstr_append_allocator;
    CGS_StrBuf appender_buf;
} CGS_AppenderState;

// @ Type: CGS_Result
// @ Description:
//  CGS_Result(T) is a struct holding a CGS_Error in `err` and a value of type T in `val`. Unless
//  stated otherwise, `val` is only meaningful when `err.ec` is CGS_OK.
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
//  unsigned int cgs_len(anystr_t src);
// @ Description:
//  Gets the length of `src`. For `[const] [unsigned] char *` and char arrays, it is computed with
//  strlen.
// @ Return:
//  The length of `src`.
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

#define cgs__strv_type_erasure(anystr)                                   \
_Generic(anystr,                                                         \
    CGS_ZStrView: cgs__strv_zstrv1(cgs__coerce((anystr), CGS_ZStrView)), \
    default: anystr                                                      \
)

#define cgs__cap_generic_assoc(T, name, arg) \
typeof(T)*: cgs__##name##_cap,

// @ API: cgs_cap
// @ Synopsis:
//  unsigned int cgs_cap(zstr_t src);
// @ Description:
//  Gets the capacity of `src`.
// @ Return:
//  - For `[const] [unsigned] char *`, its length + 1, computed with strlen.
//  - For a CGS_ZStrView, its length + 1.
//  - For a `char` array, its size.
//  - Otherwise, its `cap` member.
#define cgs_cap(anystr)                                               \
_Generic((typeof(anystr)*)0,                                          \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__cap_generic_assoc, anystr)    \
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
//  char *cgs_chars(zstr_t src);
// @ Description:
//  Gets a pointer to the characters of `src`, which are null-terminated.
// @ Return:
//  A pointer to the first character of `src`. It is valid only as long as the data of `src` is,
//  and for a CGS_DStr, only until it is reallocated.
#define cgs_chars(zstr) \
_Generic(zstr, \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__chars_generic_assoc, zstr) \
    CGS__INCOMPAT: 0 \
)(cgs__strv_type_erasure(zstr))

// @ API: cgs_equal
// @ Synopsis:
//  bool cgs_equal(anystr_t a, anystr_t b);
// @ Description:
//  Checks whether `a` and `b` have the same length and the same characters, compared byte by
//  byte.
// @ Return:
//  `true` if `a` and `b` are equal, `false` otherwise.
#define cgs_equal(anystr1, anystr2) \
cgs__equal(cgs__strv_1(anystr1), cgs__strv_1(anystr2))

// @ API: cgs_dup
// @ Synopsis:
//  CGS_DStr cgs_dup(anystr_t src, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Alias for cgs_dstr_init_from.
// @ Return:
//  Same as cgs_dstr_init_from.
#define cgs_dup(anystr_src, ...) \
cgs_dstr_init_from((anystr_src), __VA_ARGS__)

// @ API: cgs_copy
// @ Synopsis:
//  CGS_Error cgs_copy(mutstr_t dst, anystr_t src);
// @ Description:
//  Replaces the contents of `dst` with a copy of `src`. `src` may overlap `dst`.
// @ Return:
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_copy(mutstr_dst, anystr_src) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_copy(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_src)), \
    CGS_DStr*     : cgs__dstr_copy(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_src)), \
    default       : cgs__fmutstr_ref_copy(cgs__fmutstr_ref_zero_len(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_src)) \
)

// @ API: cgs_putc
// @ Synopsis:
//  CGS_Error cgs_putc(writer_t dst, char c);
// @ Description:
//  Appends the character `c` to `dst`.
// @ Return:
//  - If `dst` is a fixed-capacity string that is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - If writing to a `FILE*` fails, CGS_IO_ERROR is returned.
//  - If `dst` is a custom writer, the error its write callback returns is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_putc(writer_dst, c) \
cgs__invoke_writer(cgs_writer_ptr(writer_dst), (CGS_StrView){.chars = &(char){c}, .len = 1})

// @ API: cgs_append, cgs_appendln, cgs_fwrite, cgs_fwriteln, cgs_write, cgs_writeln
// @ Synopsis:
//  1. CGS_Error cgs_append(writer_t dst, anystr_t src);
//  2. CGS_Error cgs_appendln(writer_t dst, anystr_t src);
//  3. CGS_Error cgs_fwrite(FILE *dst, anystr_t src);
//  4. CGS_Error cgs_fwriteln(FILE *dst, anystr_t src);
//  5. CGS_Error cgs_write(anystr_t src);
//  6. CGS_Error cgs_writeln(anystr_t src);
// @ Description:
//  1. Appends `src` to `dst`. If `dst` is a string, `src` may overlap it.
//  2. Same as (1), but then appends '\n'.
//  3. Same as (1), but `dst` is a `FILE*`.
//  4. Same as (2), but `dst` is a `FILE*`.
//  5. Same as (3), but writes to stdout.
//  6. Same as (4), but writes to stdout.
// @ Return:
//  - If the destination is a fixed-capacity string that is too small, CGS_DST_TOO_SMALL is returned.
//  - If the destination is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - If writing to a FILE* fails, CGS_IO_ERROR is returned.
//  - If the destination is a custom writer, the error its write callback returns is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_append(writer_dst, anystr_src) \
cgs__invoke_writer(cgs_writer_ptr(writer_dst), cgs__strv_1(anystr_src))

#define cgs_appendln(writer_dst, anystr_src) \
cgs__invoke_writer_ln(cgs_writer_ptr(writer_dst), cgs__strv_1(anystr_src))

#define cgs_fwrite(stream, anystr_src) \
cgs_append(_Generic(stream,FILE*:stream), anystr_src)

#define cgs_fwriteln(stream, anystr_src) \
cgs_appendln(_Generic(stream,FILE*:stream), anystr_src)

#define cgs_write(anystr_src) \
cgs_fwrite(stdout, anystr_src)

#define cgs_writeln(anystr_src) \
cgs_fwriteln(stdout, anystr_src)

#define cgs_fwrite_tostr(stream, obj) \
cgs_append_tostr(_Generic(stream,FILE*:stream), obj)

#define cgs_fwriteln_tostr(stream, obj) \
cgs_appendln_tostr(_Generic(stream,FILE*:stream), obj)

#define cgs_write_tostr(obj) \
cgs_fwrite_tostr(stdout, obj)

#define cgs_writeln_tostr(obj) \
cgs_fwriteln_tostr(stdout, obj)

// @ API: cgs_insert
// @ Synopsis:
//  CGS_Error cgs_insert(mutstr_t dst, anystr_t src, unsigned int idx);
// @ Description:
//  Inserts `src` into `dst` at index `idx`, shifting the characters after it to the right.
//  `src` may overlap `dst`. If `dst` has a fixed capacity that is too small, only the first part
//  of `src` that fits is inserted, and no characters of `dst` are lost.
// @ Return:
//  - If `idx` is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
//
//  CGS_INDEX_OUT_OF_BOUNDS is also checked with cgs_assert, which stops the program by default.
//  It is only returned if cgs_assert is defined in cgs.c to not stop it.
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
//  Inserts `src` at the start of `dst`. Identical to cgs_insert(dst, src, 0).
// @ Return:
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_prepend(mutstr_dst, anystr_src) \
cgs_insert(mutstr_dst, anystr_src, 0)

// @ API: cgs_find
// @ Synopsis:
//  1. CGS_Result(unsigned) cgs_find(anystr_t hay, anystr_t needle);
//  2. CGS_Result(unsigned) cgs_find(anystr_t hay, char needle);
// @ Description:
//  1. Finds the first occurrence of `needle` in `hay`. An empty `needle` is found at index 0.
//  2. Same as (1), but `needle` is a single character.
// @ Return:
//  - `.err.ec`: CGS_OK if `needle` is found, otherwise CGS_NOT_FOUND.
//  - `.val`: On CGS_OK, the index in `hay` where that first occurrence starts.
#define cgs_find(anystr_hay, anystr_needle) \
cgs__find(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_count
// @ Synopsis:
//  1. unsigned int cgs_count(anystr_t hay, anystr_t needle);
//  2. unsigned int cgs_count(anystr_t hay, char needle);
// @ Description:
//  1. Counts the non-overlapping occurrences of `needle` in `hay`, scanning left to right.
//     An empty `needle` matches at every index from 0 to the length of `hay`, inclusive.
//  2. Same as (1), but `needle` is a single character.
// @ Return:
//  The number of occurrences.
// @ Examples:
//  1.
//      assert(cgs_count("aaaa", "aa") == 2);
//      assert(cgs_count("a,b,c", ',') == 2);
#define cgs_count(anystr_hay, anystr_needle) \
cgs__count(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_spn
// @ Synopsis:
//  CGS_StrView cgs_spn(anystr_t src, anystr_t charset);
// @ Description:
//  Finds the longest leading section of `src` that only contains characters found in `charset`.
// @ Return:
//  A CGS_StrView of that section into `src`. It is empty if `src` doesn't start with a character
//  of `charset`.
#define cgs_spn(anystr, anystr_charset) \
cgs__spn(cgs__strv_1(anystr), cgs__strv_1(anystr_charset))

// @ API: cgs_cspn
// @ Synopsis:
//  CGS_StrView cgs_cspn(anystr_t src, anystr_t charset);
// @ Description:
//  Finds the longest leading section of `src` that contains no characters found in `charset`.
// @ Return:
//  A CGS_StrView of that section into `src`. It is empty if `src` starts with a character of
//  `charset`, and it is all of `src` if `src` has none.
#define cgs_cspn(anystr, anystr_charset) \
cgs__cspn(cgs__strv_1(anystr), cgs__strv_1(anystr_charset))

// @ API: cgs_trim_view
// @ Synopsis:
//  CGS_StrView cgs_trim_view(anystr_t src);
// @ Description:
//  Gets a view of `src` without its leading and trailing whitespace characters, as defined by
//  `isspace`.
// @ Return:
//  A CGS_StrView into `src`. It is empty if `src` is empty or contains only whitespace.
#define cgs_trim_view(anystr) \
cgs__trim_view(cgs__strv_1(anystr))

// @ API: cgs_trim
// @ Synopsis:
//  CGS_Error cgs_trim(mutstr_t dst);
// @ Description:
//  Removes the leading and trailing whitespace characters of `dst`, as defined by `isspace`.
// @ Return:
//  Always CGS_OK.
#define cgs_trim(mutstr) \
cgs__trim(cgs__fmutstr_ref(mutstr))

// @ API: cgs_clear
// @ Synopsis:
//  CGS_Error cgs_clear(mutstr_t dst);
// @ Description:
//  Sets the length of `dst` to zero and, if its capacity is not 0, its first byte to '\0'.
// @ Return:
//  Always CGS_OK.
#define cgs_clear(mutstr) \
cgs__fmutstr_ref_clear(cgs__fmutstr_ref_zero_len(mutstr)) \

// @ API: cgs_starts_with
// @ Synopsis:
//  1. bool cgs_starts_with(anystr_t src, anystr_t start);
//  2. bool cgs_starts_with(anystr_t src, char start);
// @ Description:
//  1. Checks if `src` starts with `start`. An empty `start` is always a match.
//  2. Same as (1), but `start` is a single character.
// @ Return:
//  `true` if `src` starts with `start`, `false` otherwise.
#define cgs_starts_with(anystr_hay, anystr_needle) \
cgs__strv_starts_with(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_ends_with
// @ Synopsis:
//  1. bool cgs_ends_with(anystr_t src, anystr_t end);
//  2. bool cgs_ends_with(anystr_t src, char end);
// @ Description:
//  1. Checks if `src` ends with `end`. An empty `end` is always a match.
//  2. Same as (1), but `end` is a single character.
// @ Return:
//  `true` if `src` ends with `end`, `false` otherwise.
#define cgs_ends_with(anystr_hay, anystr_needle) \
cgs__strv_ends_with(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

// @ API: cgs_map_chars
// @ Synopsis:
//  CGS_Error cgs_map_chars(mutstr_t dst, bool (*map_fn)(char*, void*), void *arg = NULL);
// @ Description:
//  Calls `map_fn` on each character of `dst`, from first to last, passing a pointer to the
//  character, which `map_fn` may modify, and `arg`. Iteration stops early if `map_fn` returns
//  false.
// @ Return:
//  - If `map_fn` returns false, CGS_CALLBACK_EXIT is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_map_chars(mutstr, map_func, ...) \
cgs__map_chars(cgs__fmutstr_ref(mutstr), map_func, CGS__VA_OR(NULL, __VA_ARGS__))

// @ API: cgs_tolower
// @ Synopsis:
//  CGS_Error cgs_tolower(mutstr_t dst);
// @ Description:
//  Converts each character of `dst` to lowercase, as defined by `tolower`.
// @ Return:
//  Always CGS_OK.
#define cgs_tolower(mutstr) \
cgs__tolower(cgs__fmutstr_ref(mutstr))

// @ API: cgs_toupper
// @ Synopsis:
//  CGS_Error cgs_toupper(mutstr_t dst);
// @ Description:
//  Converts each character of `dst` to uppercase, as defined by `toupper`.
// @ Return:
//  Always CGS_OK.
#define cgs_toupper(mutstr) \
cgs__toupper(cgs__fmutstr_ref(mutstr))

// @ API: cgs_replace
// @ Synopsis:
//  CGS_Result(unsigned) cgs_replace(mutstr_t dst, anystr_t target, anystr_t replacement);
// @ Description:
//  Replaces every non-overlapping occurrence of `target` in `dst` with `replacement`, scanning
//  left to right. Text that was inserted is not searched again. An empty `target` matches at
//  every index from 0 to the length of `dst`, inclusive. If `dst` has a fixed capacity that is
//  too small, occurrences are replaced in order until `dst` is full. The occurrence where it
//  fills up gets only the first part of `replacement` that fits, the occurrences after it are
//  left as they are, and no other characters of `dst` are lost.
// @ Return:
//  - If `target` or `replacement` overlaps `dst`, `.err.ec` is CGS_ALIASING_ERROR.
//  - If a fixed-capacity `dst` is too small, `.err.ec` is CGS_DST_TOO_SMALL and `.val` is the
//    number of occurrences replaced, counting the partly replaced one.
//  - If `dst` is a CGS_DStr and reallocating it fails, `.err.ec` is CGS_ALLOC_ERROR and `dst` is
//    unchanged.
//  - Otherwise, `.err.ec` is CGS_OK and `.val` is the number of replacements.
#define cgs_replace(mutstr_dst, anystr_target, anystr_replacement) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_replace(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    CGS_DStr*     : cgs__dstr_replace(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    default       : cgs__fmutstr_ref_replace(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)) \
)

// @ API: cgs_replace_first
// @ Synopsis:
//  CGS_Error cgs_replace_first(mutstr_t dst, anystr_t target, anystr_t replacement);
// @ Description:
//  Replaces the first occurrence of `target` in `dst` with `replacement`. An empty `target` is
//  found at index 0, so `replacement` is inserted at the start. `target` and `replacement` may
//  overlap `dst`. If `dst` has a fixed capacity that is too small, only the first part of
//  `replacement` that fits is inserted, and no characters of `dst` after the occurrence are lost.
// @ Return:
//  - If `target` is not found in `dst`, CGS_NOT_FOUND is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_replace_first(mutstr_dst, anystr_target, anystr_replacement) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_replace_first(cgs__coerce((mutstr_dst), CGS_MutStrRef), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    CGS_DStr*     : cgs__dstr_replace_first(cgs__coerce((mutstr_dst), CGS_DStr*), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)), \
    default       : cgs__fmutstr_ref_replace_first(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), cgs__strv_1(anystr_target), cgs__strv_1(anystr_replacement)) \
)

// @ API: cgs_replace_range
// @ Synopsis:
//  CGS_Error cgs_replace_range(mutstr_t dst, unsigned int begin, unsigned int end, anystr_t replacement);
// @ Description:
//  Replaces the range [begin, end) of `dst` with `replacement`, which may overlap `dst`. If `dst`
//  has a fixed capacity that is too small, only the first part of `replacement` that fits is
//  inserted, and no characters of `dst` after the range are lost.
// @ Return:
//  - If `begin` or `end` is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is returned.
//  - If `begin` is greater than `end`, CGS_BAD_RANGE is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
//
//  CGS_INDEX_OUT_OF_BOUNDS and CGS_BAD_RANGE are also checked with cgs_assert, which stops the
//  program by default. They are only returned if cgs_assert is defined in cgs.c to not stop it.
#define cgs_replace_range(mutstr_dst, begin, end, anystr_replacement) \
_Generic(mutstr_dst, \
    CGS_MutStrRef : cgs__mutstr_ref_replace_range(cgs__coerce((mutstr_dst), CGS_MutStrRef), begin, end, cgs__strv_1(anystr_replacement)), \
    CGS_DStr*     : cgs__dstr_replace_range(cgs__coerce((mutstr_dst), CGS_DStr*), begin, end, cgs__strv_1(anystr_replacement)), \
    default       : cgs__fmutstr_ref_replace_range(cgs__fmutstr_ref(cgs__coerce_not(mutstr_dst, CGS_MutStrRef, CGS_StrBuf*)), begin, end, cgs__strv_1(anystr_replacement)) \
)

// @ API: cgs_split
// @ Synopsis:
//  CGS_StrViewArray cgs_split(anystr_t src, anystr_t delim, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Splits `src` at every occurrence of `delim`. Empty substrings are kept. The array is
//  allocated with `allocator`.
// @ Return:
//  A CGS_StrViewArray of views into `src`. The views are valid only as long as `src` is. Release
//  the array with cgs_dealloc(allocator, arr.strs, CGS_StrView, arr.cap) when done. This only
//  frees the array of views, not `src`. If allocation fails, its `strs` is NULL and its length
//  and capacity are 0.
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
//  for cgs_split_foreach(anystr_t src, anystr_t delim, name);
// @ Description:
//  Expands into a loop header that iterates over the substrings of `src`, split at every
//  occurrence of `delim`. Empty substrings are kept. In each iteration, `name` is a CGS_StrView
//  of the current substring. Nothing is allocated.
// @ Return:
//  None.
// @ Examples:
//  1.
//  unsigned int n = 0;
//  cgs_split_foreach("a,b,,c", ",", part)
//      n++;
//  assert(n == 4);
#define cgs_split_foreach(base, delim, name) \
for (bool _b = true; _b; _b = false) \
for (CGS_StrView cgs__base = cgs__strv_1(base); _b; _b = false) \
for (CGS_StrView name = {}; _b; _b = false) \
for (CGS__SplitForeachIter cgs__iter = cgs__split_foreach_begin(&cgs__base, &name, cgs__strv_1(delim)); !cgs__iter.done; cgs__split_foreach_next(&cgs__iter))

// @ API: cgs_join
// @ Synopsis:
//  CGS_Error cgs_join(mutstr_t dst, CGS_StrViewArray arr, anystr_t delim);
// @ Description:
//  Clears `dst`, then writes the strings in `arr` to it in order, with `delim` between each pair.
//  No `delim` is written before the first string or after the last. If `arr` is empty, `dst` is
//  left empty. The strings in `arr` and `delim` must not overlap `dst`.
// @ Return:
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
// @ Examples:
//  1.
//  CGS_DStr s = cgs_dstr_init();
//  cgs_join(&s, cgs_strv_arr("a", "b", "c"), ", ");
//  assert(cgs_equal(&s, "a, b, c"));
#define cgs_join(mutstr_dst, strv_arr, anystr_delim) \
cgs__join(cgs_writer_ptr(cgs__clear_and_return(cgs_mutstr_ref(mutstr_dst))), strv_arr, cgs__strv_1(anystr_delim))

// @ API: cgs_next_token
// @ Synopsis:
//  1. CGS_Result(CGS_StrView) cgs_next_token(CGS_StrView *walk, anystr_t delim_charset);
//  2. CGS_Result(CGS_StrView) cgs_next_token(CGS_ZStrView *walk, anystr_t delim_charset);
// @ Description:
//  1. Finds the next non-empty, maximal sequence of characters in `*walk` that contains no
//     characters found in `delim_charset`, and advances `*walk` to just past that sequence. The
//     delimiter ending the sequence, if any, is not consumed.
//  2. Same as (1), but `walk` points to a CGS_ZStrView.
// @ Return:
//  - `.err.ec`: CGS_OK if such a sequence is found, otherwise CGS_NOT_FOUND.
//  - `.val`: On CGS_OK, a CGS_StrView of that sequence.
#define cgs_next_token(strv_ptr, delim_set) \
_Generic(strv_ptr,                          \
    CGS_StrView* : cgs__next_token,         \
    CGS_ZStrView*: cgs__zstrv_next_token    \
)(strv_ptr, cgs__strv_1(delim_set))

// @ API: cgs_skip
// @ Synopsis:
//  1. CGS_ZStrView cgs_skip(zstr_t src, char delim);
//  2. CGS_StrView cgs_skip(anystr_t src, char delim);
//  3. void cgs_skip(CGS_StrView *walk, char delim);
//  4. void cgs_skip(CGS_ZStrView *walk, char delim);
// @ Description:
//  1. Skips the leading occurrences of `delim` in `src`. The result is null-terminated, like
//     `src`.
//  2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
//     the case only for a CGS_StrView.
//  3. Same as (2), but moves the view that `walk` points to instead of returning a new one.
//  4. Same as (3), but `walk` points to a CGS_ZStrView.
// @ Return:
//  1. A CGS_ZStrView of `src` after its leading occurrences of `delim`.
//  2. A CGS_StrView of `src` after its leading occurrences of `delim`.
//  3. None.
//  4. None.
// @ Examples:
//  1.
//  CGS_ZStrView s = cgs_skip("    hello world", ' ');
//  assert(cgs_equal(s, "hello world"));
//  2.
//  CGS_StrView walk = cgs_strv("    hello world");
//  cgs_skip(&walk, ' ');
//  assert(cgs_equal(walk, "hello world"));
#define cgs_skip(anystr_src, delim) \
_Generic(anystr_src, \
    CGS_StrView *: cgs__skip_walk(cgs__coerce(anystr_src, CGS_StrView*), delim), \
    CGS_ZStrView*: cgs__zstrv_skip_walk(cgs__coerce(anystr_src, CGS_ZStrView*), delim), \
    CGS_StrView  : cgs__skip(cgs__coerce(anystr_src, CGS_StrView), delim), \
    default      : cgs__zstrv_skip(cgs__zstrv_1(cgs__coerce_not3(anystr_src, CGS_StrView, CGS_StrView*, CGS_ZStrView*, CGS_ZStrView)), delim) \
)

// @ API: cgs_skip_any
// @ Synopsis:
//  1. CGS_ZStrView cgs_skip_any(zstr_t src, anystr_t charset);
//  2. CGS_StrView cgs_skip_any(anystr_t src, anystr_t charset);
//  3. void cgs_skip_any(CGS_StrView *walk, anystr_t charset);
//  4. void cgs_skip_any(CGS_ZStrView *walk, anystr_t charset);
// @ Description:
//  1. Skips the leading characters of `src` that are found in `charset`. The result is
//     null-terminated, like `src`.
//  2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
//     the case only for a CGS_StrView.
//  3. Same as (2), but moves the view that `walk` points to instead of returning a new one.
//  4. Same as (3), but `walk` points to a CGS_ZStrView.
// @ Return:
//  1. A CGS_ZStrView of `src` after its leading characters found in `charset`.
//  2. A CGS_StrView of `src` after its leading characters found in `charset`.
//  3. None.
//  4. None.
// @ Examples:
//  1.
//  CGS_ZStrView s = cgs_skip_any("\n\n    hello world", " \n");
//  assert(cgs_equal(s, "hello world"));
//  2.
//  CGS_StrView walk = cgs_strv("\n\n    hello world");
//  cgs_skip_any(&walk, " \n");
//  assert(cgs_equal(walk, "hello world"));
#define cgs_skip_any(anystr_src, delim_set) \
_Generic(anystr_src, \
    CGS_StrView *: cgs__skip_any_walk(cgs__coerce(anystr_src, CGS_StrView*), cgs__strv_1(delim_set)), \
    CGS_ZStrView*: cgs__zstrv_skip_any_walk(cgs__coerce(anystr_src, CGS_ZStrView*), cgs__strv_1(delim_set)), \
    CGS_StrView  : cgs__skip_any(cgs__coerce(anystr_src, CGS_StrView), cgs__strv_1(delim_set)), \
    default      : cgs__zstrv_skip_any(cgs__zstrv_1(cgs__coerce_not3(anystr_src, CGS_StrView, CGS_StrView*, CGS_ZStrView*, CGS_ZStrView)), cgs__strv_1(delim_set)) \
)

#define cgs__advance_macro_zstr(T, name, arg) \
T: cgs__zstrv_advance(cgs__zstrv_1(cgs__coerce(CGS__ARG1 arg, T)), CGS__ARG2 arg),

// TODO if the zstrv walk approach worked, let's replace this with it.

// @ API: cgs_advance
// @ Synopsis:
//  1. CGS_ZStrView cgs_advance(zstr_t src, unsigned int by);
//  2. CGS_StrView cgs_advance(anystr_t src, unsigned int by);
//  3. void cgs_advance(CGS_StrView *src, unsigned int by);
//  4. void cgs_advance(CGS_ZStrView *src, unsigned int by);
// @ Description:
//  1. Gets a view of `src` that starts `by` characters forward. The view is null-terminated, like
//     `src`. `by` must not be greater than the length of `src`.
//  2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
//     the case only for a CGS_StrView.
//  3. Same as (2), but moves the view that `src` points to instead of returning a new one.
//  4. Same as (3), but `src` is a CGS_ZStrView.
// @ Return:
//  1. A CGS_ZStrView of `src` that starts `by` characters forward.
//  2. A CGS_StrView of `src` that starts `by` characters forward.
//  3. None.
//  4. None.
// @ Examples:
//  1.
//  CGS_StrView s = cgs_strv("> command");
//  if (cgs_starts_with(s, "> "))
//    cgs_advance(&s, 2);
//  assert(cgs_equal(s, "command"));
//  2.
//  assert(cgs_equal(cgs_advance("> command", 2), "command"));
#define cgs_advance(src, by)                                                                                                              \
_Generic(src,                                                                                                                             \
    CGS_StrView*  : cgs__advance_walk(cgs__coerce((src), CGS_StrView*), by),                                                              \
    CGS_ZStrView* : cgs__zstrv_advance_walk(cgs__coerce((src), CGS_ZStrView*), by),                                                       \
    CGS_StrView   : cgs__advance(cgs__coerce((src), CGS_StrView), by),                                                                    \
    default       : cgs__zstrv_advance(cgs__zstrv_1(cgs__coerce_not3((src), CGS_StrView, CGS_ZStrView*, CGS_StrView*, CGS_ZStrView)), by) \
)

// @ API: cgs_starts_with_tokens
// @ Synopsis:
//  CGS_Result(unsigned) cgs_starts_with_tokens(anystr_t src, anystr_t delim_charset, ...anystr_t tokens);
// @ Description:
//  Checks whether `src` begins with the sequence `tokens`, allowing characters from
//  `delim_charset` to appear before and between them.
//
//  - Any number of delims, including none, may precede each token.
//  - Tokens are otherwise matched exactly (case-sensitive).
//  - A token that starts or ends with delims requires a boundary there. A boundary is one or more
//    delims in `src`, or the start or end of `src`. All the delims there are consumed.
//  - Requiring the same boundary twice has no effect, so "else", " ", "if" is the same as
//    "else ", "if".
// @ Return:
//  - `.err.ec`: CGS_OK if `src` begins with `tokens`, otherwise CGS_NOT_FOUND.
//  - `.val`: A length measured from the start of `src`:
//      - On CGS_OK, to the end of the match, excluding the delims consumed by a trailing boundary.
//      - On CGS_NOT_FOUND, to the end of the last token that did match (0 if none).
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
//  A delim at the start of the first token or the end of the last requires a boundary.
// @ Return:
//  - `.err.ec`: CGS_OK if a match is found, otherwise CGS_NOT_FOUND.
//  - `.val`:
//      - On CGS_OK, a view into `src` from the first to the last matched token, excluding the delims
//      consumed by a leading or trailing boundary.
//      - On CGS_NOT_FOUND, an empty view.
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
//  CGS_Error cgs_del(mutstr_t dst, unsigned int begin, unsigned int end);
// @ Description:
//  Erases the range [begin, end) of `dst`.
// @ Return:
//  - If `begin` or `end` is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is returned.
//  - If `begin` is greater than `end`, CGS_BAD_RANGE is returned.
//  - Otherwise, CGS_OK is returned.
//
//  Both errors are also checked with cgs_assert, which stops the program by default. They are only
//  returned if cgs_assert is defined in cgs.c to not stop it.
#define cgs_del(mutstr_dst, begin, end) \
cgs__fmutstr_ref_delete_range(cgs__fmutstr_ref(mutstr_dst), begin, end)

// @ API: cgs_fread_until, cgs_append_fread_until, cgs_fread_line, cgs_append_fread_line, cgs_read_until, cgs_append_read_until, cgs_read_line, cgs_append_read_line
// @ Synopsis:
//  1. CGS_Error cgs_fread_until(mutstr_t dst, FILE *stream, int delim);
//  2. CGS_Error cgs_append_fread_until(writer_t dst, FILE *stream, int delim);
//  3. CGS_Error cgs_fread_line(mutstr_t dst, FILE *stream);
//  4. CGS_Error cgs_append_fread_line(writer_t dst, FILE *stream);
//  5. CGS_Error cgs_read_until(mutstr_t dst, int delim);
//  6. CGS_Error cgs_append_read_until(writer_t dst, int delim);
//  7. CGS_Error cgs_read_line(mutstr_t dst);
//  8. CGS_Error cgs_append_read_line(writer_t dst);
// @ Description:
//  1. Clears `dst`. Reads from `stream` into `dst`, up to and including the first occurrence of
//     `delim`. `delim` is a byte value in [0, 255], or EOF to read to the end of the stream. If
//     writing to `dst` fails, for example because it has a fixed capacity and is full, reading
//     stops, and the rest of the stream, including the character that failed to be written,
//     stays in it.
//  2. Same as (1), but appends to `dst` without clearing it.
//  3. Same as (1), but `delim` is '\n'.
//  4. Same as (2), but `delim` is '\n'.
//  5. Same as (1), but reads from stdin.
//  6. Same as (2), but reads from stdin.
//  7. Same as (3), but reads from stdin.
//  8. Same as (4), but reads from stdin.
// @ Return:
//  - If `delim` is not EOF and the stream ends before it is found, CGS_NOT_FOUND is returned.
//  - If reading from the stream fails, CGS_IO_ERROR is returned.
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - If writing to any other writer fails, that error is returned.
//  - Otherwise, CGS_OK is returned.
#define cgs_fread_until(mutstr_dst, stream, delim) \
cgs_append_fread_until(cgs__clear_and_return(cgs_mutstr_ref(mutstr_dst)), (stream), (delim))

#define cgs_append_fread_until(mutstr_dst, stream, delim) \
cgs__append_fread_until(cgs_writer_ptr(mutstr_dst), stream, delim)

#define cgs_fread_line(mutstr_dst, stream) \
cgs_fread_until((mutstr_dst), (stream), '\n')

#define cgs_append_fread_line(mutstr_dst, stream) \
cgs_append_fread_until((mutstr_dst), (stream), '\n')

#define cgs_read_line(mutstr_dst) \
cgs_fread_line((mutstr_dst), stdin)

#define cgs_append_read_line(mutstr_dst) \
cgs_append_fread_line((mutstr_dst), stdin)

#define cgs_read_until(mutstr_dst, delim) \
cgs_fread_until((mutstr_dst), stdin, delim)

#define cgs_append_read_until(mutstr_dst, delim) \
cgs_append_fread_until((mutstr_dst), stdin, delim)

#define cgs__writer_impl_writer_types_fallthrough(writer_ty, writer) \
writer_ty: writer,

#define cgs__writer_impl(writer)                                             \
_Generic((typeof(writer)*)0,                                                 \
    CGS__T_WRITER_TYPES(cgs__writer_impl_writer_types_fallthrough, (writer)) \
    cgs__convert_to_writer_generic_associations(writer, CGS__EXPAND1)        \
)

// @ API: cgs_writer
// @ Synopsis:
//  1. CGS_<T>Writer cgs_writer(writer_t writer);
//  2. CGS_ChainWriter cgs_writer(writer_t a, writer_t b);
// @ Description:
//  1. Creates the writer object for `writer`, which can be any writer_t except a pointer to a
//     writer object. A writer object itself can also be passed, and is returned unchanged.
//  2. Creates a CGS_ChainWriter object that writes to both `a` and `b`.
// @ Return:
//  The writer object, returned by value. A pointer to it is a valid writer_t.
#define cgs_writer(writer, ...) \
__VA_OPT__( cgs__chain_writer(writer, __VA_ARGS__) ) \
CGS__IF_EMPTY(cgs__writer_impl(writer), __VA_ARGS__)

#define cgs__writer_ptr_impl_writer_types_fallthrough(writer_ty, writer) \
writer_ty*: writer,

#define cgs__writer_ptr_impl(writer) \
(CGS_Writer*)                        \
_Generic((typeof(writer)*)0,         \
    CGS__T_WRITER_TYPES(cgs__writer_ptr_impl_writer_types_fallthrough, (writer)) \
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

#define cgs__convert_to_writer_generic_associations(writer, macro)                                                                                                                                              \
    CGS_DStr**                               : macro((CGS_DStrWriter){.base = {.write = cgs__DStrWriter_write}, .dstr = cgs__coerce((writer), CGS_DStr*)}),                                                     \
    CGS_StrBuf**                             : macro((CGS_StrBufWriter){.base = {.write = cgs__StrBufWriter_write}, .strbuf = cgs__coerce((writer), CGS_StrBuf*)}),                                             \
    CGS_MutStrRef*                           : macro(cgs__mutstr_ref_to_writer(cgs__coerce((writer), CGS_MutStrRef))),                                                                                          \
    char(*)[sizeof(typeof(writer))]          : macro((CGS_CStrWriter){.base = {.write = cgs__CStrWriter_write}, .buf = {.cap = sizeof(typeof(writer)), .ptr = (char*) cgs__coerce((writer), char*)}}),          \
    unsigned char(*)[sizeof(typeof(writer))] : macro((CGS_CStrWriter){.base = {.write = cgs__CStrWriter_write}, .buf = {.cap = sizeof(typeof(writer)), .ptr = (char*) cgs__coerce((writer), unsigned char*)}}), \
    FILE**                                   : macro((CGS_FileWriter){.base = {.write = cgs__FileWriter_write}, .file = cgs__coerce((writer), FILE*)}),                                                         \
    unsigned int**                           : macro((CGS_LenPtrWriter){.base = {.write = cgs__LenPtrWriter_write}, .len = cgs__coerce((writer), unsigned int*)})                                               \

#define cgs__local_ref(...) \
(&(typeof(__VA_ARGS__)[]){__VA_ARGS__}[0])

#define cgs_len_writer() \
((CGS_LenWriter){.base = {.write = cgs__LenWriter_write}})

#define cgs__chain_writer(writer_1, writer_2) \
((CGS_ChainWriter){.base = {.write = cgs__ChainWriter_write}, .a = cgs__writer_ptr_impl(writer_1), .b = cgs__writer_ptr_impl(writer_2)})

// @ API: cgs_strv_arr_from
// @ Synopsis:
//  1. CGS_StrViewArray cgs_strv_arr_from(CGS_StrView arr[N]);
//  2. CGS_StrViewArray cgs_strv_arr_from(CGS_StrView *arr, unsigned int n);
// @ Description:
//  1. Creates a CGS_StrViewArray over `arr`, using N as the length.
//  2. Same as (1), but the length is `n`.
// @ Return:
//  The constructed CGS_StrViewArray. It is valid only as long as `arr` is.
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
//  CGS_StrViewArray cgs_strv_arr(...anystr_t strs);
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
//  1. Creates a string buffer over `cstr`, keeping its contents. The length is computed with
//     strlen, and the capacity is the size of the passed array. `cstr` must not be NULL, and it
//     must contain a null terminator within its capacity.
//  2. Same as (1), but the capacity is `n`.
//  3. Same as (1), but the capacity is the length of `cstr` + 1.
// @ Return:
//  The constructed CGS_StrBuf. It is valid only as long as `cstr` is.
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
//  1. Creates an empty string buffer over `buf` by setting its first byte to '\0'. The capacity
//     is the size of the passed array. `buf` must not be NULL.
//  2. Same as (1), but the capacity is `n`, which must not be 0.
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

#define cgs__cstr_to_buf_2(carr_or_ptr, cap_)                                     \
(                                                                                 \
    (void)_Generic(carr_or_ptr,                                                   \
        char(*)[sizeof(typeof(carr_or_ptr))]: 0,                                  \
        unsigned char(*)[sizeof(typeof(carr_or_ptr))]: 0,                         \
        char*: 0,                                                                 \
        unsigned char*: 0                                                         \
    ),                                                                            \
    (CGS_Buffer){.ptr = (char*) (carr_or_ptr), .cap = cgs__assert_not_zero(cap_)} \
)

// @ API: cgs_mutstr_ref
// @ Synopsis:
//  1. CGS_MutStrRef cgs_mutstr_ref(mutstr_t src);
//  2. CGS_MutStrRef cgs_mutstr_ref([unsigned] char *cstr, unsigned int cap);
// @ Description:
//  1. Creates a type-erased mutable reference to `src`.
//  If `src` is a CGS_DStr*, the reference can reallocate it, just as if the CGS_DStr* were passed
//  directly.
//  2. Same as (1) for `cstr`, but the capacity is `cap`, which must not be 0.
// @ Return:
//  A CGS_MutStrRef referring to the passed string. It is valid only as long as that string is.
#define cgs_mutstr_ref(mutstr, ...) \
CGS__JOIN(cgs__mutstr_ref, __VA_OPT__(2))((mutstr) __VA_OPT__(,) __VA_ARGS__)

#define cgs__mutstr_ref(mutstr)                                                                                                                   \
_Generic((typeof(mutstr)*){},                                                                                                                     \
    char**                                   : cgs__cstr_as_mutstr_ref,                                                                           \
    unsigned char**                          : cgs__ucstr_as_mutstr_ref,                                                                          \
    CGS_DStr**                               : cgs__dstr_ptr_as_mutstr_ref,                                                                       \
    CGS_StrBuf**                             : cgs__strbuf_ptr_as_mutstr_ref,                                                                     \
    CGS_MutStrRef*                           : cgs__mutstr_ref_as_mutstr_ref,                                                                     \
    char(*)[sizeof(typeof(mutstr))]          : cgs__buf_as_mutstr_ref,                                                                            \
    unsigned char(*)[sizeof(typeof(mutstr))] : cgs__buf_as_mutstr_ref                                                                             \
)(_Generic((typeof(mutstr)*){},                                                                                                                   \
    char(*)[sizeof(typeof(mutstr))]          : (CGS_Buffer){.ptr =         cgs__coerce((mutstr), char*),          .cap = sizeof(typeof(mutstr))}, \
    unsigned char(*)[sizeof(typeof(mutstr))] : (CGS_Buffer){.ptr = (char*) cgs__coerce((mutstr), unsigned char*), .cap = sizeof(typeof(mutstr))}, \
    default                                  : (mutstr)                                                                                           \
))

#define cgs__mutstr_ref2(carr_or_ptr, cap_) \
((CGS_MutStrRef){.ty = CGS__BUF_TY, .str.buf = cgs__cstr_to_buf(carr_or_ptr, cap_)})

// @ API: cgs_appender
// @ Synopsis:
//  CGS_MutStrRef cgs_appender(mutstr_t dst, CGS_AppenderState *state);
// @ Description:
//  Creates an initially empty string over the unused space at the end of `dst`. Writes to it go
//  directly into the buffer of `dst`. If `dst` has a `len` member, it is only updated once you
//  call cgs_commit_appender(dst, appender). The appender keeps its bookkeeping in `state`, a
//  CGS_AppenderState provided by the caller. If `dst` is a CGS_DStr*, writing to the appender
//  can reallocate it. Don't modify `dst` directly between creating the appender and committing it.
// @ Return:
//  A CGS_MutStrRef that writes into the tail of `dst`. It is valid only as long as both `dst` and
//  `state` are.
#define cgs_appender(mutstr_owner, appender_state) \
cgs__make_appender_mutstr_ref(cgs_mutstr_ref(mutstr_owner), (appender_state))

// @ API: cgs_commit_appender
// @ Synopsis:
//  CGS_Error cgs_commit_appender(mutstr_t dst, CGS_MutStrRef appender);
// @ Description:
//  Updates the length of `dst` to include what was written to `appender`, which must have been
//  created from `dst` by calling cgs_appender(dst, &state).
// @ Return:
//  Always CGS_OK.
#define cgs_commit_appender(mutstr_owner, appender) \
cgs__mutstr_ref_commit_appender(cgs_mutstr_ref(mutstr_owner), appender)

// @ API: cgs_strv
// @ Synopsis:
//  1. CGS_StrView cgs_strv(anystr_t src);
//  2. CGS_StrView cgs_strv(anystr_t src, unsigned int begin);
//  3. CGS_StrView cgs_strv(anystr_t src, unsigned int begin, unsigned int end);
// @ Description:
//  1. Creates a view of the whole of `src`.
//  2. Same as (1), but the view starts at index `begin`. `begin` must not be greater than the
//     length of `src`.
//  3. Same as (2), but the view covers the range [begin, end). `begin` must not be greater than
//     `end`, and `end` must not be greater than the length of `src`.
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
//  1. CGS_ZStrView cgs_zstrv(zstr_t src);
//  2. CGS_ZStrView cgs_zstrv(zstr_t src, unsigned int begin);
// @ Description:
//  1. Creates a view of the whole of `src`.
//  2. Same as (1), but the view starts at index `begin`. `begin` must not be greater than the
//     length of `src`.
// @ Return:
//  The constructed CGS_ZStrView. It is valid only as long as the data it views.
#define cgs_zstrv(zstr, ...) \
CGS__MACRO_OVERLOAD(cgs__zstrv, zstr __VA_OPT__(,) __VA_ARGS__)

#define cgs__zstrv_generic_assoc(T, name, arg) \
T: cgs__zstrv_##name##arg,

#define cgs__zstrv_1(zstr) \
_Generic(zstr, \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__zstrv_generic_assoc, 1) \
    CGS__INCOMPAT: 0 \
)(zstr)

#define cgs__zstrv_2(zstr, begin) \
_Generic(zstr, \
    CGS__T_NULL_TERMINATED_STRINGS(cgs__zstrv_generic_assoc, 2) \
    CGS__INCOMPAT: 0 \
)(zstr, begin)

// @ API: cgs_dstr_init
// @ Synopsis:
//  CGS_DStr cgs_dstr_init(unsigned int initial_cap = 0, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Creates an empty CGS_DStr with a capacity of `initial_cap`, or 1 if `initial_cap` is 0. The
//  capacity includes the null terminator. `allocator` is used for its allocations.
// @ Return:
//  The constructed CGS_DStr. Release it with cgs_dstr_deinit(&dstr) when done.
//  - On success, its `chars` is never NULL.
//  - If allocation fails, its `chars` is NULL and its length is 0.
#define cgs_dstr_init(...) \
__VA_OPT__(CGS__MACRO_OVERLOAD(cgs__dstr_init, __VA_ARGS__)) \
CGS__IF_EMPTY(cgs__dstr_init_0() __VA_OPT__(,) __VA_ARGS__)

#define cgs__dstr_init_0() \
cgs__dstr_init(1, cgs_get_default_allocator())

#define cgs__dstr_init_1(cap) \
cgs__dstr_init((cap), cgs_get_default_allocator())

#define cgs__dstr_init_2(cap, allocator) \
cgs__dstr_init((cap), (allocator))

// @ API: cgs_dstr_init_from
// @ Synopsis:
//  CGS_DStr cgs_dstr_init_from(anystr_t src, CGS_Allocator *allocator = cgs_get_default_allocator());
// @ Description:
//  Creates a dynamic string holding a copy of `src`, with a capacity of the length of `src` + 1.
//  `allocator` is used for its allocations.
// @ Return:
//  The constructed CGS_DStr. Release it with cgs_dstr_deinit(&dstr) when done.
//  - On success, its `chars` is never NULL, even if `src` is empty.
//  - If allocation fails, its `chars` is NULL and its length is 0.
#define cgs_dstr_init_from(anystr_src, ...) \
cgs__dstr_init_from(cgs__strv_1(anystr_src), CGS__VA_OR(cgs_get_default_allocator(), __VA_ARGS__))

// @ API: cgs_dstr_deinit
// @ Synopsis:
//  void cgs_dstr_deinit(CGS_DStr *dstr);
// @ Description:
//  Releases the memory of `dstr` using its allocator. Any views or references into it become
//  invalid.
// @ Return:
//  None.
#define cgs_dstr_deinit(dstr) \
cgs__dstr_deinit(dstr)

// @ API: cgs_dstr_shrink_to_fit
// @ Synopsis:
//  CGS_Error cgs_dstr_shrink_to_fit(CGS_DStr *dstr);
// @ Description:
//  Reallocates `dstr` so that its capacity is its length + 1. Any views into it become invalid.
// @ Return:
//  - If reallocation fails, CGS_ALLOC_ERROR is returned.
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
//  - If reallocation fails, CGS_ALLOC_ERROR is returned.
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

// @ API: cgs_tostr_many, cgs_append_tostr_many
// @ Synopsis:
//  1. void cgs_tostr_many(mutstr_t dst, ...T);
//  2. void cgs_append_tostr_many(writer_t dst, ...T);
// @ Description:
//  1. Clears `dst`. For each argument in order, invokes the tostr registered for its type,
//     appending to `dst`. Nothing is added between arguments. String arguments must not overlap
//     `dst`. Each argument can be of any type T that has a registered tostr, which includes the
//     integer types, float, double and all string types.
//  2. Same as (1), but without clearing `dst`.
// @ Return:
//  None.
#define cgs_append_tostr_many(writer_dst, ...) \
do \
{ \
    CGS_Writer *cgs__as_writer = cgs_writer_ptr(writer_dst); \
    (void)cgs__as_writer; \
    cgs__tostr_foreach_arg(__VA_ARGS__); \
} while(0)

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
(void*)&(typeof(((void)0,a))[]){(a)}[0]

#define cgs__as_ptr_elm(a) \
cgs__as_ptr(a),

#define cgs__tostr_p_func_elm(a) \
(CGS_Error(*)(CGS_Writer*, const void*, CGS_StrView))cgs__get_tostr_p_func(typeof(a)),

#define cgs__fmt_helper(fmt_func, writer, fmt, ...)                                                                   \
    __VA_OPT__(fmt_func(                                                                                              \
            writer,                                                                                                   \
            cgs__zstrv_1(fmt),                                                                                        \
            0 CGS__FOREACH(cgs__arg_count_each, __VA_ARGS__),                                                         \
            (const void*[]){CGS__FOREACH(cgs__as_ptr_elm, __VA_ARGS__)},                                              \
            (CGS_Error(*[])(CGS_Writer*, const void*, CGS_StrView)){CGS__FOREACH(cgs__tostr_p_func_elm, __VA_ARGS__)} \
        )                                                                                                             \
    )                                                                                                                 \
    CGS__IF_EMPTY(                                                                                                    \
        (fmt_func(cgs_writer_ptr(writer), cgs__zstrv_1(fmt), 0, NULL, NULL)),                                         \
        __VA_ARGS__                                                                                                   \
    )

// @ API: cgs_fmt, cgs_sprintf, cgs_sprintfln, cgs_appendf, cgs_appendfln, cgs_fprintf, cgs_fprintfln, cgs_printf, cgs_printfln
// @ Synopsis:
//  1. CGS_Error cgs_fmt(mutstr_t dst, zstr_t fmt, ...T);
//  2. CGS_Error cgs_sprintf(mutstr_t dst, zstr_t fmt, ...T);
//  3. CGS_Error cgs_sprintfln(mutstr_t dst, zstr_t fmt, ...T);
//  4. CGS_Error cgs_appendf(writer_t dst, zstr_t fmt, ...T);
//  5. CGS_Error cgs_appendfln(writer_t dst, zstr_t fmt, ...T);
//  6. CGS_Error cgs_fprintf(FILE *dst, zstr_t fmt, ...T);
//  7. CGS_Error cgs_fprintfln(FILE *dst, zstr_t fmt, ...T);
//  8. CGS_Error cgs_printf(zstr_t fmt, ...T);
//  9. CGS_Error cgs_printfln(zstr_t fmt, ...T);
// @ Description:
//  1. Clears `dst`, then writes `fmt` to it, replacing each format specifier with an argument
//     formatted by the tostr registered for its type. Arguments are counted from 0. String
//     arguments must not overlap `dst`.
//         - `%[]` formats the argument after the one formatted last, or argument 0 if none has been
//           formatted yet.
//         - `%[idx]` formats argument `idx`.
//         - `%[(spec)]` and `%[idx(spec)]` also pass `spec` to the tostr of the argument. `spec` may
//           contain parentheses as long as they are balanced.
//         - `%%` writes a single '%'.
//  2. Alias for (1).
//  3. Same as (1), but then appends '\n'.
//  4. Same as (1), but without clearing `dst`.
//  5. Same as (4), but then appends '\n'.
//  6. Same as (4), but `dst` is a `FILE*`.
//  7. Same as (5), but `dst` is a `FILE*`.
//  8. Same as (6), but writes to stdout.
//  9. Same as (7), but writes to stdout.
// @ Return:
//  `fmt` is processed from left to right, and processing stops at the first error, which is
//  returned. What was written before the error stays in `dst`. The possible errors are:
//  - If writing to `dst` or a tostr fails, that error.
//  - If `fmt` is malformed, CGS_BAD_FORMAT.
//  - If `%[idx]` refers to an argument that was not passed, CGS_INDEX_OUT_OF_BOUNDS.
//  - If `%[]` is used after the last argument was formatted, CGS_NOT_ENOUGH_ARGS.
//  - If no format specifier in `fmt` has an index and not every argument was formatted,
//    CGS_TOO_MANY_ARGS. This is only checked once all of `fmt` has been processed.
//
//  The last four are also checked with cgs_assert, which stops the program by default. They are
//  only returned if cgs_assert is defined in cgs.c to not stop it.
//
//  If no error occurs, CGS_OK is returned.
// @ Examples:
//  1.
//  CGS_DStr s = cgs_dstr_init();
//  cgs_fmt(&s, "%[] + %[] = %[1] + %[0]", 1, 2);
//  assert(cgs_equal(&s, "1 + 2 = 2 + 1"));
#define cgs_fmt(mutstr_dst, fmt, ...) \
cgs__fmt_helper(cgs__append_fmt, cgs_writer_ptr(cgs__clear_and_return(cgs__mutstr_ref(mutstr_dst))), fmt, __VA_ARGS__)

#define cgs_appendf(writer_dst, fmt, ...) \
cgs__fmt_helper(cgs__append_fmt, cgs_writer_ptr(writer_dst), fmt, __VA_ARGS__)

#define cgs_appendfln(writer_dst, fmt, ...) \
cgs__fmt_helper(cgs__appendln_fmt_, cgs_writer_ptr(writer_dst), fmt, __VA_ARGS__)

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
cgs__fmt_helper(cgs__appendln_fmt_, cgs_writer_ptr(cgs__clear_and_return(cgs__mutstr_ref(mutstr_dst))), fmt, __VA_ARGS__)

// @ API: cgs_asprintf
// @ Synopsis:
//  1. CGS_DStr cgs_asprintf(zstr_t fmt, ...T);
//  2. CGS_DStr cgs_asprintf(CGS_Allocator *allocator, zstr_t fmt, ...T);
// @ Description:
//  1. Creates a CGS_DStr using the default allocator and formats `fmt` into it, as cgs_fmt does.
//     Any error from formatting is discarded. To detect errors, call cgs_fmt on a CGS_DStr
//     instead.
//  2. Same as (1), but `allocator` is used for the CGS_DStr's allocations.
// @ Return:
//  The constructed CGS_DStr. Release it with cgs_dstr_deinit(&dstr) when done.
//  - On success, its `chars` is never NULL, even if the result is empty.
//  - If the initial allocation fails, its `chars` is NULL and its length is 0.
//  - If a later error occurs, including a failed reallocation, it holds what was formatted
//    before the error.
#define cgs_asprintf(allocator_or_fmt, ...)                                                                                                               \
cgs__fmt_helper(                                                                                                                                          \
    _Generic(allocator_or_fmt, CGS_Allocator*: cgs__asprintf_with_allocator, default: cgs__asprintf),                                                     \
    cgs_writer_ptr(cgs__local_ref(                                                                                                                        \
        cgs_dstr_init(0, _Generic(allocator_or_fmt, CGS_Allocator*: cgs__coerce((allocator_or_fmt), CGS_Allocator*), default: cgs_get_default_allocator())) \
    )),                                                                                                                                                   \
    _Generic(allocator_or_fmt, CGS_Allocator*: (CGS__asprintf_fmt_arg(allocator_or_fmt, __VA_ARGS__)), default: cgs__coerce_not(allocator_or_fmt, CGS_Allocator*, CGS_StrView)),      \
    __VA_ARGS__                                                                                                                                           \
)

// if allocator:
//  if __VA_ARGS__ empty: error
//  if __VA_ARGS__ not empty: use ARG1 as fmt
#define CGS__asprintf_fmt_arg(allocator, ...) \
__VA_OPT__(CGS__ARG1(__VA_ARGS__)) \
CGS__IF_EMPTY( \
    (cgs__static_assertx(_Generic(allocator, CGS_Allocator*: 0, default: 1), "Missing `const char *fmt` argument"), \
    cgs__coerce_not(allocator, CGS_Allocator*, CGS_StrView)), \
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
//     is one of 'd', 'x', 'X', 'o' or 'b'. For float and double, it is one of 'f', 'F', 'e', 'E',
//     'g', 'G', 'a' or 'A'.
//  2. Same as (1), but only for float and double, using `precision`.
// @ Return:
//  An object holding the number and, for float and double, the precision. The conversion
//  character is part of its type. It can be passed wherever a type with a tostr is accepted.
#define cgs_nfmt(x, fmt_chr, ...) \
( \
    cgs__static_assertx( (CGS__IS_FLOATING(x) && (fmt_chr == 'f' || fmt_chr == 'g' || fmt_chr == 'e' || fmt_chr == 'a' || fmt_chr == 'F' || fmt_chr == 'G' || fmt_chr == 'E' || fmt_chr == 'A')  ) || (CGS__IS_INTEGER(x) && (fmt_chr == 'd' || fmt_chr == 'x' || fmt_chr == 'o' || fmt_chr == 'b' || fmt_chr == 'X')), "Incorrect formatting char for the type"), \
    cgs__static_assertx((CGS__IS_FLOATING(x) || (1 __VA_OPT__(-1))), "nfmt integers dont take a third parameter"), \
    _Generic((x), \
        CGS__INTEGER_TYPES(CGS__INTEGER_FMT_GENERIC_ASSOCIATIONS, (x, fmt_chr)) \
        CGS__FLOATING_TYPES(CGS__FLOATING_FMT_GENERIC_ASSOC, (x, fmt_chr __VA_OPT__(,) __VA_ARGS__), CGS__FLOATING_FMT_LAST_GENERIC_ASSOC) \
    ) \
)

// @ Type: cgs_nfmt_t
// @ Description:
//  Refers to the type returned by cgs_nfmt for a number of type T and the conversion character
//  `fmt_char`. The conversion character is part of the type, so `fmt_char` must be a compile-time
//  constant.
#define cgs_nfmt_t(ty, fmt_chr) \
typeof(cgs_nfmt((ty)0, fmt_chr))

// @ API: cgs_arrfmt
// @ Synopsis:
//  1. CGS_ArrayFmt cgs_arrfmt(T *arr, unsigned int nb);
//  2. CGS_ArrayFmt cgs_arrfmt(T *arr, unsigned int nb, anystr_t open, anystr_t close, anystr_t separator, anystr_t trailing_separator = "");
// @ Description:
//  1. Wraps the first `nb` elements of `arr` so that its tostr formats them using the tostr
//     of T. The output is enclosed in "{" and "}", with ", " between elements.
//  2. Same as (1), but uses `open`, `close` and `separator`. `trailing_separator` is written
//     after the last element, before `close`.
// @ Return:
//  A CGS_ArrayFmt. It refers to the elements and strings, so it is valid only as long as they
//  are. It can be passed wherever a type with a tostr is accepted.
#define cgs_arrfmt(array, nb, ...)       \
CGS__IF_EMPTY(cgs__arrfmt_, __VA_ARGS__) \
__VA_OPT__(cgs__arrfmt_2)                \
(array, nb __VA_OPT__(,) __VA_ARGS__)

#define cgs__arrfmt_(array_, nb_)                            \
((CGS_ArrayFmt){                                             \
    .array = (array_),                                       \
    .nb = (nb_),                                             \
    .elm_size = sizeof((array_)[0]),                         \
    .elm_tostr = cgs__get_tostr_p_func(typeof((array_)[0])), \
    .open = cgs__strv_1("{"),                                \
    .close = cgs__strv_1("}"),                               \
    .separator = cgs__strv_1(", "),                          \
    .trailing_separator = cgs__strv_1("")                    \
})

#define cgs__arrfmt_2(array_, nb_, open_, close_, seperator_, ...) \
((CGS_ArrayFmt){                                                   \
    .array = (array_),                                             \
    .nb = (nb_),                                                   \
    .elm_size = sizeof((array_)[0]),                               \
    .elm_tostr = cgs__get_tostr_p_func(typeof((array_)[0])),       \
    .open = cgs__strv_1(open_),                                    \
    .close = cgs__strv_1(close_),                                  \
    .separator = cgs__strv_1(seperator_),                          \
    .trailing_separator = cgs__strv_1(CGS__VA_OR("", __VA_ARGS__)) \
})

// @ API: cgs_alignfmt
// @ Synopsis:
//  CGS_AlignFmt cgs_alignfmt(T obj, align_mode, unsigned int width, char fill_char = ' ');
// @ Description:
//  Wraps `obj` so that its tostr formats it using the tostr of T, aligned within a field of
//  `width` characters and padded with `fill_char`. `align_mode` must be one of LEFT, RIGHT or
//  CENTER.
// @ Return:
//  An object with a registered tostr. It holds a pointer to a local copy of `obj`, so it is
//  valid only until the end of the current scope.
#define cgs_alignfmt(obj_, align_mode_, width_, ...) \
((CGS_AlignFmt){                                     \
    .obj = cgs__as_ptr(obj_),                        \
    .tostr_p = cgs__get_tostr_p_func(typeof(obj_)),  \
    .align_mode = CGS_ALIGN_##align_mode_,           \
    .width = width_,                                 \
    .fill_char = CGS__VA_OR(' ', __VA_ARGS__)        \
})

// @ API: cgs_repeatfmt
// @ Synopsis:
//  CGS_RepeatFmt cgs_repeatfmt(T obj, unsigned int n);
// @ Description:
//  Wraps `obj` so that its tostr formats it `n` times in a row using the tostr of T.
// @ Return:
//  An object with a registered tostr. It holds a pointer to a local copy of `obj`, so it is
//  valid only until the end of the current scope.
#define cgs_repeatfmt(obj_, n_) \
((CGS_RepeatFmt){ \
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
CGS_AlignFmt             : cgs__alignfmt_tostr,              \
CGS_RepeatFmt            : cgs__repeatfmt_tostr,             \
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
CGS_AlignFmt              : cgs__alignfmt_tostr_p,              \
CGS_RepeatFmt             : cgs__repeatfmt_tostr_p,             \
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

// @ API: cgs_tostr, cgs_append_tostr, cgs_appendln_tostr, cgs_fwrite_tostr, cgs_fwriteln_tostr,
//  cgs_write_tostr, cgs_writeln_tostr
// @ Synopsis:
//  1. CGS_Error cgs_tostr(mutstr_t dst, T src);
//  2. CGS_Error cgs_append_tostr(writer_t dst, T src);
//  3. CGS_Error cgs_appendln_tostr(writer_t dst, T src);
//  4. CGS_Error cgs_fwrite_tostr(FILE *dst, T src);
//  5. CGS_Error cgs_fwriteln_tostr(FILE *dst, T src);
//  6. CGS_Error cgs_write_tostr(T src);
//  7. CGS_Error cgs_writeln_tostr(T src);
// @ Description:
//  1. Clears `dst`, then invokes the tostr registered for the type of `src`, appending to `dst`.
//     If `src` is a string, it must not overlap `dst`.
//  2. Same as (1), but without clearing `dst`.
//  3. Same as (2), but then appends '\n'.
//  4. Same as (2), but `dst` is a FILE*.
//  5. Same as (3), but `dst` is a FILE*.
//  6. Same as (4), but writes to stdout.
//  7. Same as (5), but writes to stdout.
// @ Return:
//  The error returned by the tostr of `src`. It includes errors from writing to the destination
//  only if the tostr propagates them.
#define cgs_tostr(dst, src) \
cgs__get_tostr_func(typeof(src))(cgs_writer_ptr(cgs__clear_and_return(cgs_mutstr_ref(dst))), (src), (CGS_StrView){})

#define cgs_append_tostr(dst, src) \
cgs__get_tostr_func(typeof(src))(cgs_writer_ptr(dst), (src), (CGS_StrView){})

#define cgs_appendln_tostr(dst, src) \
cgs__invoke_appendln_tostr(cgs_writer_ptr(dst), cgs__as_ptr(src), cgs__get_tostr_p_func(typeof(src)))

// @ API: cgs_has_tostr
// @ Synopsis:
//  bool cgs_has_tostr(typename T);
// @ Description:
//  Checks whether a tostr is registered for the type T.
// @ Return:
//  `true` if T has a registered tostr, `false` otherwise.
#define cgs_has_tostr(ty) \
(!cgs__has_type(cgs__get_tostr_func_with_default(typeof(ty)), cgs__tostr_fail))

#define cgs_tostr_p(dst, srcp) \
cgs__get_tostr_p_func(typeof(*(srcp)))(cgs_writer_ptr(dst), (srcp), (CGS_StrView){})

// @ API: cgs_tostr_len
// @ Synopsis:
//  unsigned int cgs_tostr_len(T src);
// @ Description:
//  Invokes the tostr registered for the type of `src` to measure its output, without writing it
//  anywhere.
// @ Return:
//  The length that would have been written.
#define cgs_tostr_len(src) \
cgs__invoke_tostr_len((CGS_Error(*)(CGS_Writer*,const void*, CGS_StrView)) cgs__get_tostr_p_func(typeof(src)), cgs__as_ptr(src))

#define cgs_tostr_p_len(srcp) \
cgs__invoke_tostr_len((CGS_Error(*)(CGS_Writer*,const void*, CGS_StrView)) cgs__get_tostr_p_func(typeof(*(srcp))), (srcp))

#define CGS__DECL_TOSTR_FUNC(n) \
typedef typeof(CGS__ARG1(CGS_ADD_TOSTR)) cgs__tostr_type_##n; \
static inline CGS_Error cgs__tostr_func_##n (CGS_Writer *dst, cgs__tostr_type_##n obj, CGS_StrView fmt_arg) \
{ \
    _Static_assert(cgs__has_type(CGS__ARG2(CGS_ADD_TOSTR), typeof(CGS_Error(*)(CGS_Writer*, cgs__tostr_type_##n, CGS_StrView))), "tostr functions must have signature `CGS_Error(CGS_Writer *dst, T src, CGS_StrView fmt_arg)`"); \
    return CGS__ARG2(CGS_ADD_TOSTR) (dst, obj, fmt_arg); \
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

CGS_API unsigned int cgs__cstr_cap(const char *s);
CGS_API unsigned int cgs__ucstr_cap(const unsigned char *s);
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
CGS_API CGS_Error cgs__dstr_shrink_to_fit(CGS_DStr *dstr);
CGS_API CGS_Error cgs__dstr_ensure_cap(CGS_DStr *dstr, unsigned int at_least);

CGS_API CGS_Error cgs__strv_arr_join(CGS_MutStrRef dst, CGS_StrViewArray strs, CGS_StrView delim);

CGS_API CGS_Result(CGS_StrView) cgs__next_token(CGS_StrView *base, CGS_StrView delim_set);
CGS_API CGS_Result(CGS_StrView) cgs__zstrv_next_token(CGS_ZStrView *base, CGS_StrView delim_set);

CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_StrView  cgs__skip(CGS_StrView src, char delim);
CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_StrView  cgs__skip_any(CGS_StrView src, CGS_StrView delim_set);
CGS_API void         cgs__skip_walk(CGS_StrView *src, char delim);
CGS_API void         cgs__skip_any_walk(CGS_StrView *src, CGS_StrView delim_set);
CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_ZStrView cgs__zstrv_skip(CGS_ZStrView src, char delim);
CGS__NODISCARD("discarding the skipped view")
CGS_API CGS_ZStrView cgs__zstrv_skip_any(CGS_ZStrView src, CGS_StrView delim_set);
CGS_API void         cgs__zstrv_skip_walk(CGS_ZStrView *src, char delim);
CGS_API void         cgs__zstrv_skip_any_walk(CGS_ZStrView *src, CGS_StrView delim_set);

CGS_API CGS_Result(unsigned)    cgs__starts_with_tokens(CGS_StrView src, CGS_StrView delim_set, CGS_StrViewArray tokens);
CGS_API CGS_Result(CGS_StrView) cgs__find_tokens       (CGS_StrView src, CGS_StrView delim_set, CGS_StrViewArray tokens);

CGS_API CGS_StrView  cgs__advance           (CGS_StrView src, unsigned int by);
CGS_API CGS_ZStrView cgs__zstrv_advance     (CGS_ZStrView src, unsigned int by);
CGS_API void         cgs__advance_walk      (CGS_StrView *src, unsigned int by);
CGS_API void         cgs__zstrv_advance_walk(CGS_ZStrView *src, unsigned int by);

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

CGS_API CGS_Error            cgs__dstr_putc(CGS_DStr *dst, char c);
CGS_API CGS_Error            cgs__dstr_copy(CGS_DStr *dstr, CGS_StrView src);
CGS_API CGS_Result(unsigned) cgs__dstr_replace(CGS_DStr *dstr, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__dstr_replace_first(CGS_DStr *dstr, CGS_StrView target, CGS_StrView replacement);
CGS_API CGS_Error            cgs__dstr_replace_range(CGS_DStr *dstr, unsigned int begin, unsigned int end, CGS_StrView replacement);

CGS__NODISCARD("str_split returns a heap allocated array")
CGS_API CGS_StrViewArray      cgs__strv_split(CGS_StrView str, CGS_StrView delim, CGS_Allocator* allocator);
CGS_API CGS_Error             cgs__strv_split_iter(CGS_StrView str, CGS_StrView delim, bool(*cb)(CGS_StrView found, void *ctx), void *ctx);
CGS_API CGS__SplitForeachIter cgs__split_foreach_begin(CGS_StrView *base, CGS_StrView *view, CGS_StrView delim);
CGS_API void                  cgs__split_foreach_next(CGS__SplitForeachIter *iter);

CGS_API CGS_Error cgs__join(CGS_Writer *dst, CGS_StrViewArray arr, CGS_StrView delim);

CGS_API CGS_StrViewArray cgs__strv_arr_from(const CGS_StrView *carr, unsigned int nb);

CGS_API bool                 cgs__equal(CGS_StrView str1, CGS_StrView str2);
CGS_API CGS_Result(unsigned) cgs__find(CGS_StrView hay, CGS_StrView needle);
CGS_API unsigned int         cgs__count(CGS_StrView hay, CGS_StrView needle);
CGS_API CGS_StrView          cgs__trim_view(CGS_StrView str);
CGS_API CGS_Error            cgs__trim(CGS__FixedMutStrRef str);
CGS_API CGS_StrView          cgs__cspn(CGS_StrView src, CGS_StrView charset);
CGS_API CGS_StrView          cgs__spn(CGS_StrView src, CGS_StrView charset);
CGS_API bool                 cgs__strv_starts_with(CGS_StrView hay, CGS_StrView needle);
CGS_API bool                 cgs__strv_ends_with(CGS_StrView hay, CGS_StrView needle);

CGS_API CGS_Error cgs__map_chars(CGS__FixedMutStrRef str, bool(*map)(char *c,void *arg), void *arg);
CGS_API CGS_Error cgs__tolower(CGS__FixedMutStrRef str);
CGS_API CGS_Error cgs__toupper(CGS__FixedMutStrRef str);

CGS_API CGS_Error cgs__append_fread_until(CGS_Writer *dst, FILE *stream, int delim);

CGS_API unsigned int cgs__fprint_strv(FILE *stream, CGS_StrView str);
CGS_API unsigned int cgs__fprintln_strv(FILE *stream, CGS_StrView str);

CGS_API CGS_Error cgs__append_fmt(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));
CGS_API CGS_Error cgs__appendln_fmt_(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));
CGS_API CGS_DStr cgs__asprintf(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));
CGS_API CGS_DStr cgs__asprintf_with_allocator(CGS_Writer *dst, CGS_ZStrView fmt, unsigned int nargs, const void **objs, CGS_Error(*tostr_p_funcs[])(CGS_Writer*, const void*, CGS_StrView));

CGS_API CGS_MutStrRefWriter cgs__mutstr_ref_to_writer(CGS_MutStrRef ref);

CGS_API unsigned int cgs__assert_not_zero(unsigned int n);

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

CGS_API CGS_Error cgs__error_tostr     (CGS_Writer *dst, CGS_Error     obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__arrayfmt_tostr  (CGS_Writer *dst, CGS_ArrayFmt  obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__alignfmt_tostr  (CGS_Writer *dst, CGS_AlignFmt  obj, CGS_StrView fmt_arg);
CGS_API CGS_Error cgs__repeatfmt_tostr (CGS_Writer *dst, CGS_RepeatFmt obj, CGS_StrView fmt_arg);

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
CGS_API CGS_Error cgs__DStrWriter_write          (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__StrBufWriter_write        (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__CStrWriter_write          (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__FileWriter_write          (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__LenWriter_write           (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__LenPtrWriter_write        (CGS_Writer *dst, CGS_StrView str);
CGS_API CGS_Error cgs__ChainWriter_write         (CGS_Writer *dst, CGS_StrView str);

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

#ifdef CGS_ADD_TOSTR

_Static_assert(cgs__has_type(cgs__get_tostr_func_with_default(CGS__ARG1(CGS_ADD_TOSTR)), cgs__tostr_fail), "Type already has a tostr");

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

    #undef CGS_ADD_TOSTR

#endif

#if defined(CGS_IMPL)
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

static const unsigned long long cgs__ten_pows_ull[] = {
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

static const char cgs__byte_to_hex[][2] = {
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

static const char cgs__byte_to_heX[][2] = {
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
    if (cap != 0)
    {
        CGS_Allocation allocation = cgs_alloc(allocator, unsigned char, cap);
        ret.chars                 = allocation.ptr;
        ret.cap                   = (unsigned int)allocation.n;

        if (ret.chars != NULL && ret.cap != 0)
        {
            ret.chars[0] = '\0';
        }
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
    if (str1.len == 0)
        return str2.len == 0; // passing NULL to memcmp is UB, even if 0 bytes. But CGS allows strings to be NULL if len is 0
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
            if (cgs__strv_starts_with(rem, delim))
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

CGS_API CGS_Result(CGS_StrView) cgs__next_token(CGS_StrView *base, CGS_StrView delim_set)
{
    CGS_StrView rest = cgs__skip_any(*base, delim_set);
    *base            = rest;

    if (rest.len == 0)
    {
        return (CGS_Result(CGS_StrView)) {.val = rest, .err = {CGS_NOT_FOUND}};
    }

    CGS_StrView tok = cgs__cspn(*base, delim_set);

    base->chars += tok.len;
    base->len -= tok.len;

    return (CGS_Result(CGS_StrView)) {.val = tok};
}

CGS_API CGS_Result(CGS_StrView) cgs__zstrv_next_token(CGS_ZStrView *base, CGS_StrView delim_set)
{
    CGS_StrView basev = {base->chars, base->len};
    CGS_Result(CGS_StrView) res = cgs__next_token(&basev, delim_set);
    *base = (CGS_ZStrView){basev.chars, basev.len};
    return res;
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

CGS_API CGS_StrView cgs__advance(CGS_StrView src, unsigned int by)
{
    cgs__advance_walk(&src, by);
    return src;
}

CGS_API CGS_ZStrView cgs__zstrv_advance(CGS_ZStrView src, unsigned int by)
{
    cgs__zstrv_advance_walk(&src, by);
    return src;
}

CGS_API void cgs__advance_walk(CGS_StrView *src, unsigned int by)
{
    cgs_assert(src->len >= by);
    src->chars += by;
    src->len -= by;
}

CGS_API void cgs__zstrv_advance_walk(CGS_ZStrView *src, unsigned int by)
{
    cgs_assert(src->len >= by);
    src->chars += by;
    src->len -= by;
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

            cgs__advance_walk(&tok, leading_delims);
            unsigned int trailing_delims = cgs__spn_r(tok, delim_set).len;
            tok.len -= trailing_delims;
            if (!cgs__strv_starts_with(src, tok))
            {
                err.ec = CGS_NOT_FOUND;
                break;
            }

            cgs__advance_walk(&src, tok.len);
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

    cgs__advance_walk(&first, leading_delims);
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

        cgs__advance_walk(&src, 1);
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
                    return (CGS_Result(unsigned)){.val = replace_count, .err.ec = CGS_ALLOC_ERROR};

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

    dstr->chars[dstr->len] = '\0';

out:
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

CGS_API CGS_StrView cgs__cspn(CGS_StrView src, CGS_StrView charset)
{
    if (charset.len == 1)
    {
        char *found = (char *)memchr(src.chars, charset.chars[0], src.len);
        if (found)
        {
            return (CGS_StrView) {
                .chars = src.chars,
                .len   = (unsigned int)(found - src.chars),
            };
        }
        else
        {
            return src;
        }
    }

    for (unsigned int i = 0; i < src.len; i++)
    {
        if (memchr(charset.chars, src.chars[i], charset.len))
        {
            return (CGS_StrView) {
                .chars = src.chars,
                .len   = i,
            };
        }
    }

    return src;
}

CGS_API CGS_StrView cgs__spn(CGS_StrView src, CGS_StrView charset)
{
    for (unsigned int i = 0; i < src.len; i++)
    {
        if (memchr(charset.chars, src.chars[i], charset.len) == NULL)
        {
            return (CGS_StrView) {
                .chars = src.chars,
                .len   = i,
            };
        }
    }

    return src;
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

CGS_API bool cgs__strv_starts_with(CGS_StrView hay, CGS_StrView needle)
{
    if (needle.len == 0)
        return true;
    if (hay.len == 0)
        return false;
    return (needle.len <= hay.len) && (memcmp(hay.chars, needle.chars, needle.len) == 0);
}

CGS_API bool cgs__strv_ends_with(CGS_StrView hay, CGS_StrView needle)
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
    CGS_Error err2 = cgs__invoke_writer(chain_writer->b, str);

    return err1.ec == CGS_OK ? err2 : err1;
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
                            return err;
                    }

                    if (fmt_walk[0] != ']')
                        return (CGS_Error) {CGS_BAD_FORMAT};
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
        return (CGS_Error) {CGS_TOO_MANY_ARGS};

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

#endif // CGS_IMPL
#undef CGS_IMPL
