# `Encoding::encode` (Rust)

Encode application text for a file or record.

## Synopsis

```rust
pub fn encode(self, text: &str) -> Result<Vec<u8>>
```

Related type · [`Encoding`](types.md#encoding)

## Description

Choose CP437 for legacy data or UTF-8 to retain Unicode. No terminator is appended.
Embedded NULs are retained. There is no display, newline conversion or Telnet framing.
The operation is independent of the active session and its error policy.

## Return value

`Ok(Vec<u8>)` with the encoded bytes.

## Errors

Unrepresentable CP437 output reports `Error::Encoding`. Use [`encode_with`](Encoding-encode_with.md) to replace or skip those characters.

## Example

The CP437 byte for é is `0x82`.

```rust
let data = Encoding::Cp437.encode("Café")?;
assert_eq!(data, b"Caf\x82");
```

## See also

[`Encoding::encode_with`](Encoding-encode_with.md),
[`Encoding::decode`](Encoding-decode.md),
[`Door::write_encoded`](Door-write_encoded.md),
[Rust errors](index.md#errors)
