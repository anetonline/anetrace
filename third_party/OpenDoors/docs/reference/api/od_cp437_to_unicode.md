# `od_cp437_to_unicode()`

Maps a CP437 byte to a Unicode scalar value.

## Synopsis

```c
DWORD od_cp437_to_unicode(BYTE character);
```

## Return value

Returns the Unicode value of the CP437 character. Bytes 0 through 127
map to their ASCII values, including NUL, DEL and the other controls.
The high half uses the same table as the display output converter.

This function works before [`od_init()`](od_init.md). Use
[`od_unicode_to_cp437()`](od_unicode_to_cp437.md) for the inverse mapping
or [`od_cp437_to_utf8()`](od_cp437_to_utf8.md) to convert a string.
