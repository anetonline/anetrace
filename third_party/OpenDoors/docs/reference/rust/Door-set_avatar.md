# `Door::set_avatar` (Rust)

Change the active AVATAR capability.

## Synopsis

```rust
pub fn set_avatar(&mut self, enabled: bool) -> Result<()>
```

## Description

Use this when the caller supplies a more accurate setting than the launch record. The other graphics flags, stored RIP version and framing are independent. Future output uses the updated settings. Read a fresh terminal snapshot to see the change.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_avatar(true)?;
```

## See also

[`Door::terminal`](Door-terminal.md),
[`Door::autodetect`](Door-autodetect.md),
[`od_autodetect`](../api/od_autodetect.md),
[Rust errors](index.md#errors)
