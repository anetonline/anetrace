# `Encoding::decode` (Rust)

Decode a complete record into application text.

## Synopsis

```rust
pub fn decode(self, bytes: &[u8]) -> Result<String>
```

Related type · [`Encoding`](types.md#encoding)

## Description

Select the charset of the original record. CP437 maps one byte at a time, preserving
control bytes below 32. UTF-8 requires complete character sequences. Embedded NULs are
retained. There is no display, newline conversion or Telnet framing. The operation is
independent of the active session and its error policy.

## Return value

`Ok(String)` with the decoded text.

## Errors

Malformed UTF-8 input reports `Error::Encoding`. These standalone codecs always use
strict conversion.

## Example

The CP437 byte for é is `0x82`.

```rust
let text = Encoding::Cp437.decode(b"Caf\x82")?;
assert_eq!(text, "Café");
```

## See also

[`Encoding::encode`](Encoding-encode.md),
[`Door::write_encoded`](Door-write_encoded.md),
[Rust errors](index.md#errors)
