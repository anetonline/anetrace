# `Door::cursor` (Rust)

Read the cursor position without sending a terminal query.

## Synopsis

```rust
pub fn cursor(&mut self) -> Result<(u16, u16)>
```

## Description

The result is relative to the active window. Both coordinates start at zero. The value
comes from OpenDoors’ virtual screen for remote callers and the local text screen for
local use. Direct writes to the transport or unrecognized terminal sequences can leave
the model out of sync. Read the position before drawing temporary text.

## Return value

`Ok((row, column))` with two `u16` coordinates.

## Errors

An invalid position returned by the native model reports `Error::InvalidParameter`.
Borrow the active door on the opening thread. It cannot cross threads.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let (row, column) = door.cursor()?;
door.print("Working")?;
door.set_cursor(row, column)?;
```

## See also

[`Door::set_cursor`](Door-set_cursor.md),
[`Door::cell`](Door-cell.md),
[`od_get_cursor`](../api/od_get_cursor.md),
[Rust errors](index.md#errors)
