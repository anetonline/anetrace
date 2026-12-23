# `Door::draw_box` (Rust)

Draw a border and fill its interior with the current attribute.

## Synopsis

```rust
pub fn draw_box(&mut self, rect: Rect) -> Result<()>
```

Related type · [`Rect`](types.md#rect)

## Description

Pass `Rect::new(left, top, right, bottom)` with zero-based, inclusive edges. The
horizontal coordinate comes first. The region from (2, 1) through (21, 5) is 20
columns wide and five rows high. The box must fit entirely in the active window and
within the first 80 columns and 25 rows, even on a larger terminal. Both dimensions
must be at least two. The operation overwrites existing cells. Save a snapshot first
for a temporary overlay.

## Return value

Returns `Ok(())` on success.

## Errors

Reversed, degenerate or oversized bounds report `Error::InvalidParameter`. A position
outside the active window reports `Error::InvalidParameter`. Missing screen
capabilities can report `Error::NoAnsi`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let panel = Rect::new(2, 1, 21, 5);
door.draw_box(panel)?;
```

## See also

[`Door::with_window`](Door-with_window.md),
[`Door::scroll`](Door-scroll.md),
[`Door::save_screen`](Door-save_screen.md),
[`Door::set_color`](Door-set_color.md),
[`Rect::new`](Rect-new.md),
[`od_draw_box`](../api/od_draw_box.md),
[Rust errors](index.md#errors)
