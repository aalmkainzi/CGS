### Types

<a id="mutstr_t">`mutstr_t`</a>: Refers to mutable string type. Can be any of:

- `char*`
- `unsigned char*`
- <a href="#CGS_StrBuf">`CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr*`</a>
- <a href="#CGS_MutStrRef">`CGS_MutStrRef`</a>

<a id="anystr_t">`anystr_t`</a>: Refers to a read-only string type. Can be any of:

- <a href="#mutstr_t">`mutstr_t`</a>
- `const char*`
- `const unsigned char*`
- <a href="#CGS_StrView">`CGS_StrView`</a>
- <a href="#CGS_ZStrView">`CGS_ZStrView`</a>
- <a href="#CGS_StrBuf">`CGS_StrBuf`</a>
- <a href="#CGS_StrBuf">`const CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr`</a>
- <a href="#CGS_DStr">`const CGS_DStr*`</a>

<a id="nulstr_t">`nulstr_t`</a>: Refers to null terminated string type. Can be any of:

- <a href="#mutstr_t">`mutstr_t`</a>
- `const char*`
- `const unsigned char*`
- <a href="#CGS_ZStrView">`CGS_ZStrView`</a>
- <a href="#CGS_StrBuf">`CGS_StrBuf`</a>
- <a href="#CGS_StrBuf">`const CGS_StrBuf*`</a>
- <a href="#CGS_DStr">`CGS_DStr`</a>
- <a href="#CGS_DStr">`const CGS_DStr*`</a>

<a id="writer_t">`writer_t`</a>: Refers to an appendable type. Can be any of:

- <a href="#mutstr_t">`mutstr_t`</a>
- `char[]` (using `sizeof` as capacity)
- `unsigned char[]` (using `sizeof` as capacity)
- `FILE*`
- `unsigned int*` (sums the number of chars to be written)
- <a href="#CGS_Writer">`CGS_Writer*`</a>
- <a href="#CGS_ChainWriter">`CGS_ChainWriter*`</a>
- <a href="#CGS_CustomWriter">`CGS_CustomWriter*`</a>

<a id="CGS_StrView">`CGS_StrView`</a>: A view into another string, defined as:
```c
typedef struct CGS_StrView
{
    const char *chars;
    unsigned int len;
} CGS_StrView;
```

### API Reference
