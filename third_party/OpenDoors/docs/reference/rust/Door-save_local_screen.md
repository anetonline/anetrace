# `Door::save_local_screen` (Rust)

Capture the legacy 80-column operator window.

## Synopsis

```rust
pub fn save_local_screen(&mut self) -> Result<LocalScreen>
```

Related type · [`LocalScreen`](types.md#localscreen)

## Description

The owned snapshot contains the local rows, cursor and current attribute.
The window must span columns 0 through 79 and contain at most 25 rows.
In a remote session this view may omit caller text or contain operator-only
content. Use `save_screen` for the complete session display.

## Errors

An incompatible local window reports `Error::InvalidParameter`.
A failed capture can report `Error::Native`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.connection()? == opendoors::Connection::Local {
    let saved = door.save_local_screen()?;
    door.clear_screen()?;
    door.restore_local_screen(&saved)?;
}
```

## See also

[`Door::save_screen`](Door-save_screen.md),
[`Door::restore_local_screen`](Door-restore_local_screen.md),
[`od_save_screen`](../api/od_save_screen.md),
[Rust errors](index.md#errors)
