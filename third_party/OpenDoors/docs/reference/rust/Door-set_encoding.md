# `Door::set_encoding` (Rust)

Change the session encoding.

## Synopsis

```rust
pub fn set_encoding(&mut self, encoding: crate::Encoding) -> Result<()>
```

Related type · [`Encoding`](types.md#encoding)

## Description

Switch only when both peers expect the new encoding. Display output and remote text decoding use the new setting. Raw output bypasses conversion and screen cells retain their CP437 values.

## Errors

A pending partial character or replayed byte returns `Unsupported`. Finish reading or clear input before switching.

## Example

```rust
door.set_encoding(Encoding::Utf8)?;
```

## See also

[`Door::terminal`](Door-terminal.md),
[`DoorBuilder::encoding`](DoorBuilder-encoding.md),
[`Door::clear_input`](Door-clear_input.md)
