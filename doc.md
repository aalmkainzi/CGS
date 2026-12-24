# Types

<a id="zstr_t"></a>

## `zstr_t`

### Description

Refers to a null-terminated string type. Can be any of:
- <a href="#mutstr_t">`mutstr_t`</a>
- `const char*`
- `const unsigned char*`
- <a href="#CGS_ZStrView">`CGS_ZStrView`</a>
- <a href="#CGS_StrBuf">`CGS_StrBuf`</a>
- <a href="#CGS_StrBuf">`const CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr`</a>
- <a href="#CGS_DStr">`const CGS_DStr*`</a>

<a id="mutstr_t"></a>

## `mutstr_t`

### Description

Refers to a mutable string type. Can be any of:
- `char*`
- `unsigned char*`
- `char[]` (using sizeof as the capacity)
- `unsigned char[]` (using sizeof as the capacity)
- <a href="#CGS_StrBuf">`CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr*`</a>
- <a href="#CGS_MutStrRef">`CGS_MutStrRef`</a>

<a id="anystr_t"></a>

## `anystr_t`

### Description

Refers to a read-only string type. Can be any of:
- <a href="#mutstr_t">`mutstr_t`</a>
- `const char*`
- `const unsigned char*`
- <a href="#CGS_StrView">`CGS_StrView`</a>
- <a href="#CGS_ZStrView">`CGS_ZStrView`</a>
- <a href="#CGS_StrBuf">`CGS_StrBuf`</a>
- <a href="#CGS_StrBuf">`const CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr`</a>
- <a href="#CGS_DStr">`const CGS_DStr*`</a>

<a id="writer_t"></a>

## `writer_t`

### Description

Refers to an appendable type. Can be any of:
- `char[]` and `unsigned char[]` (using sizeof as the capacity)
- <a href="#CGS_StrBuf">`CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr*`</a>
- <a href="#CGS_MutStrRef">`CGS_MutStrRef`</a>
- `FILE*`
- `unsigned int*` (sums the number of chars to be written)
- <a href="#CGS_Writer">`CGS_Writer*`</a>
- <a href="#CGS_ChainWriter">`CGS_ChainWriter*`</a>
- <a href="#CGS_CustomWriter">`CGS_CustomWriter*`</a>

<a id="stringable_t"></a>

## `stringable_t`

### Description

Refers to any type that has a registered tostr. A tostr is a function that writes the text
form of an object to a writer. It has this signature:

```c++
CGS_Error tostr(CGS_Writer *dst, T obj, CGS_StrView spec);
```

`spec` is the text in the parentheses of a format specifier such as `%[(spec)]`. If there is
none, it is a view with NULL chars and length 0. The error the tostr returns is passed on to
the caller, so it should return any error from writing to `dst`.

To make a type a valid <a href="#stringable_t">`stringable_t`</a>, declare its tostr, define `CGS_ADD_TOSTR` as the type and
its tostr separated by a comma, for example `Point, point_tostr`, then include cgs.h, again
if it was already included.

By default, these types are <a href="#stringable_t">`stringable_t`</a>:
- <a href="#anystr_t">`anystr_t`</a>
- All standard integer types. `char` and `unsigned char` are written as characters, not decimals.
- float and double
- <a href="#cgs_nfmt_t">`cgs_nfmt_t`</a>
- CGS_ArrayFmt
- CGS_AlignFmt
- CGS_RepeatFmt
- <a href="#CGS_Error">`CGS_Error`</a>. Written as its code's name without the `CGS_` prefix (e.g. `"ALLOC_ERROR"`).

Built-in types accept no spec.


### Examples
```c
#include "cgs.h"
typedef struct { int x, y; } Point;

CGS_Error point_tostr(CGS_Writer *dst, Point p, CGS_StrView spec)
{
    return cgs_appendf(dst, "(%[], %[])", p.x, p.y);
}

#define CGS_ADD_TOSTR Point, point_tostr
#include "cgs.h"

int main()
{
    Point p = {1, 2};
    cgs_printfln("%[]", p); // prints "(1, 2)"
}
```

<a id="CGS_Allocation"></a>

## `CGS_Allocation`

### Description

The result of an allocation: a pointer to the allocated memory and its size in bytes.

<a id="CGS_Allocator"></a>

## `CGS_Allocator`

### Description

A struct holding allocation callbacks. A pointer to it is used as an allocation interface.
Custom allocators that need bookkeeping data can have it as their first member.


### Examples
```c
struct ArenaAllocator
{
    CGS_Allocator base;
    void *arena_mem;
    size_t arena_offset;
} arena_allocator = {.base = arena_allocator_base()};
CGS_Allocator *allocator = (CGS_Allocator *)&arena_allocator;
CGS_DStr str = cgs_dup("hello world", allocator);
```

<a id="CGS_DStr"></a>

## `CGS_DStr`

### Description

A dynamic string that grows as needed. It holds a pointer to the <a href="#CGS_Allocator">`CGS_Allocator`</a> used for its
allocations, and it is always null-terminated.

If creating it fails, its `chars` is NULL and its length and capacity are 0. It can still be
modified or released, but it must not be read while its `chars` is NULL. A modification that
leaves it empty may leave its `chars` NULL.

<a id="CGS_StrBuf"></a>

## `CGS_StrBuf`

### Description

A string over a fixed-capacity buffer. It is always null-terminated.
Operations that don't fit in its capacity return `CGS_DST_TOO_SMALL`.

<a id="CGS_StrView"></a>

## `CGS_StrView`

### Description

A view into part of another string. Not guaranteed to be null-terminated. A source view must
lie entirely inside or entirely outside a mutable string passed to the same function.

<a id="CGS_ZStrView"></a>

## `CGS_ZStrView`

### Description

A view into the end of a null-terminated string. Guaranteed to be null-terminated.

<a id="CGS_StrViewArray"></a>

## `CGS_StrViewArray`

### Description

An array of <a href="#CGS_StrView">`CGS_StrView`</a>, returned by <a href="#cgs_split">`cgs_split`</a>, <a href="#cgs_strv_arr">`cgs_strv_arr`</a> and <a href="#cgs_strv_arr_from">`cgs_strv_arr_from`</a>.

<a id="CGS_MutStrRef"></a>

## `CGS_MutStrRef`

### Description

A reference to any <a href="#mutstr_t">`mutstr_t`</a> type, constructed with <a href="#cgs_mutstr_ref">`cgs_mutstr_ref`</a>.

<a id="CGS_Error"></a>

## `CGS_Error`

### Description

A struct holding an error code in its `ec` member. The codes are:
- `CGS_OK`: no error.
- `CGS_DST_TOO_SMALL`: a fixed-capacity destination is too small. As much as fits is still
  written, filling the destination to its capacity.
- `CGS_ALLOC_ERROR`: an allocation or reallocation failed.
- `CGS_INDEX_OUT_OF_BOUNDS`: an index was passed that is past the end.
- `CGS_BAD_RANGE`: a range starts after it ends.
- `CGS_NOT_FOUND`: what was searched for was not found.
- `CGS_ALIASING_ERROR`: an argument overlaps a destination that doesn't allow it.
- `CGS_ENCODING_ERROR`: a value could not be converted to text.
- `CGS_IO_ERROR`: reading from or writing to a stream failed.
- `CGS_CALLBACK_EXIT`: a callback asked to stop.
- `CGS_TOO_MANY_ARGS`: more arguments were passed than a format string uses.
- `CGS_NOT_ENOUGH_ARGS`: a format string uses more arguments than were passed.
- `CGS_BAD_FORMAT`: a format string is malformed.

`CGS_INDEX_OUT_OF_BOUNDS`, `CGS_BAD_RANGE`, `CGS_ALIASING_ERROR`, `CGS_BAD_FORMAT`,
`CGS_NOT_ENOUGH_ARGS` and `CGS_TOO_MANY_ARGS` are also checked with `cgs_assert`, which calls
assert by default and so stops the program. They are only returned if `cgs_assert` is
defined in cgs.c to not stop it.

<a id="CGS_Writer"></a>

## `CGS_Writer`

### Description

The type-erased form of a <a href="#writer_t">`writer_t`</a> object. It is a struct with a single member, the write
callback, which receives all data written to the writer:

```c
CGS_Error (*write)(CGS_Writer *dst, CGS_StrView str);
```

A pointer to this type is a valid <a href="#writer_t">`writer_t`</a>, and any <a href="#writer_t">`writer_t`</a> can be converted into one by
calling <a href="#cgs_writer_ptr">`cgs_writer_ptr(writer)`</a>.

<a id="CGS_ChainWriter"></a>

## `CGS_ChainWriter`

### Description

