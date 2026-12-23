# `encode_cp437` (C++20)

Encode text with a custom replacement byte or omit unmappable characters.

## Synopsis

```cpp
std::string encode_cp437(std::string_view text, std::optional<unsigned char> replacement);
```

## Description

Each unmappable character or malformed UTF-8 subpart becomes the supplied
byte. Use `std::nullopt` to omit it. A zero byte inserts a NUL.
Use [`from_utf8`](from_utf8.md) for strict conversion.

## Return value

An owned sequence of bytes. Embedded NULs are preserved. No terminator is added.

## Example

```cpp
auto with_marker = opendoors::encode_cp437("é🔑", '*'); // 82 2a
auto without = opendoors::encode_cp437("é🔑", std::nullopt); // 82
```

## See also

[`to_utf8`](to_utf8.md)
