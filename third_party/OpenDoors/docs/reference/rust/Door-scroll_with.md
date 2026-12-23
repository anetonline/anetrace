# `Door::scroll_with` (Rust)

Scroll a rectangle and choose how to handle newly exposed rows.

## Synopsis

```rust
pub fn scroll_with(&mut self, rect: Rect, distance: i32, mode: ScrollMode) -> Result<()>
```

Related types · [`Rect`](types.md#rect) · [`ScrollMode`](types.md#scrollmode)

## Description

Positive distances scroll up and negative distances scroll down. Zero
leaves the region alone. Movement stops at the height of the region.
`ScrollMode::Clear` blanks exposed rows with the current attribute.
Choose `ScrollMode::Overwrite` only when you will immediately replace
every exposed cell. ANSI skips the clearing pass and AVATAR still clears.
The cursor returns to its previous position.

## Errors

Reversed or out-of-window edges report `Error::InvalidParameter`.
A plain text session can report `Error::NoAnsi`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use opendoors::{Cell, Rect, ScrollMode};

let log = Rect::new(0, 1, 19, 8);
let rule = [Cell { character: '─', attribute: 7 }; 20];
door.scroll_with(log, 1, ScrollMode::Overwrite)?;
door.write_cells(Rect::new(0, 8, 19, 8), &rule)?;
```

## See also

[`Door::scroll`](Door-scroll.md),
[`Door::write_cells`](Door-write_cells.md),
[`od_scroll`](../api/od_scroll.md),
[Rust errors](index.md#errors)