A writer that forwards everything written to it to two other writers, `a` and `b`. A pointer
to it is a valid <a href="#writer_t">`writer_t`</a>. If writing to `a` fails, `b` is not written to and the error is
returned.
A <a href="#CGS_Writer">`CGS_Writer`</a> pointer to one can be constructed by calling <a href="#cgs_writer_ptr">`cgs_writer_ptr(a, b)`</a> with two
<a href="#writer_t">`writer_t`</a> arguments.


### Examples
```c
CGS_DStr log = cgs_dstr_init();
CGS_Writer *both = cgs_writer_ptr(stdout, &log);
cgs_appendf(both, "id: %[]\n", 42);
assert(cgs_equal(&log, "id: 42\n"));
```

<a id="CGS_CustomWriter"></a>

## `CGS_CustomWriter`

### Description

A user-defined writer. Set `base` to a <a href="#CGS_Writer">`CGS_Writer`</a> holding your write callback, and `ctx` to
any data the callback needs. A pointer to a <a href="#CGS_CustomWriter">`CGS_CustomWriter`</a> is a valid <a href="#writer_t">`writer_t`</a>.

Since `base` is the first member, the callback can cast the <a href="#CGS_Writer">`CGS_Writer`</a> pointer it receives
to a <a href="#CGS_CustomWriter">`CGS_CustomWriter`</a> pointer to reach `ctx`.


### Examples
```c
static CGS_Error count_lines(CGS_Writer *dst, CGS_StrView data) {
  unsigned int *lines = ((CGS_CustomWriter *)dst)->ctx;
  *lines += cgs_count(data, "\n");
  return (CGS_Error){CGS_OK};
}
unsigned int lines = 0;
CGS_CustomWriter writer = {.base = {.write = count_lines}, .ctx = &lines};
cgs_appendf(&writer, "id: %[]\n  email: %[]\n", 42, "a@b.c");
assert(lines == 2);
```

<a id="CGS_AppenderState"></a>

## `CGS_AppenderState`

### Description

Storage for the bookkeeping of an appender created with <a href="#cgs_appender">`cgs_appender`</a>. It must stay valid until
the appender is committed with <a href="#cgs_commit_appender">`cgs_commit_appender`</a>.

<a id="CGS_Result"></a>

## `CGS_Result`

### Description

<a href="#CGS_Result">`CGS_Result(T)`</a> is a struct holding a <a href="#CGS_Error">`CGS_Error`</a> in `err` and a value of type T in `val`. Unless
stated otherwise, `val` is only meaningful when `err.ec` is `CGS_OK`.

<a id="cgs_nfmt_t"></a>

## `cgs_nfmt_t`

### Description

Refers to the type returned by <a href="#cgs_nfmt">`cgs_nfmt`</a> for a number of type T and the conversion character
`fmt_char`. The conversion character is part of the type, so `fmt_char` must be a compile-time
constant.


# API Reference
- <a href="#cgs_get_default_allocator">`cgs_get_default_allocator`</a>
- <a href="#cgs_alloc">`cgs_alloc`</a>
- <a href="#cgs_dealloc">`cgs_dealloc`</a>
- <a href="#cgs_realloc">`cgs_realloc`</a>
- <a href="#cgs_alloc_bytes">`cgs_alloc_bytes`</a>
- <a href="#cgs_dealloc_bytes">`cgs_dealloc_bytes`</a>
- <a href="#cgs_realloc_bytes">`cgs_realloc_bytes`</a>
- <a href="#cgs_len">`cgs_len`</a>
- <a href="#cgs_cap">`cgs_cap`</a>
- <a href="#cgs_chars">`cgs_chars`</a>
- <a href="#cgs_equal">`cgs_equal`</a>
- <a href="#cgs_dup">`cgs_dup`</a>
- <a href="#cgs_copy">`cgs_copy`</a>
- <a href="#cgs_putc">`cgs_putc`</a>
- <a href="#cgs_append">`cgs_append`</a>
- <a href="#cgs_appendln">`cgs_appendln`</a>
- <a href="#cgs_fwrite">`cgs_fwrite`</a>
- <a href="#cgs_fwriteln">`cgs_fwriteln`</a>
- <a href="#cgs_write">`cgs_write`</a>
- <a href="#cgs_writeln">`cgs_writeln`</a>
- <a href="#cgs_insert">`cgs_insert`</a>
- <a href="#cgs_prepend">`cgs_prepend`</a>
- <a href="#cgs_find">`cgs_find`</a>
- <a href="#cgs_count">`cgs_count`</a>
- <a href="#cgs_spn">`cgs_spn`</a>
- <a href="#cgs_cspn">`cgs_cspn`</a>
- <a href="#cgs_trim_view">`cgs_trim_view`</a>
- <a href="#cgs_trim">`cgs_trim`</a>
- <a href="#cgs_clear">`cgs_clear`</a>
- <a href="#cgs_starts_with">`cgs_starts_with`</a>
- <a href="#cgs_ends_with">`cgs_ends_with`</a>
- <a href="#cgs_map_chars">`cgs_map_chars`</a>
- <a href="#cgs_tolower">`cgs_tolower`</a>
- <a href="#cgs_toupper">`cgs_toupper`</a>
- <a href="#cgs_replace">`cgs_replace`</a>
- <a href="#cgs_replace_first">`cgs_replace_first`</a>
- <a href="#cgs_replace_range">`cgs_replace_range`</a>
- <a href="#cgs_split">`cgs_split`</a>
- <a href="#cgs_split_foreach">`cgs_split_foreach`</a>
- <a href="#cgs_join">`cgs_join`</a>
- <a href="#cgs_skip">`cgs_skip`</a>
- <a href="#cgs_skip_any">`cgs_skip_any`</a>
- <a href="#cgs_advance">`cgs_advance`</a>
- <a href="#cgs_starts_with_tokens">`cgs_starts_with_tokens`</a>
- <a href="#cgs_find_tokens">`cgs_find_tokens`</a>
- <a href="#cgs_del">`cgs_del`</a>
- <a href="#cgs_fread_until">`cgs_fread_until`</a>
- <a href="#cgs_append_fread_until">`cgs_append_fread_until`</a>
- <a href="#cgs_fread_line">`cgs_fread_line`</a>
- <a href="#cgs_append_fread_line">`cgs_append_fread_line`</a>
- <a href="#cgs_read_until">`cgs_read_until`</a>
- <a href="#cgs_append_read_until">`cgs_append_read_until`</a>
- <a href="#cgs_read_line">`cgs_read_line`</a>
- <a href="#cgs_append_read_line">`cgs_append_read_line`</a>
- <a href="#cgs_writer">`cgs_writer`</a>
- <a href="#cgs_writer_ptr">`cgs_writer_ptr`</a>
- <a href="#cgs_strv_arr_from">`cgs_strv_arr_from`</a>
- <a href="#cgs_strv_arr">`cgs_strv_arr`</a>
- <a href="#cgs_strbuf_init_from_cstr">`cgs_strbuf_init_from_cstr`</a>
- <a href="#cgs_strbuf_init_from_buf">`cgs_strbuf_init_from_buf`</a>
- <a href="#cgs_mutstr_ref">`cgs_mutstr_ref`</a>
- <a href="#cgs_appender">`cgs_appender`</a>
- <a href="#cgs_commit_appender">`cgs_commit_appender`</a>
- <a href="#cgs_strv">`cgs_strv`</a>
- <a href="#cgs_zstrv">`cgs_zstrv`</a>
- <a href="#cgs_dstr_init">`cgs_dstr_init`</a>
- <a href="#cgs_dstr_init_from">`cgs_dstr_init_from`</a>
- <a href="#cgs_dstr_deinit">`cgs_dstr_deinit`</a>
- <a href="#cgs_dstr_shrink_to_fit">`cgs_dstr_shrink_to_fit`</a>
- <a href="#cgs_dstr_ensure_cap">`cgs_dstr_ensure_cap`</a>
- <a href="#cgs_tostr_many">`cgs_tostr_many`</a>
- <a href="#cgs_append_tostr_many">`cgs_append_tostr_many`</a>
- <a href="#cgs_fmt">`cgs_fmt`</a>
- <a href="#cgs_sprintf">`cgs_sprintf`</a>
- <a href="#cgs_sprintfln">`cgs_sprintfln`</a>
- <a href="#cgs_appendf">`cgs_appendf`</a>
- <a href="#cgs_appendfln">`cgs_appendfln`</a>
- <a href="#cgs_fprintf">`cgs_fprintf`</a>
- <a href="#cgs_fprintfln">`cgs_fprintfln`</a>
- <a href="#cgs_printf">`cgs_printf`</a>
- <a href="#cgs_printfln">`cgs_printfln`</a>
- <a href="#cgs_asprintf">`cgs_asprintf`</a>
- <a href="#cgs_nfmt">`cgs_nfmt`</a>
- <a href="#cgs_arrfmt">`cgs_arrfmt`</a>
- <a href="#cgs_alignfmt">`cgs_alignfmt`</a>
- <a href="#cgs_repeatfmt">`cgs_repeatfmt`</a>
- <a href="#cgs_tostr">`cgs_tostr`</a>
- <a href="#cgs_append_tostr">`cgs_append_tostr`</a>
- <a href="#cgs_appendln_tostr">`cgs_appendln_tostr`</a>
- <a href="#cgs_fwrite_tostr">`cgs_fwrite_tostr`</a>
- <a href="#cgs_fwriteln_tostr">`cgs_fwriteln_tostr`</a>
- <a href="#cgs_write_tostr">`cgs_write_tostr`</a>
- <a href="#cgs_writeln_tostr">`cgs_writeln_tostr`</a>
- <a href="#cgs_has_tostr">`cgs_has_tostr`</a>
- <a href="#cgs_tostr_len">`cgs_tostr_len`</a>


