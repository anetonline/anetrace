# `Door::local_display_is_tty` (Rust)

Check whether the local operator display uses a terminal.

## Synopsis

```rust
pub fn local_display_is_tty(&mut self) -> Result<bool>
```

## Description

Returns true only for a live Unix operator TTY. Windows, headless builds and disabled displays return false. This query says nothing about the remote caller.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.local_display_is_tty()? {
    door.write_emulated(b"Operator ready", Destination::Local)?;
}
```

## See also

[`Door::connection`](Door-connection.md),
[`Door::terminal`](Door-terminal.md),
[`od_local_display_is_tty`](../api/od_local_display_is_tty.md),
[Rust errors](index.md#errors)
