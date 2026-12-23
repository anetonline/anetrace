# `Door::set_eight_bit` (Rust)

Record the effective character framing.

## Synopsis

```rust
pub fn set_eight_bit(&mut self, enabled: bool) -> Result<()>
```

## Description

Use true when the path supports eight-bit characters. The change is visible in `terminal()?.eight_bit` and leaves text encoding, serial driver settings and Telnet BINARY unchanged.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_eight_bit(true)?;
```

## See also

[`Door::terminal`](Door-terminal.md),
[`Door::telnet_binary`](Door-telnet_binary.md),
[`od_set_user_8bit`](../api/od_set_user_8bit.md),
[Rust errors](index.md#errors)
