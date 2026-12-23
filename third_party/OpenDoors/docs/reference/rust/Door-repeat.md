# `Door::repeat` (Rust)

Draw up to 255 copies of one character.

## Synopsis

```rust
pub fn repeat(&mut self, character: char, count: u8) -> Result<()>
```

## Description

The door encodes the character as a CP437 cell, even on a UTF-8 connection.
Zero copies leave the screen alone. An AVATAR terminal receives a repeat
command. Other terminals receive the expanded output. Use printable characters
for predictable results. In particular, V6 treats NUL as the end of the local
display string even though the remote transmission is counted.

## Errors

Strict encoding reports `Error::Encoding` for an unrepresentable character.
Replacement mode uses `?`. Success cannot confirm remote delivery.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.repeat('─', 40)?;
```

## See also

[`Door::print`](Door-print.md),
[`Door::write_encoded`](Door-write_encoded.md),
[`od_repeat`](../api/od_repeat.md),
[Rust errors](index.md#errors)
