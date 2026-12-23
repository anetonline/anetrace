# `Door::read_cells` (Rust)

Copy a rectangular region of the current window.

## Synopsis

```rust
pub fn read_cells(&mut self, rect: Rect) -> Result<Vec<Cell>>
```

Related types · [`Cell`](types.md#cell) · [`Rect`](types.md#rect)

## Description

The result owns one `Cell` per position, starting at the top left and
continuing across each row. Edges are zero-based and inclusive.
Each cell contains a CP437 character decoded to `char` and an attribute byte.
The cursor stays in place. In a remote session the source is the caller’s
virtual screen, which may extend beyond the local display.

## Errors

Reversed edges and out-of-window coordinates report `Error::InvalidParameter`.
A plain text session can report `Error::NoAnsi`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use opendoors::Rect;

let panel = Rect::new(4, 2, 13, 3);
let cells = door.read_cells(panel)?;
assert_eq!(cells.len(), 20);
door.write_cells(Rect::new(4, 5, 13, 6), &cells)?;
```

## See also

[`Door::cell`](Door-cell.md),
[`Door::write_cells`](Door-write_cells.md),
[`Door::save_screen`](Door-save_screen.md),
[`od_gettext`](../api/od_gettext.md),
[Rust errors](index.md#errors)
