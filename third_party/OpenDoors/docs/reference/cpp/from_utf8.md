# `from_utf8` (C++20)

Encode application text for a file or record.

## Synopsis

```cpp
std::string from_utf8(std::string_view text, encoding target,
                             encoding_errors policy = encoding_errors::strict);
```

## Description

Choose CP437 for legacy data or UTF-8 to retain Unicode. No terminator is appended.
Embedded NULs are retained. There is no display, newline conversion or Telnet framing.
The operation is independent of the active session and its error policy.

## Return value

An owned `std::string` of target bytes.

## Errors

Unrepresentable CP437 output reports `errc::encoding`. The default policy is
`encoding_errors::strict`. With `replace`, malformed UTF-8 becomes U+FFFD and
unrepresentable CP437 text becomes `?`.

## Example

The CP437 byte for é is `0x82`.

```cpp
auto data = opendoors::from_utf8("Caf\xc3\xa9", opendoors::encoding::cp437);
```

## See also

[`encode_cp437`](encode_cp437.md),
[`to_utf8`](to_utf8.md),
[`door::write_encoded`](door-write_encoded.md),
[C++ exceptions](index.md#errors)
