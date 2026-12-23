# `Door::restore_local_screen` (Rust)

Redraw the legacy operator snapshot on the session display.

## Synopsis

```rust
pub fn restore_local_screen(&mut self, screen: &LocalScreen) -> Result<()>
```

Related type · [`LocalScreen`](types.md#localscreen)

## Description

**A remote caller can see the restored local contents.** Only restore
operator-only information during a local session. The current local window
must span columns 0 through 79 and have at most 25 rows. If fewer rows fit,
V6 keeps the bottom rows and adjusts the cursor. Plain text mode reconstructs
text up to the cursor without colors. The snapshot remains available for reuse.

## Errors

An incompatible local window reports `Error::InvalidParameter`.
A display failure can leave part of the screen changed.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.connection()? == opendoors::Connection::Local {
    let saved = door.save_local_screen()?;
    door.println("Press a key to return")?;
    door.read_key()?;
    door.restore_local_screen(&saved)?;
}
```

## See also

[`Door::save_local_screen`](Door-save_local_screen.md),
[`Door::restore_screen`](Door-restore_screen.md),
[`od_restore_screen`](../api/od_restore_screen.md),
[Rust errors](index.md#errors)
