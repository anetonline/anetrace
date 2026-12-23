# `od_cp437_to_utf8()`

Converts a NUL-terminated CP437 string to UTF-8.

## Synopsis

```c
size_t od_cp437_to_utf8(char *dest, size_t dest_size,
    const char *src);
```

## Description

Supply a source string and a separate destination buffer. A nonzero
`dest_size` includes space for the terminating NUL. The function writes
the longest prefix of complete characters that fits and terminates it.
Pass `NULL` and zero for the first two arguments to measure the result.

## Return value

Returns the byte count required for the entire result, excluding the
terminator. A result at least as large as the buffer signals truncation.
If the count overflows `size_t` on a small target, the function returns
`(size_t)-1`. Check the count before adding one to allocate storage.

This function works before [`od_init()`](od_init.md). See
[`od_utf8_to_cp437()`](od_utf8_to_cp437.md) for the reverse conversion.