<a id="cgs_get_default_allocator"></a>
## `cgs_get_default_allocator`
### Synopsis
```c++
CGS_Allocator *cgs_get_default_allocator();
```

### Description

Gets a pointer to the default allocator, which is stored as a thread-local global object.
### Return

The default <a href="#CGS_Allocator">`CGS_Allocator*`</a>.

<a id="cgs_alloc"></a>
## `cgs_alloc`
### Synopsis
```c++
CGS_Allocation cgs_alloc(CGS_Allocator *allocator, typename T, size_t n);
```

### Description

Invokes the alloc callback of `allocator` to allocate `sizeof(T) * n` bytes with an alignment
of `alignof(T)`.
### Return

The <a href="#CGS_Allocation">`CGS_Allocation`</a> returned by the alloc callback.

<a id="cgs_dealloc"></a>
## `cgs_dealloc`
### Synopsis
```c++
void cgs_dealloc(CGS_Allocator *allocator, void *p, typename T, size_t n);
```

### Description

Invokes the dealloc callback of `allocator` to deallocate `p` of size `sizeof(T) * n`.
### Return

None.

<a id="cgs_realloc"></a>
## `cgs_realloc`
### Synopsis
```c++
CGS_Allocation cgs_realloc(CGS_Allocator *allocator, void *p, typename T, size_t old_n, size_t new_n);
```

### Description

Invokes the realloc callback of `allocator` to reallocate `p` from `sizeof(T) * old_n` bytes
to `sizeof(T) * new_n` bytes, with an alignment of `alignof(T)`.
### Return

The <a href="#CGS_Allocation">`CGS_Allocation`</a> returned by the realloc callback.

<a id="cgs_alloc_bytes"></a>
## `cgs_alloc_bytes`
### Synopsis
```c++
CGS_Allocation cgs_alloc_bytes(CGS_Allocator *allocator, size_t n);
```

### Description

Invokes the alloc callback of `allocator` to allocate `n` bytes with an alignment of
`alignof(max_align_t)`.
### Return

The <a href="#CGS_Allocation">`CGS_Allocation`</a> returned by the alloc callback.

<a id="cgs_dealloc_bytes"></a>
## `cgs_dealloc_bytes`
### Synopsis
```c++
void cgs_dealloc_bytes(CGS_Allocator *allocator, void *p, size_t n);
```

### Description

Invokes the dealloc callback of `allocator` to deallocate `p` of size `n`.
### Return

None.

<a id="cgs_realloc_bytes"></a>
## `cgs_realloc_bytes`
### Synopsis
```c++
CGS_Allocation cgs_realloc_bytes(CGS_Allocator *allocator, void *p, size_t old_n, size_t new_n);
```

### Description

Invokes the realloc callback of `allocator` to reallocate `p` from `old_n` bytes to `new_n`
bytes, with an alignment of `alignof(max_align_t)`.
### Return

The <a href="#CGS_Allocation">`CGS_Allocation`</a> returned by the realloc callback.

<a id="cgs_len"></a>
## `cgs_len`
### Synopsis
```c++
unsigned int cgs_len(anystr_t src);
```

### Description

Gets the length of `src`. For `[const] [unsigned] char *` and `char` arrays, it is computed with
strlen.
### Return

The length of `src`.

<a id="cgs_cap"></a>
## `cgs_cap`
### Synopsis
```c++
unsigned int cgs_cap(zstr_t src);
```

### Description

Gets the capacity of `src`.
### Return

- For `[const] [unsigned] char *`, its length + 1, computed with strlen.
- For a <a href="#CGS_ZStrView">`CGS_ZStrView`</a>, its length + 1.
- For a `char` array, its size.
- Otherwise, its `cap` member.

<a id="cgs_chars"></a>
## `cgs_chars`
### Synopsis
```c++
char *cgs_chars(zstr_t src);
```

### Description

Gets a pointer to the characters of `src`, which are null-terminated.
### Return

A pointer to the first character of `src`. It is valid only as long as the data of `src` is,
and for a <a href="#CGS_DStr">`CGS_DStr`</a>, only until it is reallocated.

<a id="cgs_equal"></a>
## `cgs_equal`
### Synopsis
```c++
bool cgs_equal(anystr_t a, anystr_t b);
```

### Description

Checks whether `a` and `b` have the same length and the same characters, compared byte by
byte.
### Return

`true` if `a` and `b` are equal, `false` otherwise.

<a id="cgs_dup"></a>
## `cgs_dup`
### Synopsis
```c++
CGS_DStr cgs_dup(anystr_t src, CGS_Allocator *allocator = cgs_get_default_allocator());
```

### Description

Alias for <a href="#cgs_dstr_init_from">`cgs_dstr_init_from`</a>.
### Return

Same as <a href="#cgs_dstr_init_from">`cgs_dstr_init_from`</a>.

<a id="cgs_copy"></a>
## `cgs_copy`
### Synopsis
```c++
CGS_Error cgs_copy(mutstr_t dst, anystr_t src);
```

### Description

Replaces the contents of `dst` with a copy of `src`. `src` may overlap `dst`.
### Return

- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_putc"></a>
## `cgs_putc`
### Synopsis
```c++
CGS_Error cgs_putc(writer_t dst, char c);
```

### Description

Appends the character `c` to `dst`.
### Return

- If `dst` is a fixed-capacity string that is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- If writing to a `FILE*` fails, `CGS_IO_ERROR` is returned.
- If `dst` is a custom writer, the error its write callback returns is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_append"></a>
<a id="cgs_appendln"></a>
<a id="cgs_fwrite"></a>
<a id="cgs_fwriteln"></a>
<a id="cgs_write"></a>
<a id="cgs_writeln"></a>
## `cgs_append`, `cgs_appendln`, `cgs_fwrite`, `cgs_fwriteln`, `cgs_write`, `cgs_writeln`
### Synopsis
1.

```c++
CGS_Error cgs_append(writer_t dst, anystr_t src);
```
2.

```c++
CGS_Error cgs_appendln(writer_t dst, anystr_t src);
```
3.

```c++
CGS_Error cgs_fwrite(FILE *dst, anystr_t src);
```
4.

```c++
CGS_Error cgs_fwriteln(FILE *dst, anystr_t src);
```
5.

```c++
CGS_Error cgs_write(anystr_t src);
```
6.

```c++
CGS_Error cgs_writeln(anystr_t src);
```

### Description

1. Appends `src` to `dst`. If `dst` is a string, `src` may overlap it.
2. Same as (1), but then appends `'\n'`.
3. Same as (1), but `dst` is a `FILE*`.
4. Same as (2), but `dst` is a `FILE*`.
5. Same as (3), but writes to stdout.
6. Same as (4), but writes to stdout.

### Return

- If the destination is a fixed-capacity string that is too small, `CGS_DST_TOO_SMALL` is returned.
- If the destination is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- If writing to a `FILE*` fails, `CGS_IO_ERROR` is returned.
- If the destination is a custom writer, the error its write callback returns is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_insert"></a>
## `cgs_insert`
### Synopsis
```c++
CGS_Error cgs_insert(mutstr_t dst, anystr_t src, unsigned int idx);
```

### Description

Inserts `src` into `dst` at index `idx`, shifting the characters after it to the right.
`src` may overlap `dst`. If `dst` has a fixed capacity that is too small, only the first part
of `src` that fits is inserted, and no characters of `dst` are lost.
### Return

- If `idx` is greater than the length of `dst`, `CGS_INDEX_OUT_OF_BOUNDS` is returned.
- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

`CGS_INDEX_OUT_OF_BOUNDS` is also checked with cgs_assert, which stops the program by default.
It is only returned if cgs_assert is defined in cgs.c to not stop it.

<a id="cgs_prepend"></a>
## `cgs_prepend`
### Synopsis
```c++
CGS_Error cgs_prepend(mutstr_t dst, anystr_t src);
```

### Description

Inserts `src` at the start of `dst`. Identical to <a href="#cgs_insert">`cgs_insert(dst, src, 0)`</a>.
### Return

- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_find"></a>
## `cgs_find`
### Synopsis
1.

```c++
CGS_Result(unsigned) cgs_find(anystr_t hay, anystr_t needle);
```
2.

```c++
CGS_Result(unsigned) cgs_find(anystr_t hay, char needle);
```

### Description

1. Finds the first occurrence of `needle` in `hay`. An empty `needle` is found at index 0.
2. Same as (1), but `needle` is a single character.

### Return

- `.err.ec`: `CGS_OK` if `needle` is found, otherwise `CGS_NOT_FOUND`.
- `.val`: On `CGS_OK`, the index in `hay` where that first occurrence starts.

<a id="cgs_count"></a>
## `cgs_count`
### Synopsis
1.

```c++
unsigned int cgs_count(anystr_t hay, anystr_t needle);
```
2.

```c++
unsigned int cgs_count(anystr_t hay, char needle);
```

### Description

1. Counts the non-overlapping occurrences of `needle` in `hay`, scanning left to right.
An empty `needle` matches at every index from 0 to the length of `hay`, inclusive.
2. Same as (1), but `needle` is a single character.

### Return

The number of occurrences.
### Examples

```c
assert(cgs_count("aaaa", "aa") == 2);
assert(cgs_count("a,b,c", ',') == 2);
```



<a id="cgs_spn"></a>
## `cgs_spn`
### Synopsis
1.

```c++
CGS_StrView cgs_spn(anystr_t src, anystr_t charset);
```
2.

```c++
CGS_StrView cgs_spn(CGS_StrView *src, anystr_t charset);
```
3.

```c++
CGS_StrView cgs_spn(CGS_ZStrView *src, anystr_t charset);
```

### Description

1. Finds the longest leading section of `src` that only contains characters found in `charset`.
2. Same as (1), but for the view that `src` points to, which is then moved past the section.
3. Same as (2), but `src` points to a <a href="#CGS_ZStrView">`CGS_ZStrView`</a>.

### Return

A <a href="#CGS_StrView">`CGS_StrView`</a> of that section. It is empty if the string doesn't start with a character of
`charset`.
### Examples

```c
CGS_StrView walk = cgs_strv("123abc");
CGS_StrView digits = cgs_spn(&walk, "0123456789");
assert(cgs_equal(digits, "123") && cgs_equal(walk, "abc"));
```



<a id="cgs_cspn"></a>
## `cgs_cspn`
### Synopsis
1.

```c++
CGS_StrView cgs_cspn(anystr_t src, anystr_t charset);
```
2.

```c++
CGS_StrView cgs_cspn(CGS_StrView *src, anystr_t charset);
```
3.

```c++
CGS_StrView cgs_cspn(CGS_ZStrView *src, anystr_t charset);
```

### Description

1. Finds the longest leading section of `src` that contains no characters found in `charset`.
2. Same as (1), but for the view that `src` points to, which is then moved past the section.
3. Same as (2), but `src` points to a <a href="#CGS_ZStrView">`CGS_ZStrView`</a>.

### Return

A <a href="#CGS_StrView">`CGS_StrView`</a> of that section. It is empty if the string starts with a character of
`charset`, and it is all of the string if it has none.

<a id="cgs_trim_view"></a>
## `cgs_trim_view`
### Synopsis
```c++
CGS_StrView cgs_trim_view(anystr_t src);
```

### Description

Gets a view of `src` without its leading and trailing whitespace characters, as defined by
`isspace`.
### Return

A <a href="#CGS_StrView">`CGS_StrView`</a> into `src`. It is empty if `src` is empty or contains only whitespace.

<a id="cgs_trim"></a>
## `cgs_trim`
### Synopsis
```c++
CGS_Error cgs_trim(mutstr_t dst);
```

### Description

Removes the leading and trailing whitespace characters of `dst`, as defined by `isspace`.
### Return

Always `CGS_OK`.

<a id="cgs_clear"></a>
## `cgs_clear`
### Synopsis
```c++
CGS_Error cgs_clear(mutstr_t dst);
```

### Description

Sets the length of `dst` to zero and, if its capacity is not 0, its first byte to `'\0'`.
### Return

Always `CGS_OK`.

<a id="cgs_starts_with"></a>
## `cgs_starts_with`
### Synopsis
1.

```c++
bool cgs_starts_with(anystr_t src, anystr_t start);
```
2.

```c++
bool cgs_starts_with(anystr_t src, char start);
```

### Description

1. Checks if `src` starts with `start`. An empty `start` is always a match.
2. Same as (1), but `start` is a single character.

### Return

`true` if `src` starts with `start`, `false` otherwise.

<a id="cgs_ends_with"></a>
## `cgs_ends_with`
### Synopsis
1.

```c++
bool cgs_ends_with(anystr_t src, anystr_t end);
```
2.

```c++
bool cgs_ends_with(anystr_t src, char end);
```

### Description

1. Checks if `src` ends with `end`. An empty `end` is always a match.
2. Same as (1), but `end` is a single character.

### Return

`true` if `src` ends with `end`, `false` otherwise.

<a id="cgs_map_chars"></a>
## `cgs_map_chars`
### Synopsis
```c++
CGS_Error cgs_map_chars(mutstr_t dst, bool (*map_fn)(char*, void*), void *arg = NULL);
```

### Description

Calls `map_fn` on each character of `dst`, from first to last, passing a pointer to the
character, which `map_fn` may modify, and `arg`. Iteration stops early if `map_fn` returns
false.
### Return

- If `map_fn` returns false, `CGS_CALLBACK_EXIT` is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_tolower"></a>
## `cgs_tolower`
### Synopsis
```c++
CGS_Error cgs_tolower(mutstr_t dst);
```

### Description

Converts each character of `dst` to lowercase, as defined by `tolower`.
### Return

Always `CGS_OK`.

<a id="cgs_toupper"></a>
## `cgs_toupper`
### Synopsis
```c++
CGS_Error cgs_toupper(mutstr_t dst);
```

### Description

Converts each character of `dst` to uppercase, as defined by `toupper`.
### Return

Always `CGS_OK`.

<a id="cgs_replace"></a>
## `cgs_replace`
### Synopsis
```c++
CGS_Result(unsigned) cgs_replace(mutstr_t dst, anystr_t target, anystr_t replacement);
```

### Description

Replaces every non-overlapping occurrence of `target` in `dst` with `replacement`, scanning
left to right. Text that was inserted is not searched again. An empty `target` matches at
every index from 0 to the length of `dst`, inclusive. If `dst` has a fixed capacity that is
too small, occurrences are replaced in order until `dst` is full. The occurrence where it
fills up gets only the first part of `replacement` that fits, the occurrences after it are
left as they are, and no other characters of `dst` are lost.
### Return

- If `target` or `replacement` overlaps `dst`, `.err.ec` is `CGS_ALIASING_ERROR`. This is also
  checked with cgs_assert, which stops the program by default, so the error is only returned if
  cgs_assert is predefined to not stop it.
- If a fixed-capacity `dst` is too small, `.err.ec` is `CGS_DST_TOO_SMALL` and `.val` is the
  number of occurrences replaced, counting the partly replaced one.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `.err.ec` is `CGS_ALLOC_ERROR`. Occurrences
  replaced before the failure stay replaced, and the rest are left as they are.
- Otherwise, `.err.ec` is `CGS_OK`

`.val` is the number of replacements.

<a id="cgs_replace_first"></a>
## `cgs_replace_first`
### Synopsis
```c++
CGS_Error cgs_replace_first(mutstr_t dst, anystr_t target, anystr_t replacement);
```

### Description

Replaces the first occurrence of `target` in `dst` with `replacement`. An empty `target` is
found at index 0, so `replacement` is inserted at the start. `target` and `replacement` may
overlap `dst`. If `dst` has a fixed capacity that is too small, only the first part of
`replacement` that fits is inserted, and no characters of `dst` after the occurrence are lost.
### Return

- If `target` is not found in `dst`, `CGS_NOT_FOUND` is returned.
- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_replace_range"></a>
## `cgs_replace_range`
### Synopsis
```c++
CGS_Error cgs_replace_range(mutstr_t dst, unsigned int begin, unsigned int end, anystr_t replacement);
```

### Description

Replaces the range [begin, end) of `dst` with `replacement`, which may overlap `dst`. If `dst`
has a fixed capacity that is too small, only the first part of `replacement` that fits is
inserted, and no characters of `dst` after the range are lost.
### Return

- If `begin` or `end` is greater than the length of `dst`, `CGS_INDEX_OUT_OF_BOUNDS` is returned.
- If `begin` is greater than `end`, `CGS_BAD_RANGE` is returned.
- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

`CGS_INDEX_OUT_OF_BOUNDS` and `CGS_BAD_RANGE` are also checked with cgs_assert, which stops the
program by default. They are only returned if cgs_assert is defined in cgs.c to not stop it.

