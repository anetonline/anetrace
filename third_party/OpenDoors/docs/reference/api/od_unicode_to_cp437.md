# `od_unicode_to_cp437()`

Looks up an exact CP437 equivalent for one Unicode scalar value.

## Synopsis

```c
int od_unicode_to_cp437(DWORD codepoint);
```

## Return value

Returns a byte value from 0 through 255, or -1 when the code point is
invalid or has no mapping. Check for -1 before casting the result to a byte.
ASCII controls retain their byte values. Display glyphs such as U+263A
do not become control bytes.

This function works before [`od_init()`](od_init.md). See
[`od_cp437_to_unicode()`](od_cp437_to_unicode.md) and
[`od_utf8_to_cp437()`](od_utf8_to_cp437.md).
