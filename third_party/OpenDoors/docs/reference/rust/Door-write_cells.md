# `Door::write_cells` (Rust)

Draw a rectangle of characters and attributes.

## Synopsis

```rust
pub fn write_cells(&mut self, rect: Rect, cells: &[Cell]) -> Result<()>
```

Related types · [`Cell`](types.md#cell) · [`Rect`](types.md#rect)

## Description

Supply one cell per position, left to right across each row, starting at the
top. The rectangle uses zero-based inclusive coordinates. The door checks
the entire slice and encodes it before drawing. The caller retains ownership.
The operation preserves the cursor and current attribute. V6 can skip
unchanged portions of the remote display.

## Errors

An invalid rectangle or wrong cell count reports `Error::InvalidParameter`.
Strict encoding returns `Error::Encoding` without drawing any cells when
a character is unavailable in CP437. Replacement mode substitutes `?`.
A plain text session can report `Error::NoAnsi`. AVATAR coordinates beyond
the first 255 rows or columns can report `Error::Native`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use opendoors::{Cell, Rect};

let label = [
    Cell { character: 'O', attribute: 0x1f },
    Cell { character: 'K', attribute: 0x1e },
];
door.write_cells(Rect::new(9, 4, 10, 4), &label)?;
```

## See also

[`Door::read_cells`](Door-read_cells.md),
[`Door::set_attribute`](Door-set_attribute.md),
[`od_puttext`](../api/od_puttext.md),
[Rust errors](index.md#errors)