<a id="cgs_split"></a>
## `cgs_split`
### Synopsis
```c++
CGS_StrViewArray cgs_split(anystr_t src, anystr_t delim, CGS_Allocator *allocator = cgs_get_default_allocator());
```

### Description

Splits `src` at every non-overlapping occurrence of `delim`, scanning left to right. Empty
substrings are kept. If `delim` is empty, `src` is split into its individual characters. The
array is allocated with `allocator`.
### Return

A <a href="#CGS_StrViewArray">`CGS_StrViewArray`</a> of views into `src`. The views are valid only as long as `src` is. Release
the array with <a href="#cgs_dealloc">`cgs_dealloc(allocator, arr.strs, CGS_StrView, arr.cap)`</a> when done. This only
frees the array of views, not `src`. If allocation fails, its `strs` is NULL and its length
and capacity are 0.

<a id="cgs_split_foreach"></a>
## `cgs_split_foreach`
### Synopsis
```c++
cgs_split_foreach(anystr_t src, anystr_t delim, name);
```

### Description

Expands into a loop header that iterates over the same substrings that <a href="#cgs_split">`cgs_split`</a> returns for
`src` and `delim`, in order, without allocating. In each iteration, `name` is a <a href="#CGS_StrView">`CGS_StrView`</a> of
the current substring.
### Return

None.
### Examples

```c
unsigned int n = 0;
cgs_split_foreach("a,b,,c", ",", part)
    n++;
assert(n == 4);
```



<a id="cgs_join"></a>
## `cgs_join`
### Synopsis
```c++
CGS_Error cgs_join(mutstr_t dst, CGS_StrViewArray arr, anystr_t delim);
```

### Description

Clears `dst`, then writes the strings in `arr` to it in order, with `delim` between each pair.
No `delim` is written before the first string or after the last. If `arr` is empty, `dst` is
left empty. The strings in `arr` and `delim` must not overlap `dst`.
### Return

- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.
### Examples

```c
CGS_DStr s = cgs_dstr_init();
cgs_join(&s, cgs_strv_arr("a", "b", "c"), ", ");
assert(cgs_equal(&s, "a, b, c"));
```



<a id="cgs_skip"></a>
## `cgs_skip`
### Synopsis
1.

```c++
CGS_ZStrView cgs_skip(zstr_t src, char delim);
```
2.

```c++
CGS_StrView cgs_skip(anystr_t src, char delim);
```
3.

```c++
void cgs_skip(CGS_StrView *src, char delim);
```
4.

```c++
void cgs_skip(CGS_ZStrView *src, char delim);
```

### Description

1. Skips the leading occurrences of `delim` in `src`. The result is null-terminated, like
`src`.
2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
the case only for a <a href="#CGS_StrView">`CGS_StrView`</a>.
3. Same as (2), but moves the view that `src` points to instead of returning a new one.
4. Same as (3), but `src` points to a <a href="#CGS_ZStrView">`CGS_ZStrView`</a>.

### Return

1. A <a href="#CGS_ZStrView">`CGS_ZStrView`</a> of `src` after its leading occurrences of `delim`.
2. A <a href="#CGS_StrView">`CGS_StrView`</a> of `src` after its leading occurrences of `delim`.
3. None.
4. None.

### Examples

```c
CGS_ZStrView s = cgs_skip("    hello world", ' ');
assert(cgs_equal(s, "hello world"));
```

```c
CGS_StrView walk = cgs_strv("    hello world");
cgs_skip(&walk, ' ');
assert(cgs_equal(walk, "hello world"));
```



<a id="cgs_skip_any"></a>
## `cgs_skip_any`
### Synopsis
1.

```c++
CGS_ZStrView cgs_skip_any(zstr_t src, anystr_t charset);
```
2.

```c++
CGS_StrView cgs_skip_any(anystr_t src, anystr_t charset);
```
3.

```c++
void cgs_skip_any(CGS_StrView *src, anystr_t charset);
```
4.

```c++
void cgs_skip_any(CGS_ZStrView *src, anystr_t charset);
```

### Description

1. Skips the leading characters of `src` that are found in `charset`. The result is
null-terminated, like `src`.
2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
the case only for a <a href="#CGS_StrView">`CGS_StrView`</a>.
3. Same as (2), but moves the view that `src` points to instead of returning a new one.
4. Same as (3), but `src` points to a <a href="#CGS_ZStrView">`CGS_ZStrView`</a>.

### Return

1. A <a href="#CGS_ZStrView">`CGS_ZStrView`</a> of `src` after its leading characters found in `charset`.
2. A <a href="#CGS_StrView">`CGS_StrView`</a> of `src` after its leading characters found in `charset`.
3. None.
4. None.

### Examples

```c
CGS_ZStrView s = cgs_skip_any("\n\n    hello world", " \n");
assert(cgs_equal(s, "hello world"));
```

```c
CGS_StrView walk = cgs_strv("\n\n    hello world");
cgs_skip_any(&walk, " \n");
assert(cgs_equal(walk, "hello world"));
```



<a id="cgs_advance"></a>
## `cgs_advance`
### Synopsis
1.

```c++
CGS_ZStrView cgs_advance(zstr_t src, unsigned int by);
```
2.

```c++
CGS_StrView cgs_advance(anystr_t src, unsigned int by);
```
3.

```c++
void cgs_advance(CGS_StrView *src, unsigned int by);
```
4.

```c++
void cgs_advance(CGS_ZStrView *src, unsigned int by);
```

### Description

1. Gets a view of `src` that starts `by` characters forward. The view is null-terminated,
like `src`. `by` must not be greater than the length of `src`, which is checked with
cgs_assert. It stops the program by default.
2. Same as (1), but only used when `src` is not guaranteed to be null-terminated, which is
the case only for a <a href="#CGS_StrView">`CGS_StrView`</a>.
3. Same as (2), but moves the view that `src` points to instead of returning a new one.
4. Same as (3), but `src` points to a <a href="#CGS_ZStrView">`CGS_ZStrView`</a>.

### Return

1. A <a href="#CGS_ZStrView">`CGS_ZStrView`</a> of `src` that starts `by` characters forward.
2. A <a href="#CGS_StrView">`CGS_StrView`</a> of `src` that starts `by` characters forward.
3. None.
4. None.

### Examples

```c
CGS_StrView s = cgs_strv("> command");
if (cgs_starts_with(s, "> "))
  cgs_advance(&s, 2);
assert(cgs_equal(s, "command"));
```

```c
assert(cgs_equal(cgs_advance("> command", 2), "command"));
```



<a id="cgs_starts_with_tokens"></a>
## `cgs_starts_with_tokens`
### Synopsis
```c++
CGS_Result(unsigned) cgs_starts_with_tokens(anystr_t src, anystr_t delim_charset, ...anystr_t tokens);
```

### Description

Checks whether `src` begins with the sequence `tokens`, allowing characters from
`delim_charset` to appear before and between them.

- Any number of delims, including none, may precede each token.
- Tokens are otherwise matched exactly (case-sensitive).
- A token that starts or ends with delims requires a boundary there. A boundary is one or more
  delims in `src`, or the start or end of `src`. All the delims there are consumed.
- Requiring the same boundary twice has no effect, so `"else"`, `" "`, `"if"` is the same as
  `"else "`, `"if"`.
### Return

- `.err.ec`: `CGS_OK` if `src` begins with `tokens`, otherwise `CGS_NOT_FOUND`.
- `.val`: A length measured from the start of `src`:
    - On `CGS_OK`, to the end of the match, excluding the delims consumed by a trailing boundary.
    - On `CGS_NOT_FOUND`, to the end of the last token that did match (0 if none).
### Examples

```c
CGS_Result(unsigned) a = cgs_starts_with_tokens("#include <a.h>", " \t", "#", "include");
CGS_Result(unsigned) b = cgs_starts_with_tokens("  #  include <a.h>", " \t", "#", "include");
assert(a.err.ec == CGS_OK && a.val == 8);
assert(b.err.ec == CGS_OK && b.val == 12);
```

```c
CGS_Result(unsigned) a = cgs_starts_with_tokens("else \t if (x)", " \t", "else", " ", "if", " ");
CGS_Result(unsigned) b = cgs_starts_with_tokens("elseif (x)", " \t", "else", " ", "if", " ");
CGS_Result(unsigned) c = cgs_starts_with_tokens("else iffy", " \t", "else", " ", "if", " ");
assert(a.err.ec == CGS_OK && a.val == 9);
assert(b.err.ec == CGS_NOT_FOUND && b.val == 4);
assert(c.err.ec == CGS_NOT_FOUND && c.val == 7);
```

