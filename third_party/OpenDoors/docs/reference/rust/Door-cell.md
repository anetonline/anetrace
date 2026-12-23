# `Door::cell` (Rust)

Read one character and attribute without moving the cursor.

## Synopsis

```rust
pub fn cell(&mut self, row: u16, column: u16) -> Result<Cell>
```

Related type · [`Cell`](types.md#cell)

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The library decodes one
CP437 screen byte to a character even on a UTF-8 connection. The attribute is the byte
stored at that location, which can differ from the current drawing attribute. The read
leaves the character and attribute unchanged.

## Return value

`Ok(Cell)` with `character: char` and `attribute: u8`.

## Errors

A location outside the current window reports `Error::InvalidParameter`. Failure to
read the screen can report `Error::Native`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let first = door.cell(0, 0)?;
door.set_attribute(first.attribute)?;
```

## See also

[`Door::read_cells`](Door-read_cells.md),
[`Door::cursor`](Door-cursor.md),
[`Door::set_attribute`](Door-set_attribute.md),
[`Door::save_screen`](Door-save_screen.md),
[`od_gettext`](../api/od_gettext.md),
[Rust errors](index.md#errors)
