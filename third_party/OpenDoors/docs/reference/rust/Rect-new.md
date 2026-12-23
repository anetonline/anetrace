# `Rect::new` (Rust)

Describe a rectangular screen region.

## Synopsis

```rust
pub const fn new(left: u16, top: u16, right: u16, bottom: u16) -> Self
```

Related type · [`Rect`](types.md#rect)

## Description

Pass `Rect::new(left, top, right, bottom)` with zero-based, inclusive edges. The
horizontal coordinate comes first. The region from (2, 1) through (21, 5) is 20
columns wide and five rows high. Columns grow to the right and rows grow down. The
constructor stores each edge. The drawing operation checks the active window and its
own size limits.

## Return value

A `Rect` with four public `u16` fields.

## Errors

Construction does not check the bounds. Reversed edges give `Error::InvalidParameter`
when used. Scrolling can use a single row. Boxes need at least two rows and two
columns.

## Example

Use an ANSI-capable door with room for the panel.

```rust
let panel = Rect::new(2, 1, 21, 5);
door.draw_box(panel)?;
```

## See also

[`Door::draw_box`](Door-draw_box.md),
[`Door::scroll`](Door-scroll.md),
[`Door::cell`](Door-cell.md),
[Rust errors](index.md#errors)
