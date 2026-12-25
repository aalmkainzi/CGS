# CGS - C Generic Strings

A generic string library for C23.

## Features
- Generic functions that accept different string types.
- Dynamic strings, fixed strings, and string views.
- Type-safe formatting, extensible to your own types.
- Common string utilities.

## Quick Examples
```C
#include "cgs.h"

int main()
{
    CGS_StrView s     = cgs_strv("hello, world");
    CGS_StrView hello = cgs_strv(s, 0, 5);
    CGS_StrView world = cgs_strv(s, 7);
    
    cgs_printf("%[] %[]\n", hello, world); // prints "hello world"
}

```
```C
#include "cgs.h"

int main()
{
    CGS_DStr str = cgs_dstr_init();
    
    cgs_append(&str, "world");
    cgs_prepend(&str, "hello, ");
    
    cgs_writeln(str); // prints "hello, world"
    
    cgs_dstr_deinit(&str);
}

```
```C
#include "cgs.h"

int main()
{
    cgs_printf("%[] + %[] = %[]\n", 2, 3, 5);    // prints "2 + 3 = 5"
    cgs_printf("%[1] + %[0] = %[2]\n", 2, 3, 5); // prints "3 + 2 = 5"
}

```

## Documentation
The full API reference is in [doc.md](doc.md).

## Including
If you want external linking, your options are either:
- Add cgs.c to your build, and only include cgs.h
or
- Include cgs.c in only one file, and cgs.h in other files

You can also always include cgs.c, if you define `CGS_API` as `static` before including:
```C
#define CGS_API static inline
#include "cgs.c"
```

## Try it

[godbolt link to try it out](https://godbolt.org/z/z7dGe9sWE)