```c
CGS_Result(unsigned) r = cgs_starts_with_tokens("SELECT * FORM users", " ", "SELECT", "*", "FROM");
assert(r.err.ec == CGS_NOT_FOUND && r.val == 8);
```



<a id="cgs_find_tokens"></a>
## `cgs_find_tokens`
### Synopsis
```c++
CGS_Result(CGS_StrView) cgs_find_tokens(anystr_t src, anystr_t delim_charset, ...anystr_t tokens);
```

### Description

Finds the first occurrence of the sequence `tokens` in `src`, using the matching rules of
<a href="#cgs_starts_with_tokens">`cgs_starts_with_tokens`</a>. Characters from `delim_charset` may appear between the tokens.

A delim at the start of the first token or the end of the last requires a boundary.
### Return

- `.err.ec`: `CGS_OK` if a match is found, otherwise `CGS_NOT_FOUND`.
- `.val`:
    - On `CGS_OK`, a view into `src` from the first to the last matched token, excluding the delims
    consumed by a leading or trailing boundary.
    - On `CGS_NOT_FOUND`, an empty view.
### Examples

```c
auto a = cgs_find_tokens("x = max(a, b);", " \t", "max", "(");
auto b = cgs_find_tokens("x = max \t (a, b);", " \t", "max", "(");
assert(a.err.ec == CGS_OK && cgs_equal(a.val, "max("));
assert(b.err.ec == CGS_OK && cgs_equal(b.val, "max \t ("));
```

```c
auto a = cgs_find_tokens("print(x);", " ", "int");
auto b = cgs_find_tokens("print(x);", " ", " ", "int", " ");
auto c = cgs_find_tokens("static int i;", " ", " ", "int", " ");
assert(a.err.ec == CGS_OK);         // found inside "print"
assert(b.err.ec == CGS_NOT_FOUND);  // no standalone "int"
assert(c.err.ec == CGS_OK && cgs_equal(c.val, "int"));
```

```c
auto r = cgs_find_tokens("SELECT * FROM t ORDER \n BY id", " \n", "ORDER", "BY");
assert(r.err.ec == CGS_OK && cgs_equal(r.val, "ORDER \n BY"));
```



<a id="cgs_del"></a>
## `cgs_del`
### Synopsis
```c++
CGS_Error cgs_del(mutstr_t dst, unsigned int begin, unsigned int end);
```

### Description

Erases the range [begin, end) of `dst`.
### Return

- If `begin` or `end` is greater than the length of `dst`, `CGS_INDEX_OUT_OF_BOUNDS` is returned.
- If `begin` is greater than `end`, `CGS_BAD_RANGE` is returned.
- Otherwise, `CGS_OK` is returned.

Both errors are also checked with cgs_assert, which stops the program by default. They are only
returned if cgs_assert is defined in cgs.c to not stop it.

<a id="cgs_fread_until"></a>
<a id="cgs_append_fread_until"></a>
<a id="cgs_fread_line"></a>
<a id="cgs_append_fread_line"></a>
<a id="cgs_read_until"></a>
<a id="cgs_append_read_until"></a>
<a id="cgs_read_line"></a>
<a id="cgs_append_read_line"></a>
## `cgs_fread_until`, `cgs_append_fread_until`, `cgs_fread_line`, `cgs_append_fread_line`, `cgs_read_until`, `cgs_append_read_until`, `cgs_read_line`, `cgs_append_read_line`
### Synopsis
1.

```c++
CGS_Error cgs_fread_until(mutstr_t dst, FILE *stream, int delim);
```
2.

```c++
CGS_Error cgs_append_fread_until(writer_t dst, FILE *stream, int delim);
```
3.

```c++
CGS_Error cgs_fread_line(mutstr_t dst, FILE *stream);
```
4.

```c++
CGS_Error cgs_append_fread_line(writer_t dst, FILE *stream);
```
5.

```c++
CGS_Error cgs_read_until(mutstr_t dst, int delim);
```
6.

```c++
CGS_Error cgs_append_read_until(writer_t dst, int delim);
```
7.

```c++
CGS_Error cgs_read_line(mutstr_t dst);
```
8.

```c++
CGS_Error cgs_append_read_line(writer_t dst);
```

### Description

1. Clears `dst`. Reads from `stream` into `dst`, up to and including the first occurrence of
`delim`. `delim` is a byte value in [0, 255], or EOF to read to the end of the stream. If
writing to `dst` fails, for example because it has a fixed capacity and is full, reading
stops, and the rest of the stream, including the character that failed to be written,
stays in it.
2. Same as (1), but appends to `dst` without clearing it.
3. Same as (1), but `delim` is `'\n'`.
4. Same as (2), but `delim` is `'\n'`.
5. Same as (1), but reads from stdin.
6. Same as (2), but reads from stdin.
7. Same as (3), but reads from stdin.
8. Same as (4), but reads from stdin.

### Return

- If `delim` is not EOF and the stream ends before it is found, `CGS_NOT_FOUND` is returned.
- If reading from the stream fails, `CGS_IO_ERROR` is returned.
- If a fixed-capacity `dst` is too small, `CGS_DST_TOO_SMALL` is returned.
- If `dst` is a <a href="#CGS_DStr">`CGS_DStr`</a> and reallocating it fails, `CGS_ALLOC_ERROR` is returned.
- If writing to any other writer fails, that error is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_writer"></a>
## `cgs_writer`
### Synopsis
1.

```c++
CGS_<T>Writer cgs_writer(writer_t writer);
```
2.

```c++
CGS_ChainWriter cgs_writer(writer_t a, writer_t b);
```

### Description

1. Creates the writer object for `writer`, which can be any <a href="#writer_t">`writer_t`</a> except a pointer to a
writer object. A writer object itself can also be passed, and is returned unchanged.
2. Creates a <a href="#CGS_ChainWriter">`CGS_ChainWriter`</a> object that writes to both `a` and `b`.

### Return

The writer object, returned by value. A pointer to it is a valid <a href="#writer_t">`writer_t`</a>.

<a id="cgs_writer_ptr"></a>
## `cgs_writer_ptr`
### Synopsis
1.

```c++
CGS_Writer *cgs_writer_ptr(writer_t writer);
```
2.

```c++
CGS_Writer *cgs_writer_ptr(writer_t a, writer_t b);
```

### Description

1. Converts the <a href="#writer_t">`writer_t`</a> into a <a href="#CGS_Writer">`CGS_Writer`</a>.
2. Combines `a` and `b` into a <a href="#CGS_ChainWriter">`CGS_ChainWriter`</a>, which writes to both.

### Return

A pointer to a <a href="#CGS_Writer">`CGS_Writer`</a>. The pointer is valid until the end of the current scope.

<a id="cgs_strv_arr_from"></a>
## `cgs_strv_arr_from`
### Synopsis
1.

```c++
CGS_StrViewArray cgs_strv_arr_from(CGS_StrView arr[N]);
```
2.

```c++
CGS_StrViewArray cgs_strv_arr_from(CGS_StrView *arr, unsigned int n);
```

### Description

1. Creates a <a href="#CGS_StrViewArray">`CGS_StrViewArray`</a> over `arr`, using N as the length.
2. Same as (1), but the length is `n`.

### Return

The constructed <a href="#CGS_StrViewArray">`CGS_StrViewArray`</a>. It is valid only as long as `arr` is.

<a id="cgs_strv_arr"></a>
## `cgs_strv_arr`
### Synopsis
```c++
CGS_StrViewArray cgs_strv_arr(...anystr_t strs);
```

### Description

Converts each passed string into a <a href="#CGS_StrView">`CGS_StrView`</a> and collects them into an array.
### Return

A <a href="#CGS_StrViewArray">`CGS_StrViewArray`</a> containing views into the passed strings.
The array is valid until the end of the current scope.

<a id="cgs_strbuf_init_from_cstr"></a>
## `cgs_strbuf_init_from_cstr`
### Synopsis
1.

```c++
CGS_StrBuf cgs_strbuf_init_from_cstr([unsigned] char cstr[N]);
```
2.

```c++
CGS_StrBuf cgs_strbuf_init_from_cstr([unsigned] char *cstr, unsigned int n);
```
3.

```c++
CGS_StrBuf cgs_strbuf_init_from_cstr([unsigned] char *cstr);
```

### Description

1. Creates a string buffer over `cstr`, keeping its contents. The length is computed with
strlen, and the capacity is the size of the passed array. `cstr` must not be NULL, and it
must contain a null terminator within its capacity.
2. Same as (1), but the capacity is `n`.
3. Same as (1), but the capacity is the length of `cstr` + 1.

### Return

The constructed <a href="#CGS_StrBuf">`CGS_StrBuf`</a>. It is valid only as long as `cstr` is.

<a id="cgs_strbuf_init_from_buf"></a>
## `cgs_strbuf_init_from_buf`
### Synopsis
1.

