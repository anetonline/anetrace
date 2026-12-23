# `Encoding::encode_with` (Rust)

Encode text with a custom replacement byte or omit unmappable characters.

## Synopsis

```rust
pub fn encode_with(self, text: &str, replacement: Option<u8>) -> Vec<u8>
```

Related type · [`Encoding`](types.md#encoding)

## Description

For `Encoding::Cp437`, pass `Some(byte)` to replace each unmappable
character or `None` to omit it. `Some(0)` inserts a NUL byte.
`Encoding::Utf8` preserves all characters and ignores the replacement.
Use [`encode`](Encoding-encode.md) to report unmappable characters as errors.

## Return value

An owned sequence of bytes. Embedded NULs are preserved. No terminator is added.

## Example

```rust
use opendoors::Encoding;
assert_eq!(Encoding::Cp437.encode_with("é🔑", Some(b'*')), b"\x82*");
assert_eq!(Encoding::Cp437.encode_with("é🔑", None), b"\x82");
```

## See also

[`Encoding::decode`](Encoding-decode.md)
