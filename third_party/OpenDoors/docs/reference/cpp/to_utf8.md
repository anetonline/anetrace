# `to_utf8` (C++20)

Decode a complete record into application text.

## Synopsis

```cpp
std::string to_utf8(std::string_view bytes, encoding source,
                           encoding_errors policy = encoding_errors::strict);
```

## Description

Select the charset of the original record. CP437 maps one byte at a time, preserving
control bytes below 32. UTF-8 requires complete character sequences. Embedded NULs are
retained. There is no display, newline conversion or Telnet framing. The operation is
independent of the active session and its error policy.

## Return value

An owned UTF-8 `std::string`.

## Errors

Malformed UTF-8 input reports `errc::encoding`. The default policy is
`encoding_errors::strict`. With `replace`, malformed UTF-8 becomes U+FFFD and
unrepresentable CP437 text becomes `?`.

## Example

The CP437 byte for é is `0x82`.

```cpp
auto text = opendoors::to_utf8("Caf\x82", opendoors::encoding::cp437);
```

## See also

[`from_utf8`](from_utf8.md),
[`door::write_encoded`](door-write_encoded.md),
[C++ exceptions](index.md#errors)