```c++
CGS_StrBuf cgs_strbuf_init_from_buf([unsigned] char buf[N]);
```
2.

```c++
CGS_StrBuf cgs_strbuf_init_from_buf([unsigned] char *buf, unsigned int n);
```

### Description

1. Creates an empty string buffer over `buf` by setting its first byte to `'\0'`. The capacity
is the size of the passed array. `buf` must not be NULL.
2. Same as (1), but the capacity is `n`, which must not be 0.

### Return

The constructed <a href="#CGS_StrBuf">`CGS_StrBuf`</a>. It is valid only as long as `buf` is.

<a id="cgs_mutstr_ref"></a>
## `cgs_mutstr_ref`
### Synopsis
1.

```c++
CGS_MutStrRef cgs_mutstr_ref(mutstr_t src);
```
2.

```c++
CGS_MutStrRef cgs_mutstr_ref([unsigned] char *cstr, unsigned int cap);
```

### Description

1. Creates a type-erased mutable reference to `src`.
If `src` is a <a href="#CGS_DStr">`CGS_DStr*`</a>, the reference can reallocate it, just as if the <a href="#CGS_DStr">`CGS_DStr*`</a> were passed
directly.
2. Same as (1) for `cstr`, but the capacity is `cap`, which must not be 0.

### Return

A <a href="#CGS_MutStrRef">`CGS_MutStrRef`</a> referring to the passed string. It is valid only as long as that string is.

<a id="cgs_appender"></a>
## `cgs_appender`
### Synopsis
```c++
CGS_MutStrRef cgs_appender(mutstr_t dst, CGS_AppenderState *state);
```

### Description

Creates an initially empty string over the unused space at the end of `dst`. Writes to it go
directly into the buffer of `dst`. If `dst` has a `len` member, it is only updated once you
call <a href="#cgs_commit_appender">`cgs_commit_appender(dst, appender)`</a>. The appender keeps its bookkeeping in `state`, a
<a href="#CGS_AppenderState">`CGS_AppenderState`</a> provided by the caller. If `dst` is a <a href="#CGS_DStr">`CGS_DStr*`</a>, writing to the appender
can reallocate it. Don't modify `dst` directly between creating the appender and committing it.
### Return

A <a href="#CGS_MutStrRef">`CGS_MutStrRef`</a> that writes into the tail of `dst`. It is valid only as long as both `dst` and
`state` are.

<a id="cgs_commit_appender"></a>
## `cgs_commit_appender`
### Synopsis
```c++
CGS_Error cgs_commit_appender(mutstr_t dst, CGS_MutStrRef appender);
```

### Description

Updates the length of `dst` to include what was written to `appender`, which must have been
created from `dst` by calling <a href="#cgs_appender">`cgs_appender(dst, &state)`</a>.
### Return

Always `CGS_OK`.

<a id="cgs_strv"></a>
## `cgs_strv`
### Synopsis
1.

```c++
CGS_StrView cgs_strv(anystr_t src);
```
2.

```c++
CGS_StrView cgs_strv(anystr_t src, unsigned int begin);
```
3.

```c++
CGS_StrView cgs_strv(anystr_t src, unsigned int begin, unsigned int end);
```

### Description

1. Creates a view of the whole of `src`.
2. Same as (1), but the view starts at index `begin`. `begin` must not be greater than the
length of `src`, which is checked with cgs_assert. It stops the program by default.
3. Same as (2), but the view covers the range [begin, end). `begin` must not be greater than
`end`, and `end` must not be greater than the length of `src`. Both are checked with
cgs_assert.

### Return

The constructed <a href="#CGS_StrView">`CGS_StrView`</a>. It is valid only as long as the data it views.

<a id="cgs_zstrv"></a>
## `cgs_zstrv`
### Synopsis
1.

```c++
CGS_ZStrView cgs_zstrv(zstr_t src);
```
2.

```c++
CGS_ZStrView cgs_zstrv(zstr_t src, unsigned int begin);
```

### Description

1. Creates a view of the whole of `src`.
2. Same as (1), but the view starts at index `begin`. `begin` must not be greater than the
length of `src`, which is checked with cgs_assert. It stops the program by default.

### Return

The constructed <a href="#CGS_ZStrView">`CGS_ZStrView`</a>. It is valid only as long as the data it views.

<a id="cgs_dstr_init"></a>
## `cgs_dstr_init`
### Synopsis
```c++
CGS_DStr cgs_dstr_init(unsigned int initial_cap = 0, CGS_Allocator *allocator = cgs_get_default_allocator());
```

### Description

Creates an empty <a href="#CGS_DStr">`CGS_DStr`</a> with a capacity of `initial_cap`, or 1 if `initial_cap` is 0. The
capacity includes the null terminator. `allocator` is used for its allocations.
### Return

The constructed <a href="#CGS_DStr">`CGS_DStr`</a>. Release it with <a href="#cgs_dstr_deinit">`cgs_dstr_deinit(&dstr)`</a> when done.
- On success, its `chars` is never NULL.
- If allocation fails, its `chars` is NULL and its length is 0.

<a id="cgs_dstr_init_from"></a>
## `cgs_dstr_init_from`
### Synopsis
```c++
CGS_DStr cgs_dstr_init_from(anystr_t src, CGS_Allocator *allocator = cgs_get_default_allocator());
```

### Description

Creates a dynamic string holding a copy of `src`, with a capacity of the length of `src` + 1.
`allocator` is used for its allocations.
### Return

The constructed <a href="#CGS_DStr">`CGS_DStr`</a>. Release it with <a href="#cgs_dstr_deinit">`cgs_dstr_deinit(&dstr)`</a> when done.
- On success, its `chars` is never NULL, even if `src` is empty.
- If allocation fails, its `chars` is NULL and its length is 0.

<a id="cgs_dstr_deinit"></a>
## `cgs_dstr_deinit`
### Synopsis
```c++
void cgs_dstr_deinit(CGS_DStr *dstr);
```

### Description

Releases the memory of `dstr` using its allocator. Any views or references into it become
invalid.
### Return

None.

<a id="cgs_dstr_shrink_to_fit"></a>
## `cgs_dstr_shrink_to_fit`
### Synopsis
```c++
CGS_Error cgs_dstr_shrink_to_fit(CGS_DStr *dstr);
```

### Description

Reallocates `dstr` so that its capacity is its length + 1. Any views into it become invalid.
### Return

- If reallocation fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_dstr_ensure_cap"></a>
## `cgs_dstr_ensure_cap`
### Synopsis
```c++
CGS_Error cgs_dstr_ensure_cap(CGS_DStr *dstr, unsigned int cap);
```

### Description

Grows `dstr` so that its capacity is at least `cap`, leaving its contents unchanged. Does
nothing if the capacity is already large enough. Growing may reallocate, invalidating any
views into it.
### Return

- If reallocation fails, `CGS_ALLOC_ERROR` is returned.
- Otherwise, `CGS_OK` is returned.

<a id="cgs_tostr_many"></a>
<a id="cgs_append_tostr_many"></a>
## `cgs_tostr_many`, `cgs_append_tostr_many`
### Synopsis
1.

```c++
void cgs_tostr_many(mutstr_t dst, ...stringable_t);
```
2.

```c++
void cgs_append_tostr_many(writer_t dst, ...stringable_t);
```

### Description

1. Clears `dst`. For each argument in order, invokes the tostr registered for its type,
appending to `dst`. Nothing is added between arguments. String arguments must not overlap
`dst`.
2. Same as (1), but without clearing `dst`.

### Return

None.

<a id="cgs_fmt"></a>
<a id="cgs_sprintf"></a>
<a id="cgs_sprintfln"></a>
<a id="cgs_appendf"></a>
<a id="cgs_appendfln"></a>
<a id="cgs_fprintf"></a>
<a id="cgs_fprintfln"></a>
<a id="cgs_printf"></a>
<a id="cgs_printfln"></a>
## `cgs_fmt`, `cgs_sprintf`, `cgs_sprintfln`, `cgs_appendf`, `cgs_appendfln`, `cgs_fprintf`, `cgs_fprintfln`, `cgs_printf`, `cgs_printfln`
### Synopsis
1.

```c++
CGS_Error cgs_fmt(mutstr_t dst, zstr_t fmt, ...stringable_t);
```
2.

```c++
CGS_Error cgs_sprintf(mutstr_t dst, zstr_t fmt, ...stringable_t);
```
3.

```c++
CGS_Error cgs_sprintfln(mutstr_t dst, zstr_t fmt, ...stringable_t);
```
4.

```c++
CGS_Error cgs_appendf(writer_t dst, zstr_t fmt, ...stringable_t);
```
5.

```c++
CGS_Error cgs_appendfln(writer_t dst, zstr_t fmt, ...stringable_t);
```
6.

```c++
CGS_Error cgs_fprintf(FILE *dst, zstr_t fmt, ...stringable_t);
```
7.

