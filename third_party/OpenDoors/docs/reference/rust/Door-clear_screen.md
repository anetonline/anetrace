# `Door::clear_screen` (Rust)

Erase the active output window and home the cursor.

## Synopsis

```rust
pub fn clear_screen(&mut self) -> Result<()>
```

## Description

When clearing is enabled, the upper-left position becomes row 0, column 0. Cleared
cells receive the current attribute. Operator status lines outside the active window
are preserved. In a remote session the model follows the caller’s dimensions. Some
extended launcher records carry a preference that suppresses the clear. Plain text
terminals receive a form feed when clearing is allowed.

## Return value

Returns `Ok(())` on success.

## Errors

A suppressed clear can still succeed. Do not infer terminal capabilities from success.
An operation that triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.clear_screen()?;
door.println("Main menu")?;
```

## See also

[`Door::clear_line`](Door-clear_line.md),
[`Door::set_cursor`](Door-set_cursor.md),
[`Door::save_screen`](Door-save_screen.md),
[`od_clr_scr`](../api/od_clr_scr.md),
[Rust errors](index.md#errors)
