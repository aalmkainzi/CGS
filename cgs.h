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

#define cgs__coerce_not2(expr, not1, not2, fallback_ty) \
_Generic(expr, \
    not1: (fallback_ty){}, \
    not2: (fallback_ty){}, \
    default: expr \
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

// HACK
#define CGS__T_ALL_STRINGS2(macro, arg) \
    macro(CGS_DStr*              , arg) \
    macro(CGS_StrBuf*            , arg) \
    macro(CGS_MutStrRef          , arg) \
    macro(char*                  , arg) \
    macro(unsigned char*         , arg) \
    macro(const char*            , arg) \
    macro(const unsigned char*   , arg) \
    macro(CGS_ZStrView           , arg) \
    macro(CGS_DStr               , arg) \
    macro(CGS_StrBuf             , arg) \
    macro(const CGS_DStr*        , arg) \
    macro(const CGS_StrBuf*      , arg) \
    macro(CGS_StrView            , arg)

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
//
//  ```c++
//  CGS_Error tostr(CGS_Writer *dst, T obj, CGS_StrView spec);
//  ```
//
//  `spec` is the text in the parentheses of a format specifier such as `%[(spec)]`. If there is
//  none, it is a view with NULL chars and length 0. The error the tostr returns is passed on to
//  the caller, so it should return any error from writing to `dst`.
//
//  To make a type a valid stringable_t, declare its tostr, define `CGS_ADD_TOSTR` as the type and
//  its tostr separated by a comma, for example `Point, point_tostr`, then include cgs.h, again
//  if it was already included.
//
//  By default, these types are stringable_t:
//  - anystr_t
//  - All standard integer types. char and unsigned char are written as characters, not decimals.
//  - bool ("true" and "false")
//  - float and double (using `%g` formatting)
//  - cgs_nfmt_t
//  - CGS_ArrayFmt
//  - CGS_AlignFmt
//  - CGS_RepeatFmt
//  - CGS_Error. Written as its code's name without the `CGS_` prefix (e.g. `"ALLOC_ERROR"`).
//
//  Built-in types accept no spec.
// @ Examples:
//  1.
//  #include "cgs.h"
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
//      Point p = {1, 2};
//      cgs_printfln("%[]", p); // prints "(1, 2)"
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
//  A view into part of another string. Not guaranteed to be null-terminated. A source view must
//  lie entirely inside or entirely outside a mutable string passed to the same function.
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

typedef enum CGS__ErrorCode : unsigned char
{
#define CGS__PREPEND(e) CGS_##e,

    CGS__ERROR_NAMES(CGS__PREPEND)

#undef CGS__PREPEND
} CGS__ErrorCode;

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
//
//  CGS_INDEX_OUT_OF_BOUNDS, CGS_BAD_RANGE, CGS_ALIASING_ERROR, CGS_BAD_FORMAT,
//  CGS_NOT_ENOUGH_ARGS and CGS_TOO_MANY_ARGS are also checked with `cgs_assert`, which calls
//  assert by default and so stops the program. They are only returned if `cgs_assert` is
//  defined in cgs.c to not stop it.
typedef struct CGS_Error
{
    CGS__ErrorCode ec;
} CGS_Error;

// @ Type: CGS_Writer
// @ Description:
//  The type-erased form of a writer_t object. It is a struct with a single member, the write
//  callback, which receives all data written to the writer:
//
//  ```c++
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
//  A writer that forwards everything written to it to two other writers, `a` and `b`. A pointer
//  to it is a valid writer_t. If writing to `a` fails, `b` is not written to and the error is
//  returned.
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
//  A user-defined writer. Set `base` to a CGS_Writer holding a write callback, and `ctx` to
//  any data the callback needs. A pointer to a CGS_CustomWriter is a valid writer_t.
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

typedef struct CGS_Matcher
{
    enum
    {
        cgs__one,
        cgs__zero_or_one,
        cgs__one_or_more,
        cgs__zero_or_more,
    } count;

    bool (*matchf)(struct CGS_Matcher *m, CGS_StrView *walk);
} CGS_Matcher;

typedef struct CGS__GroupMatcher
{
    CGS_Matcher base;
    CGS_Matcher **m;
    unsigned int nm;
} CGS__GroupMatcher;

typedef struct CGS__CaptureMatcher
{
    CGS_Matcher base;
    CGS_StrView *capture;

    CGS_Matcher **m;
    unsigned int nm;
} CGS__CaptureMatcher;

typedef struct CGS__OrMatcher
{
    CGS_Matcher base;
    CGS_Matcher **m;
    unsigned int nm;
} CGS__OrMatcher;

typedef struct CGS__StrViewMatcher
{
    CGS_Matcher base;
    CGS_StrView sv;
} CGS__StrViewMatcher;

typedef struct CGS__CharMatcher
{
    CGS_Matcher base;
    CGS_StrView charset;
} CGS__CharMatcher;

typedef struct CGS__NotCharMatcher
{
    CGS_Matcher base;
    CGS_StrView charset;
} CGS__NotCharMatcher;

typedef struct CGS__CustomMatcher
{
    CGS_Matcher base;
    void *ctx;
} CGS__CustomMatcher;

#define CGS__T_MATCHERS(macro, arg) \
macro(CGS_Matcher        , arg)     \
macro(CGS__GroupMatcher  , arg)     \
macro(CGS__OrMatcher     , arg)     \
macro(CGS__CaptureMatcher, arg)     \
macro(CGS__StrViewMatcher, arg)     \
macro(CGS__CharMatcher   , arg)     \
macro(CGS__NotCharMatcher, arg)     \
macro(CGS__CustomMatcher , arg)     \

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
//  - If `idx` is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is returned. This
//    error is asserted (see CGS_Error).
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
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

// @ API: cgs_charset
// @ Synopsis:
//  CGS_ZStrView cgs_charset(kind);
// @ Description:
//  Gets a predefined set of characters.
//
//  `kind` must be one of:
//  - ws: " \f\t\v\r\n".
//  - ws_no_lf: ws without '\n'.
//  - ws_no_crlf: ws_no_lf without '\r'.
//  - space_tab: " \t".
//  - digit: "0123456789".
//  - alpha: all upper case and lower case letters.
//  - alnum: alpha and digit.
//  - ident: alnum and '_'.
// @ Return:
//  A CGS_ZStrView containing the characters of `kind`. It is valid for the whole program.
// @ Examples:
//  1.
//  CGS_StrView walk = cgs_strv("count_1 = 42");
//  CGS_StrView name = cgs_spn(&walk, cgs_charset(ident));
//  assert(cgs_equal(name, "count_1"));
//
//  2.
//  CGS_ZStrView s = cgs_skip_any(" \t\n hello", cgs_charset(ws));
//  assert(cgs_equal(s, "hello"));
#define cgs_charset(kind) \
((CGS_ZStrView){CGS__JOIN(cgs__charset_, kind), sizeof(CGS__JOIN(cgs__charset_, kind)) - 1})

#define cgs__charset_ws_no_crlf " \f\t\v"
#define cgs__charset_ws_no_lf   cgs__charset_ws_no_crlf "\r"
#define cgs__charset_ws         cgs__charset_ws_no_lf   "\n"
#define cgs__charset_space_tab  " \t"
#define cgs__charset_digit      "0123456789"
#define cgs__charset_alpha      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"
#define cgs__charset_alnum      cgs__charset_digit cgs__charset_alpha
#define cgs__charset_ident      cgs__charset_alnum "_"

// @ API: cgs_spn
// @ Synopsis:
//  1. CGS_StrView cgs_spn(anystr_t src, anystr_t charset);
//  2. CGS_StrView cgs_spn(CGS_StrView *src, anystr_t charset);
//  3. CGS_StrView cgs_spn(CGS_ZStrView *src, anystr_t charset);
// @ Description:
//  1. Finds the longest leading section of `src` that only contains characters found in `charset`.
//  2. Same as (1), but for the view that `src` points to, which is then moved past the section.
//  3. Same as (2), but `src` points to a CGS_ZStrView.
// @ Return:
//  A CGS_StrView of that section. It is empty if the string doesn't start with a character of
//  `charset`.
// @ Examples:
//  1.
//  CGS_StrView walk = cgs_strv("123abc");
//  CGS_StrView digits = cgs_spn(&walk, "0123456789");
//  assert(cgs_equal(digits, "123") && cgs_equal(walk, "abc"));
#define cgs_spn(anystr, anystr_charset)       \
_Generic(anystr,                              \
    CGS_StrView* : cgs__spn_walk,             \
    CGS_ZStrView*: cgs__zstrv_spn_walk,       \
    CGS_StrView  : cgs__spn,                  \
    default      : cgs__zstrv_spn             \
)(                                            \
    _Generic(anystr,                          \
        CGS_StrView* : anystr,                \
        CGS_ZStrView*: anystr,                \
        CGS_StrView  : anystr,                \
        default      : cgs__zstrv_1(cgs__coerce_not3(anystr, CGS_StrView*, CGS_ZStrView*, CGS_StrView, CGS_ZStrView)) \
    ),                                        \
    cgs__strv_1(anystr_charset)               \
)

// @ API: cgs_cspn
// @ Synopsis:
//  1. CGS_StrView cgs_cspn(anystr_t src, anystr_t charset);
//  2. CGS_StrView cgs_cspn(CGS_StrView *src, anystr_t charset);
//  3. CGS_StrView cgs_cspn(CGS_ZStrView *src, anystr_t charset);
// @ Description:
//  1. Finds the longest leading section of `src` that contains no characters found in `charset`.
//  2. Same as (1), but for the view that `src` points to, which is then moved past the section.
//  3. Same as (2), but `src` points to a CGS_ZStrView.
// @ Return:
//  A CGS_StrView of that section. It is empty if the string starts with a character of
//  `charset`, and it is all of the string if it has none.
#define cgs_cspn(anystr, anystr_charset)      \
_Generic(anystr,                              \
    CGS_StrView* : cgs__cspn_walk,            \
    CGS_ZStrView*: cgs__zstrv_cspn_walk,      \
    CGS_StrView  : cgs__cspn,                 \
    default      : cgs__zstrv_cspn            \
)(                                            \
    _Generic(anystr,                          \
        CGS_StrView* : anystr,                \
        CGS_ZStrView*: anystr,                \
        CGS_StrView  : anystr,                \
        default      : cgs__zstrv_1(cgs__coerce_not3(anystr, CGS_StrView*, CGS_ZStrView*, CGS_StrView, CGS_ZStrView)) \
    ),                                        \
    cgs__strv_1(anystr_charset)               \
)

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
cgs__starts_with(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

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
cgs__ends_with(cgs__strv_1(anystr_hay), cgs__strv_1_allow_char(anystr_needle))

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
//  left to right. An empty `target` matches at every index from 0 to the length of `dst`,
//  inclusive.
//
//  If `dst` has a fixed capacity that is too small, occurrences are replaced until `dst` is full.
//  The last replacement is truncated as needed to keep all of the text after it.
// @ Return:
//  - `.err.ec`:
//      - If `target` or `replacement` overlaps `dst`, CGS_ALIASING_ERROR. This error is asserted
//        (see CGS_Error).
//      - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL.
//      - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR. Occurrences replaced
//        before the failure stay replaced, and the rest are left as they are.
//      - Otherwise, CGS_OK.
//  - `.val`: The number of occurrences replaced, whether or not an error occurred. A partly
//    replaced occurrence is counted.
// @ Examples:
//  1.
//  CGS_DStr s = cgs_dstr_init_from("a-b-c");
//  CGS_Result(unsigned) r = cgs_replace(&s, "-", ", ");
//  assert(r.err.ec == CGS_OK && r.val == 2);
//  assert(cgs_equal(&s, "a, b, c"));
//  cgs_dstr_deinit(&s);
//  2.
//  char buf[7] = "a-b-c";
//  CGS_Result(unsigned) r = cgs_replace(buf, "-", "::");
//  assert(r.err.ec == CGS_DST_TOO_SMALL && r.val == 2);
//  assert(cgs_equal(buf, "a::b:c"));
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
//  - If `begin` or `end` is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is
//    returned. This error is asserted (see CGS_Error).
//  - If `begin` is greater than `end`, CGS_BAD_RANGE is returned. This error is asserted
//    (see CGS_Error).
//  - If a fixed-capacity `dst` is too small, CGS_DST_TOO_SMALL is returned.
//  - If `dst` is a CGS_DStr and reallocating it fails, CGS_ALLOC_ERROR is returned.
//  - Otherwise, CGS_OK is returned.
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
//  Splits `src` at every non-overlapping occurrence of `delim`, scanning left to right. Empty
//  substrings are included.
//
//  If `delim` is empty, `src` is split into its individual characters. The returned array is
//  allocated with `allocator`.
// @ Return:
//  A CGS_StrViewArray of views into `src`. The views are valid only as long as `src` is. Release
//  the array with cgs_dealloc(allocator, arr.strs, CGS_StrView, arr.cap) when done. If allocation
//  fails, its `strs` is NULL and its length and capacity are 0.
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
//  cgs_split_foreach(anystr_t src, anystr_t delim, name);
// @ Description:
//  Expands into a loop header that iterates over the same substrings that cgs_split returns for
//  `src` and `delim`, without allocating. In each iteration, `name` is a CGS_StrView of the
//  current substring.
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
for (CGS_StrView cgs__base = cgs__strv_1(base), name = {}; _b; _b = false) \
for (CGS__SplitForeachIter cgs__iter = cgs__split_foreach_begin(&cgs__base, &name, cgs__strv_1(delim)); !cgs__iter.done; cgs__split_foreach_next(&cgs__iter))

// @ API: cgs_join
// @ Synopsis:
//  CGS_Error cgs_join(mutstr_t dst, CGS_StrViewArray arr, anystr_t delim);
// @ Description:
//  Clears `dst`, then writes the strings in `arr` to it, with `delim` between each pair.
//
//  The strings in `arr` and `delim` must not overlap `dst`.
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

// @ API: cgs_skip
// @ Synopsis:
//  1. CGS_ZStrView cgs_skip(zstr_t src, char delim);
//  2. CGS_StrView cgs_skip(anystr_t src, char delim);
//  3. void cgs_skip(CGS_StrView *src, char delim);
//  4. void cgs_skip(CGS_ZStrView *src, char delim);
// @ Description:
//  1. Skips the leading occurrences of `delim` in `src`. The result is null-terminated, like
//     `src`.
//  2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
//     the case only for a CGS_StrView.
//  3. Same as (2), but moves the view that `src` points to instead of returning a new one.
//  4. Same as (3), but `src` points to a CGS_ZStrView.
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
//  3. void cgs_skip_any(CGS_StrView *src, anystr_t charset);
//  4. void cgs_skip_any(CGS_ZStrView *src, anystr_t charset);
// @ Description:
//  1. Skips the leading characters of `src` that are found in `charset`. The result is
//     null-terminated, like `src`.
//  2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
//     the case only for a CGS_StrView.
//  3. Same as (2), but moves the view that `src` points to instead of returning a new one.
//  4. Same as (3), but `src` points to a CGS_ZStrView.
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

// @ API: cgs_advance
// @ Synopsis:
//  1. CGS_StrView cgs_advance(CGS_StrView *src, unsigned int by);
//  2. CGS_StrView cgs_advance(CGS_ZStrView *src, unsigned int by);
// @ Description:
//  Moves the view that `src` points to forward by `by` characters. `by` must not be greater
//  than the length of `src`, which is checked with cgs_assert.
// @ Return:
//  A CGS_StrView of the skipped section.
// @ Examples:
//  1.
//  CGS_StrView s = cgs_strv("> command");
//  if (cgs_starts_with(s, "> "))
//    cgs_advance(&s, 2);
//  assert(cgs_equal(s, "command"));
//  2.
//  CGS_StrView walk = cgs_strv("key=value");
//  CGS_StrView key = cgs_advance(&walk, 3);
//  assert(cgs_equal(key, "key") && cgs_equal(walk, "=value"));
#define cgs_advance(src, by)                                                  \
_Generic(src,                                                                 \
    CGS_StrView*  : cgs__advance(cgs__coerce((src), CGS_StrView*), by),       \
    CGS_ZStrView* : cgs__zstrv_advance(cgs__coerce((src), CGS_ZStrView*), by) \
)

// @ API: cgs_starts_with_tokens
// @ Synopsis:
//  CGS_Result(unsigned) cgs_starts_with_tokens(anystr_t src, anystr_t delim_charset, ...anystr_t tokens);
// @ Description:
//  Checks whether `src` begins with the sequence `tokens`, allowing characters from
//  `delim_charset` to appear before and between them.
//
//  - Any number of delims, including none, may precede each token.
//  - A token that starts or ends with delims requires a boundary there. A boundary is one or more
//    delims in `src`, or the start or end of `src`. The token is compared without its leading and
//    trailing delims.
//  - Two boundaries next to each other have the same effect as one boundary.
// @ Return:
//  - `.err.ec`: CGS_OK if `src` begins with `tokens`, otherwise CGS_NOT_FOUND.
//  - `.val`: A length measured from the start of `src`:
//      - On CGS_OK, to the end of the match, excluding the delims of a trailing boundary.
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
//  cgs_starts_with_tokens.
// @ Return:
//  - `.err.ec`: CGS_OK if a match is found, otherwise CGS_NOT_FOUND.
//  - `.val`:
//      - On CGS_OK, a view into `src` of the match, excluding the leading and trailing delims.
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
//  - If `begin` or `end` is greater than the length of `dst`, CGS_INDEX_OUT_OF_BOUNDS is
//    returned. This error is asserted (see CGS_Error).
//  - If `begin` is greater than `end`, CGS_BAD_RANGE is returned. This error is asserted
//    (see CGS_Error).
//  - Otherwise, CGS_OK is returned.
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
    cgs__convert_to_writer_generic_assocs(writer, CGS__EXPAND1)              \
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

#define cgs__writer_ptr_impl(writer)                                             \
(CGS_Writer*)                                                                    \
_Generic((typeof(writer)*)0,                                                     \
    CGS__T_WRITER_TYPES(cgs__writer_ptr_impl_writer_types_fallthrough, (writer)) \
    cgs__convert_to_writer_generic_assocs(writer, cgs__local_ref)                \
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
#define cgs_writer_ptr(writer, ...)            \
__VA_OPT__(                                    \
    (CGS_Writer*) cgs__local_ref(              \
        cgs__chain_writer(writer, __VA_ARGS__) \
    )                                          \
)                                              \
CGS__IF_EMPTY(                                 \
    cgs__writer_ptr_impl(writer),              \
    __VA_ARGS__                                \
)

#define cgs__convert_to_writer_generic_assocs(writer, macro)                                                                                                                                                    \
    CGS_DStr**                               : macro((CGS_DStrWriter){.base = {.write = cgs__DStrWriter_write}, .dstr = cgs__coerce((writer), CGS_DStr*)}),                                                     \
    CGS_StrBuf**                             : macro((CGS_StrBufWriter){.base = {.write = cgs__StrBufWriter_write}, .strbuf = cgs__coerce((writer), CGS_StrBuf*)}),                                             \
    CGS_MutStrRef*                           : macro(cgs__mutstr_ref_to_writer(cgs__coerce((writer), CGS_MutStrRef))),                                                                                          \
    char(*)[sizeof(typeof(writer))]          : macro((CGS_CStrWriter){.base = {.write = cgs__CStrWriter_write}, .buf = {.cap = sizeof(typeof(writer)), .ptr = (char*) cgs__coerce((writer), char*)}}),          \
    unsigned char(*)[sizeof(typeof(writer))] : macro((CGS_CStrWriter){.base = {.write = cgs__CStrWriter_write}, .buf = {.cap = sizeof(typeof(writer)), .ptr = (char*) cgs__coerce((writer), unsigned char*)}}), \
    FILE**                                   : macro((CGS_FileWriter){.base = {.write = cgs__FileWriter_write}, .file = cgs__coerce((writer), FILE*)}),                                                         \
    unsigned int**                           : macro((CGS_LenPtrWriter){.base = {.write = cgs__LenPtrWriter_write}, .len = cgs__coerce((writer), unsigned int*)})                                               \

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
//  The constructed CGS_StrBuf. It is valid only as long as `buf` is.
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
//     length of `src`, which is checked with cgs_assert.
//  3. Same as (2), but the view covers the range [begin, end). `begin` must not be greater than
//     `end`, and `end` must not be greater than the length of `src`. Both are checked with
//     cgs_assert.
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
//     length of `src`, which is checked with cgs_assert.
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
//  1. void cgs_tostr_many(mutstr_t dst, ...stringable_t);
//  2. void cgs_append_tostr_many(writer_t dst, ...stringable_t);
// @ Description:
//  1. Clears `dst`. For each argument in order, invokes the tostr registered for its type,
//     appending to `dst`. Nothing is added between arguments. String arguments must not overlap
//     `dst`.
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

#define cgs__local_ref(...) \
(&(typeof(((void)0,(__VA_ARGS__)))[]){(__VA_ARGS__)}[0])

#define cgs__local_ref_elm(a) \
cgs__local_ref(a),

#define cgs__tostr_p_func_elm(a) \
(CGS_Error(*)(CGS_Writer*, const void*, CGS_StrView))cgs__get_tostr_p_func(typeof(a)),

#define cgs__fmt_helper(fmt_func, writer, fmt, ...)                                                                   \
    __VA_OPT__(fmt_func(                                                                                              \
            writer,                                                                                                   \
            cgs__zstrv_1(fmt),                                                                                        \
            0 CGS__FOREACH(cgs__arg_count_each, __VA_ARGS__),                                                         \
            (const void*[]){CGS__FOREACH(cgs__local_ref_elm, __VA_ARGS__)},                                              \
            (CGS_Error(*[])(CGS_Writer*, const void*, CGS_StrView)){CGS__FOREACH(cgs__tostr_p_func_elm, __VA_ARGS__)} \
        )                                                                                                             \
    )                                                                                                                 \
    CGS__IF_EMPTY(                                                                                                    \
        (fmt_func(cgs_writer_ptr(writer), cgs__zstrv_1(fmt), 0, NULL, NULL)),                                         \
        __VA_ARGS__                                                                                                   \
    )

// @ API: cgs_sprintf, cgs_sprintfln, cgs_appendf, cgs_appendfln, cgs_fprintf, cgs_fprintfln, cgs_printf, cgs_printfln
// @ Synopsis:
//  1. CGS_Error cgs_sprintf(mutstr_t dst, zstr_t fmt, ...stringable_t);
//  2. CGS_Error cgs_sprintfln(mutstr_t dst, zstr_t fmt, ...stringable_t);
//  3. CGS_Error cgs_appendf(writer_t dst, zstr_t fmt, ...stringable_t);
//  4. CGS_Error cgs_appendfln(writer_t dst, zstr_t fmt, ...stringable_t);
//  5. CGS_Error cgs_fprintf(FILE *dst, zstr_t fmt, ...stringable_t);
//  6. CGS_Error cgs_fprintfln(FILE *dst, zstr_t fmt, ...stringable_t);
//  7. CGS_Error cgs_printf(zstr_t fmt, ...stringable_t);
//  8. CGS_Error cgs_printfln(zstr_t fmt, ...stringable_t);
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
//  2. Same as (1), but then appends '\n'.
//  3. Same as (1), but without clearing `dst`.
//  4. Same as (3), but then appends '\n'.
//  5. Same as (3), but `dst` is a `FILE*`.
//  6. Same as (4), but `dst` is a `FILE*`.
//  7. Same as (5), but writes to stdout.
//  8. Same as (6), but writes to stdout.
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
//  The last four errors are asserted (see CGS_Error).
//
//  If no error occurs, CGS_OK is returned.
// @ Examples:
//  1.
//  CGS_DStr s = cgs_dstr_init();
//  cgs_sprintf(&s, "%[] + %[] = %[1] + %[0]", 1, 2);
//  assert(cgs_equal(&s, "1 + 2 = 2 + 1"));
#define cgs_sprintf(mutstr_dst, fmt, ...) \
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

#define cgs_sprintfln(mutstr_dst, fmt, ...) \
cgs__fmt_helper(cgs__appendln_fmt_, cgs_writer_ptr(cgs__clear_and_return(cgs__mutstr_ref(mutstr_dst))), fmt, __VA_ARGS__)

// @ API: cgs_asprintf
// @ Synopsis:
//  1. CGS_DStr cgs_asprintf(zstr_t fmt, ...stringable_t);
//  2. CGS_DStr cgs_asprintf(CGS_Allocator *allocator, zstr_t fmt, ...stringable_t);
// @ Description:
//  1. Creates a CGS_DStr using the default allocator and formats `fmt` into it, as cgs_sprintf
//     does. Any error from formatting is discarded. To detect errors, call cgs_sprintf on a
//     CGS_DStr instead.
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
#define CGS__asprintf_fmt_arg(maybe_allocator, ...)                                                                       \
__VA_OPT__(CGS__ARG1(__VA_ARGS__))                                                                                        \
CGS__IF_EMPTY(                                                                                                            \
    (cgs__static_assertx(_Generic(maybe_allocator, CGS_Allocator*: 0, default: 1), "Missing `const char *fmt` argument"), \
    cgs__coerce_not(maybe_allocator, CGS_Allocator*, CGS_StrView)),                                                       \
    __VA_ARGS__                                                                                                           \
)

#define cgs__matcher_fallthrough(T, arg) \
T: arg,

#define cgs__type_erase_matcher(a)                                          \
_Generic(a,                                                                 \
    CGS_Matcher*: a,                                                        \
    default:                                                                \
        ((CGS_Matcher*)cgs__local_ref(                                      \
            _Generic(cgs__coerce_not(a, CGS_Matcher*, CGS__StrViewMatcher), \
                CGS__T_MATCHERS(cgs__matcher_fallthrough, a)                \
                CGS__INCOMPAT: 0                                            \
            )                                                               \
        ))                                                                  \
),

#define cgs__matcher_array_and_count(...) \
(CGS_Matcher*[]){CGS__FOREACH(cgs__type_erase_matcher, __VA_ARGS__)}, CGS__FOREACH(cgs__arg_count_each, __VA_ARGS__)

#define cgs_match(src, ...)                                                               \
_Generic(src,                                                                             \
    CGS_StrView*: cgs__match_walk,                                                        \
    CGS_ZStrView*: cgs__zstrv_match_walk,                                                 \
    default: cgs__match                                                                   \
)                                                                                         \
(                                                                                         \
_Generic(src,                                                                             \
    CGS_StrView*: src,                                                                    \
    CGS_ZStrView*: src,                                                                   \
    CGS_StrView: src,                                                                     \
    default: cgs__strv_1(cgs__coerce_not2(src, CGS_StrView*, CGS_ZStrView*, CGS_StrView)) \
), cgs__matcher_array_and_count(__VA_ARGS__)                                              \
)

#define cgs_group_matcher(count_, ...) \
((CGS__GroupMatcher){.base = {.matchf = cgs__GroupMatcher_matchf, .count = CGS__JOIN(cgs__, count_)}, .m = cgs__matcher_array_and_count(__VA_ARGS__)})

#define cgs_capture(strv_ptr, ...) \
((CGS__CaptureMatcher){.base.matchf = cgs__CaptureMatcher_matchf, .capture = strv_ptr, .m = cgs__matcher_array_and_count(__VA_ARGS__)})

#define cgs_or_matcher(...) \
((CGS__OrMatcher){.base.matchf = cgs__OrMatcher_matchf, .m = cgs__matcher_array_and_count(__VA_ARGS__)})

#define cgs__matcher_init(type, matchf_, args, ...) \
((type){.base = {.matchf = matchf_, .count = CGS__JOIN(cgs__, CGS__VA_OR(one, __VA_ARGS__))}, CGS__EXPAND1 args})

#define cgs_str_matcher(s, ...) \
cgs__matcher_init(CGS__StrViewMatcher, cgs__StrViewMatcher_matchf, (.sv = cgs__strv_1(s)), __VA_ARGS__)

#define cgs_char_matcher(charset_, ...) \
cgs__matcher_init(CGS__CharMatcher, cgs__CharMatcher_matchf, (.charset = cgs__strv_1(charset_)), __VA_ARGS__)

#define cgs_not_char_matcher(charset_, ...) \
cgs__matcher_init(CGS__NotCharMatcher, cgs__NotCharMatcher_matchf, (.charset = cgs__strv_1(charset_)), __VA_ARGS__)

// TODO cgs_group_matcher, cgs_boundary_matcher(boundary_charset)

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

#define CGS__INTEGER_TYPES(macro, extra, ...) \
macro(cgs__c , extra) \
macro(cgs__sc, extra) \
macro(cgs__uc, extra) \
macro(cgs__s , extra) \
macro(cgs__us, extra) \
macro(cgs__i , extra) \
macro(cgs__ui, extra) \
macro(cgs__l , extra) \
macro(cgs__ul, extra) \
macro(cgs__ll, extra) \
CGS__MCALL(CGS__VA_OR(macro, __VA_ARGS__), (cgs__ull, extra))

#define CGS__FLOATING_TYPES(macro, extra, last_call) \
macro(float, extra) \
last_call(double, extra)

#define CGS__DECL_NFMT_INTEGER_TYPES(ty, extra) \
typedef struct CGS__Integer_d_Fmt_##ty          \
{                                               \
    ty obj;                                     \
} CGS__Integer_d_Fmt_##ty;                      \
typedef struct CGS__Integer_x_Fmt_##ty          \
{                                               \
    ty obj;                                     \
} CGS__Integer_x_Fmt_##ty;                      \
typedef struct CGS__Integer_o_Fmt_##ty          \
{                                               \
    ty obj;                                     \
} CGS__Integer_o_Fmt_##ty;                      \
typedef struct CGS__Integer_b_Fmt_##ty          \
{                                               \
    ty obj;                                     \
} CGS__Integer_b_Fmt_##ty;                      \
typedef struct CGS__Integer_X_Fmt_##ty          \
{                                               \
    ty obj;                                     \
} CGS__Integer_X_Fmt_##ty;

CGS__INTEGER_TYPES(CGS__DECL_NFMT_INTEGER_TYPES, ignore)

#undef CGS__DECL_NFMT_INTEGER_TYPES

#define CGS__DECL_NFMT_FLOATING_TYPES(ty, extra) \
typedef struct CGS__Floating_f_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_f_Fmt_##ty;                   \
typedef struct CGS__Floating_g_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_g_Fmt_##ty;                   \
typedef struct CGS__Floating_e_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_e_Fmt_##ty;                   \
typedef struct CGS__Floating_a_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_a_Fmt_##ty;                   \
typedef struct CGS__Floating_F_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_F_Fmt_##ty;                   \
typedef struct CGS__Floating_G_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_G_Fmt_##ty;                   \
typedef struct CGS__Floating_E_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_E_Fmt_##ty;                   \
typedef struct CGS__Floating_A_Fmt_##ty       \
{                                             \
    ty obj;                                   \
    int precision;                            \
} CGS__Floating_A_Fmt_##ty;

CGS__FLOATING_TYPES(CGS__DECL_NFMT_FLOATING_TYPES, ignore, CGS__DECL_NFMT_FLOATING_TYPES)

#undef CGS__DECL_NFMT_FLOATING_TYPES

#define CGS__IS_TY_GENERIC_ASSOC(ty, extra) \
ty: 1,

#define CGS__IS_FLOATING(obj) \
_Generic(obj, \
CGS__FLOATING_TYPES(CGS__IS_TY_GENERIC_ASSOC, ignore, CGS__IS_TY_GENERIC_ASSOC) \
default: 0)

#define CGS__IS_INTEGER(obj) \
_Generic(obj, \
CGS__INTEGER_TYPES(CGS__IS_TY_GENERIC_ASSOC, ignore) \
default: 0)

#define CGS__INTEGER_FMT_GENERIC_ASSOCS(ty, extra)                          \
ty:                                                                         \
_Generic((char(*)[CGS__ARG2 extra]){},                                      \
char(*)['d']: (CGS__Integer_d_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['x']: (CGS__Integer_x_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['o']: (CGS__Integer_o_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['b']: (CGS__Integer_b_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
char(*)['X']: (CGS__Integer_X_Fmt_##ty){cgs__coerce(CGS__ARG1 extra, ty)},  \
default: 0),

#define CGS__3_VA_OR(otherwise, a,b, ...) \
CGS__VA_OR(otherwise, __VA_ARGS__)

#define CGS__FLOATING_FMT_LAST_GENERIC_ASSOC(ty, extra)                                                                         \
ty:                                                                                                                             \
_Generic((char(*)[CGS__ARG2 extra]){},                                                                                          \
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

// TODO add 'c' fmt_char
// TODO test with cgs_nfmt(1, 'd'); // shouldn't work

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
//  An object of a stringable_t type, holding the number and, for float and double, the precision.
//  The conversion character is part of its type.
#define cgs_nfmt(x, fmt_chr, ...) \
( \
    cgs__static_assertx( (CGS__IS_FLOATING(x) && (fmt_chr == 'f' || fmt_chr == 'g' || fmt_chr == 'e' || fmt_chr == 'a' || fmt_chr == 'F' || fmt_chr == 'G' || fmt_chr == 'E' || fmt_chr == 'A')  ) || (CGS__IS_INTEGER(x) && (fmt_chr == 'd' || fmt_chr == 'x' || fmt_chr == 'o' || fmt_chr == 'b' || fmt_chr == 'X')), "Incorrect formatting char for the type"), \
    cgs__static_assertx((CGS__IS_FLOATING(x) || (1 __VA_OPT__(-1))), "nfmt integers dont take a third parameter"), \
    _Generic((x), \
        CGS__INTEGER_TYPES(CGS__INTEGER_FMT_GENERIC_ASSOCS, (x, fmt_chr)) \
        CGS__FLOATING_TYPES(CGS__FLOATING_FMT_GENERIC_ASSOC, (x, fmt_chr __VA_OPT__(,) __VA_ARGS__), CGS__FLOATING_FMT_LAST_GENERIC_ASSOC) \
    ) \
)

// @ Type: cgs_nfmt_t
// @ Description:
//  cgs_nfmt_t(T, fmt_char) refers to the type returned by cgs_nfmt for a number of type T and
//  the conversion character `fmt_char`. The conversion character is part of the type, so
//  `fmt_char` must be a compile-time constant.
#define cgs_nfmt_t(ty, fmt_char) \
typeof(cgs_nfmt((ty)0, fmt_char))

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
//  A CGS_ArrayFmt, which is a stringable_t. It refers to the elements and strings, so it is valid
//  only as long as they are.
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
//  CGS_AlignFmt cgs_alignfmt(stringable_t obj, align_mode, unsigned int width, char fill_char = ' ');
// @ Description:
//  Wraps `obj` so that its tostr writes it aligned within a field of `width` characters, padded
//  with `fill_char`. `align_mode` must be one of LEFT, RIGHT or CENTER.
// @ Return:
//  An object of a stringable_t type. It holds a pointer to a local copy of `obj`, so it is valid
//  only until the end of the current scope.
#define cgs_alignfmt(obj_, align_mode_, width_, ...) \
((CGS_AlignFmt){                                     \
    .obj = cgs__local_ref(obj_),                     \
    .tostr_p = cgs__get_tostr_p_func(typeof(obj_)),  \
    .align_mode = CGS_ALIGN_##align_mode_,           \
    .width = width_,                                 \
    .fill_char = CGS__VA_OR(' ', __VA_ARGS__)        \
})

// @ API: cgs_repeatfmt
// @ Synopsis:
//  CGS_RepeatFmt cgs_repeatfmt(stringable_t obj, unsigned int n);
// @ Description:
//  Wraps `obj` so that its tostr writes it `n` times.
// @ Return:
//  An object of a stringable_t type. It holds a pointer to a local copy of `obj`, so it is
//  valid only until the end of the current scope.
#define cgs_repeatfmt(obj_, n_) \
((CGS_RepeatFmt){ \
    .obj = cgs__local_ref(obj_), \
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

#define CGS__DEFAULT_TOSTR_GENERIC_ASSOCS                    \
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

#define CGS__DEFAULT_TOSTR_P_GENERIC_ASSOCS                     \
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

#define CGS__TOSTR_FUNCS_GENERIC_ASSOCS                            \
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
CGS__DEFAULT_TOSTR_GENERIC_ASSOCS

#define CGS__TOSTR_P_FUNCS_GENERIC_ASSOCS                            \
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
CGS__DEFAULT_TOSTR_P_GENERIC_ASSOCS

struct cgs__fail_type { int dummy; };
typedef void(*cgs__tostr_fail)(struct cgs__fail_type*);

#define cgs__get_tostr_func(ty) \
_Generic((ty){}, \
    CGS__TOSTR_FUNCS_GENERIC_ASSOCS \
)

#define cgs__get_tostr_func_with_default(ty) \
_Generic((ty){}, \
    CGS__TOSTR_FUNCS_GENERIC_ASSOCS, \
    default: (cgs__tostr_fail){} \
)

#define cgs__get_tostr_p_func(ty) \
_Generic((ty){}, \
    CGS__TOSTR_P_FUNCS_GENERIC_ASSOCS \
)

// @ API: cgs_tostr, cgs_append_tostr, cgs_appendln_tostr, cgs_fwrite_tostr, cgs_fwriteln_tostr,
//  cgs_write_tostr, cgs_writeln_tostr
// @ Synopsis:
//  1. CGS_Error cgs_tostr(mutstr_t dst, stringable_t src);
//  2. CGS_Error cgs_append_tostr(writer_t dst, stringable_t src);
//  3. CGS_Error cgs_appendln_tostr(writer_t dst, stringable_t src);
//  4. CGS_Error cgs_fwrite_tostr(FILE *dst, stringable_t src);
//  5. CGS_Error cgs_fwriteln_tostr(FILE *dst, stringable_t src);
//  6. CGS_Error cgs_write_tostr(stringable_t src);
//  7. CGS_Error cgs_writeln_tostr(stringable_t src);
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
cgs__invoke_appendln_tostr(cgs_writer_ptr(dst), cgs__local_ref(src), cgs__get_tostr_p_func(typeof(src)))

// @ API: cgs_has_tostr
// @ Synopsis:
//  bool cgs_has_tostr(typename T);
// @ Description:
//  Checks whether T is a stringable_t.
// @ Return:
//  `true` if T is a stringable_t, `false` otherwise.
#define cgs_has_tostr(ty) \
(!cgs__has_type(cgs__get_tostr_func_with_default(typeof(ty)), cgs__tostr_fail))

#define cgs_tostr_p(dst, srcp) \
cgs__get_tostr_p_func(typeof(*(srcp)))(cgs_writer_ptr(dst), (srcp), (CGS_StrView){})

// @ API: cgs_tostr_len
// @ Synopsis:
//  unsigned int cgs_tostr_len(stringable_t src);
// @ Description:
//  Invokes the tostr registered for the type of `src` to measure its output, without writing it
//  anywhere.
// @ Return:
//  The length that would have been written.
#define cgs_tostr_len(src) \
cgs__invoke_tostr_len((CGS_Error(*)(CGS_Writer*,const void*, CGS_StrView)) cgs__get_tostr_p_func(typeof(src)), cgs__local_ref(src))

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

CGS_API CGS_StrView cgs__advance(CGS_StrView *src, unsigned int by);
CGS_API CGS_StrView cgs__zstrv_advance(CGS_ZStrView *src, unsigned int by);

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
CGS_API CGS_StrView          cgs__cspn_walk(CGS_StrView *walk, CGS_StrView charset);
CGS_API CGS_StrView          cgs__zstrv_cspn(CGS_ZStrView src, CGS_StrView charset);
CGS_API CGS_StrView          cgs__zstrv_cspn_walk(CGS_ZStrView *walk, CGS_StrView charset);

CGS_API CGS_StrView          cgs__spn(CGS_StrView src, CGS_StrView charset);
CGS_API CGS_StrView          cgs__spn_walk(CGS_StrView *walk, CGS_StrView charset);
CGS_API CGS_StrView          cgs__zstrv_spn(CGS_ZStrView src, CGS_StrView charset);
CGS_API CGS_StrView          cgs__zstrv_spn_walk(CGS_ZStrView *walk, CGS_StrView charset);

CGS_API bool                 cgs__starts_with(CGS_StrView hay, CGS_StrView needle);
CGS_API bool                 cgs__ends_with(CGS_StrView hay, CGS_StrView needle);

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

CGS_API CGS_Result(CGS_StrView) cgs__match(CGS_StrView src, CGS_Matcher *matchers[], unsigned int n);
CGS_API CGS_Result(CGS_StrView) cgs__match_walk(CGS_StrView *walk, CGS_Matcher *matchers[], unsigned int n);
CGS_API CGS_Result(CGS_StrView) cgs__zstrv_match_walk(CGS_ZStrView *walk, CGS_Matcher *matchers[], unsigned int n);

CGS_API bool cgs__GroupMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk);
CGS_API bool cgs__OrMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk);
CGS_API bool cgs__CaptureMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk);
CGS_API bool cgs__StrViewMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk);
CGS_API bool cgs__CharMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk);
CGS_API bool cgs__NotCharMatcher_matchf(CGS_Matcher *m, CGS_StrView *walk);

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

#define CGS__DECL_NFMT_INTEGER_TOSTR_FUNCS(ty, extra)                                                                     \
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

CGS__INTEGER_TYPES(CGS__DECL_NFMT_INTEGER_TOSTR_FUNCS, ignore)

#undef CGS__DECL_NFMT_INTEGER_TOSTR_FUNCS

#define CGS__DECL_NFMT_FLOATING_TOSTR_FUNCS(ty, extra)                                                                      \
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

CGS__FLOATING_TYPES(CGS__DECL_NFMT_FLOATING_TOSTR_FUNCS, ignore, CGS__DECL_NFMT_FLOATING_TOSTR_FUNCS)

#undef CGS__DECL_NFMT_FLOATING_TOSTR_FUNCS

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