```c++
CGS_Error cgs_fprintfln(FILE *dst, zstr_t fmt, ...stringable_t);
```
8.

```c++
CGS_Error cgs_printf(zstr_t fmt, ...stringable_t);
```
9.

```c++
CGS_Error cgs_printfln(zstr_t fmt, ...stringable_t);
```

### Description

1. Clears `dst`, then writes `fmt` to it, replacing each format specifier with an argument
formatted by the tostr registered for its type. Arguments are counted from 0. String
arguments must not overlap `dst`.
    - `%[]` formats the argument after the one formatted last, or argument 0 if none has been
      formatted yet.
    - `%[idx]` formats argument `idx`.
    - `%[(spec)]` and `%[idx(spec)]` also pass `spec` to the tostr of the argument. `spec` may
      contain parentheses as long as they are balanced.
    - `%%` writes a single `'%'`.
2. Alias for (1).
3. Same as (1), but then appends `'\n'`.
4. Same as (1), but without clearing `dst`.
5. Same as (4), but then appends `'\n'`.
6. Same as (4), but `dst` is a `FILE*`.
7. Same as (5), but `dst` is a `FILE*`.
8. Same as (6), but writes to stdout.
9. Same as (7), but writes to stdout.

### Return

`fmt` is processed from left to right, and processing stops at the first error, which is
returned. What was written before the error stays in `dst`. The possible errors are:
- If writing to `dst` or a tostr fails, that error.
- If `fmt` is malformed, `CGS_BAD_FORMAT`.
- If `%[idx]` refers to an argument that was not passed, `CGS_INDEX_OUT_OF_BOUNDS`.
- If `%[]` is used after the last argument was formatted, `CGS_NOT_ENOUGH_ARGS`.
- If no format specifier in `fmt` has an index and not every argument was formatted,
  `CGS_TOO_MANY_ARGS`. This is only checked once all of `fmt` has been processed.

The last four are also checked with cgs_assert, which stops the program by default. They are
only returned if cgs_assert is defined in cgs.c to not stop it.

If no error occurs, `CGS_OK` is returned.
### Examples

```c
CGS_DStr s = cgs_dstr_init();
cgs_fmt(&s, "%[] + %[] = %[1] + %[0]", 1, 2);
assert(cgs_equal(&s, "1 + 2 = 2 + 1"));
```



<a id="cgs_asprintf"></a>
## `cgs_asprintf`
### Synopsis
1.

```c++
CGS_DStr cgs_asprintf(zstr_t fmt, ...stringable_t);
```
2.

```c++
CGS_DStr cgs_asprintf(CGS_Allocator *allocator, zstr_t fmt, ...stringable_t);
```

### Description

1. Creates a <a href="#CGS_DStr">`CGS_DStr`</a> using the default allocator and formats `fmt` into it, as <a href="#cgs_fmt">`cgs_fmt`</a> does.
Any error from formatting is discarded. To detect errors, call <a href="#cgs_fmt">`cgs_fmt`</a> on a <a href="#CGS_DStr">`CGS_DStr`</a>
instead.
2. Same as (1), but `allocator` is used for the <a href="#CGS_DStr">`CGS_DStr`</a>'s allocations.

### Return

The constructed <a href="#CGS_DStr">`CGS_DStr`</a>. Release it with <a href="#cgs_dstr_deinit">`cgs_dstr_deinit(&dstr)`</a> when done.
- On success, its `chars` is never NULL, even if the result is empty.
- If the initial allocation fails, its `chars` is NULL and its length is 0.
- If a later error occurs, including a failed reallocation, it holds what was formatted
  before the error.

<a id="cgs_nfmt"></a>
## `cgs_nfmt`
### Synopsis
1.

```c++
cgs_nfmt_t(T, fmt_char) cgs_nfmt(T num, constexpr char fmt_char);
```
2.

```c++
cgs_nfmt_t(F, fmt_char) cgs_nfmt(F num, constexpr char fmt_char, int precision);
```

### Description

1. Wraps `num` so that its tostr formats it according to `fmt_char`. For integers, `fmt_char`
is one of `'d'`, `'x'`, `'X'`, `'o'` or `'b'`. For float and double, it is one of `'f'`, `'F'`, `'e'`, `'E'`,
`'g'`, `'G'`, `'a'` or `'A'`.
2. Same as (1), but only for float and double, using `precision`.

### Return

An object of a <a href="#stringable_t">`stringable_t`</a> type, holding the number and, for float and double, the precision.
The conversion character is part of its type.

<a id="cgs_arrfmt"></a>
## `cgs_arrfmt`
### Synopsis
1.

```c++
CGS_ArrayFmt cgs_arrfmt(T *arr, unsigned int nb);
```
2.

```c++
CGS_ArrayFmt cgs_arrfmt(T *arr, unsigned int nb, anystr_t open, anystr_t close, anystr_t separator, anystr_t trailing_separator = "");
```

### Description

1. Wraps the first `nb` elements of `arr` so that its tostr formats them using the tostr
of T. The output is enclosed in `"{"` and `"}"`, with `", "` between elements.
2. Same as (1), but uses `open`, `close` and `separator`. `trailing_separator` is written
after the last element, before `close`.

### Return

A CGS_ArrayFmt, which is a <a href="#stringable_t">`stringable_t`</a>. It refers to the elements and strings, so it is valid
only as long as they are.

<a id="cgs_alignfmt"></a>
## `cgs_alignfmt`
### Synopsis
```c++
CGS_AlignFmt cgs_alignfmt(stringable_t obj, align_mode, unsigned int width, char fill_char = ' ');
```

### Description

Wraps `obj` so that its tostr writes it aligned within a field of `width` characters, padded
with `fill_char`. `align_mode` must be one of LEFT, RIGHT or CENTER.
### Return

An object of a <a href="#stringable_t">`stringable_t`</a> type. It holds a pointer to a local copy of `obj`, so it is valid
only until the end of the current scope.

<a id="cgs_repeatfmt"></a>
## `cgs_repeatfmt`
### Synopsis
```c++
CGS_RepeatFmt cgs_repeatfmt(stringable_t obj, unsigned int n);
```

### Description

Wraps `obj` so that its tostr writes it `n` times.
### Return

An object of a <a href="#stringable_t">`stringable_t`</a> type. It holds a pointer to a local copy of `obj`, so it is
valid only until the end of the current scope.

<a id="cgs_tostr"></a>
<a id="cgs_append_tostr"></a>
<a id="cgs_appendln_tostr"></a>
<a id="cgs_fwrite_tostr"></a>
<a id="cgs_fwriteln_tostr"></a>
<a id="cgs_write_tostr"></a>
<a id="cgs_writeln_tostr"></a>
## `cgs_tostr`, `cgs_append_tostr`, `cgs_appendln_tostr`, `cgs_fwrite_tostr`, `cgs_fwriteln_tostr`, `cgs_write_tostr`, `cgs_writeln_tostr`
### Synopsis
1.

```c++
CGS_Error cgs_tostr(mutstr_t dst, stringable_t src);
```
2.

```c++
CGS_Error cgs_append_tostr(writer_t dst, stringable_t src);
```
3.

```c++
CGS_Error cgs_appendln_tostr(writer_t dst, stringable_t src);
```
4.

```c++
CGS_Error cgs_fwrite_tostr(FILE *dst, stringable_t src);
```
5.

```c++
CGS_Error cgs_fwriteln_tostr(FILE *dst, stringable_t src);
```
6.

```c++
CGS_Error cgs_write_tostr(stringable_t src);
```
7.

```c++
CGS_Error cgs_writeln_tostr(stringable_t src);
```

### Description

1. Clears `dst`, then invokes the tostr registered for the type of `src`, appending to `dst`.
If `src` is a string, it must not overlap `dst`.
2. Same as (1), but without clearing `dst`.
3. Same as (2), but then appends `'\n'`.
4. Same as (2), but `dst` is a `FILE*`.
5. Same as (3), but `dst` is a `FILE*`.
6. Same as (4), but writes to stdout.
7. Same as (5), but writes to stdout.

### Return

The error returned by the tostr of `src`. It includes errors from writing to the destination
only if the tostr propagates them.

<a id="cgs_has_tostr"></a>
## `cgs_has_tostr`
### Synopsis
```c++
bool cgs_has_tostr(typename T);
```

### Description

Checks whether T is a <a href="#stringable_t">`stringable_t`</a>.
### Return

`true` if T is a <a href="#stringable_t">`stringable_t`</a>, `false` otherwise.

<a id="cgs_tostr_len"></a>
## `cgs_tostr_len`
### Synopsis
```c++
unsigned int cgs_tostr_len(stringable_t src);
```

### Description

Invokes the tostr registered for the type of `src` to measure its output, without writing it
anywhere.
### Return

The length that would have been written.

