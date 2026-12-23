# `Door::restore_screen` (Rust)

Redraw a previously captured session screen.

## Synopsis

```rust
pub fn restore_screen(&mut self, screen: &SavedScreen) -> Result<()>
```

Related type · [`SavedScreen`](types.md#savedscreen)

## Description

Supply an unchanged snapshot from the same session. Current rows, columns and storage
size must match. After restoring cells the library restores the saved window, cursor,
attribute and scrolling flag. Plain remote terminals receive a best-effort text
rendering. If the terminal has resized, redraw the application from its data instead.

## Return value

Returns `Ok(())` on success.

## Errors

Incompatible dimensions or size report `Error::InvalidParameter`. The opaque borrow
remains valid after the call. A failure during output can leave a partially updated
terminal.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let saved = door.save_screen()?;
door.clear_screen()?;
door.restore_screen(&saved)?;
```

## See also

[`Door::restore_local_screen`](Door-restore_local_screen.md),
[`Door::save_screen`](Door-save_screen.md),
[`Door::clear_screen`](Door-clear_screen.md),
[`od_restore_screen_ex`](../api/od_restore_screen_ex.md),
[Rust errors](index.md#errors)
