# `od_utf8_to_cp437()`

Converts a NUL-terminated UTF-8 string to CP437.

## Synopsis

```c
size_t od_utf8_to_cp437(char *dest, size_t dest_size,
    const char *src, unsigned char replacement);
```

## Description

Each unmappable code point or malformed UTF-8 subpart becomes one
`replacement` byte. Set it to zero to omit those characters. The converter
uses exact mappings without normalization or transliteration.

Supply a separate destination buffer. The function writes up to
`dest_size - 1` bytes and terminates them when `dest_size` is nonzero.
Pass `NULL` and zero to measure the result. No initialization is required.

## Return value

Returns the required number of bytes excluding the terminating NUL.
A result greater than or equal to the buffer size means the complete
string and its terminator would not fit.

## Example

```c
char label[40];
size_t needed = od_utf8_to_cp437(label, sizeof(label), name, '?');
if(needed < sizeof(label))
    od_disp_str(label);
```

See [`od_cp437_to_utf8()`](od_cp437_to_utf8.md) and
[`od_unicode_to_cp437()`](od_unicode_to_cp437.md).
