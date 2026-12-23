# `Door::save_screen` (Rust)

Capture the entire session screen and display state.

## Synopsis

```rust
pub fn save_screen(&mut self) -> Result<SavedScreen>
```

Related type · [`SavedScreen`](types.md#savedscreen)

## Description

The snapshot owns character and attribute bytes, cursor position, window boundaries,
current attribute and scrolling state. Remote sessions use the virtual screen, which
can be larger than the local display. A local snapshot records scrolling as enabled.
The binding queries the required size, so no caller-supplied buffer is needed.

Keep this opaque value inside the session. Capture again after a resize. It is
unsuitable for persistent storage or transfer to another door.

## Return value

`Ok(SavedScreen)`. Restore by borrowing this value.

## Errors

An unavailable screen or failed native capture can report `Error::Native`. Stop if the
session ends instead of trying to restore an incomplete capture.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let saved = door.save_screen()?;
door.println("Press a key to return")?;
door.read_key()?;
door.restore_screen(&saved)?;
```

## See also

[`Door::save_local_screen`](Door-save_local_screen.md),
[`Door::screen_snapshot_size`](Door-screen_snapshot_size.md),
[`Door::restore_screen`](Door-restore_screen.md),
[`Door::terminal`](Door-terminal.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[`od_save_screen_ex`](../api/od_save_screen_ex.md),
[Rust errors](index.md#errors)
