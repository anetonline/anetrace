# `Door::set_cursor` (Rust)

Move to a position in the active text window.

## Synopsis

```rust
pub fn set_cursor(&mut self, row: u16, column: u16) -> Result<()>
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The active window can be
smaller than the reported terminal dimensions. AVATAR addresses at most index 254 in
either direction. An invalid move leaves the cursor unchanged.

## Return value

Returns `Ok(())` on success.

## Errors

A position outside the active window reports `Error::InvalidParameter`. Missing screen
capabilities can report `Error::NoAnsi`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_cursor(0, 0)?;
door.print("Title")?;
```

## See also

[`Door::cursor`](Door-cursor.md),
[`Door::cell`](Door-cell.md),
[`Door::terminal`](Door-terminal.md),
[`od_set_cursor`](../api/od_set_cursor.md),
[Rust errors](index.md#errors)
