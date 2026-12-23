# `Door::scroll` (Rust)

Move the contents of a rectangle vertically.

## Synopsis

```rust
pub fn scroll(&mut self, rect: Rect, distance: i16) -> Result<()>
```

Related type · [`Rect`](types.md#rect)

## Description

Pass `Rect::new(left, top, right, bottom)` with zero-based, inclusive edges. The
horizontal coordinate comes first. The region from (2, 1) through (21, 5) is 20
columns wide and five rows high. A positive distance moves text up, a negative
distance moves it down and zero leaves cells unchanged. A distance at least the
region’s height in magnitude clears the region. New cells take the current attribute.
The cursor returns to its original position.

## Return value

Returns `Ok(())` on success.

## Errors

Reversed edges report `Error::InvalidParameter`. A position outside the active window
reports `Error::InvalidParameter`. Missing screen capabilities can report
`Error::NoAnsi`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let panel = Rect::new(2, 1, 21, 5);
door.scroll(panel, 1)?;
```

## See also

[`Door::scroll_with`](Door-scroll_with.md),
[`Door::draw_box`](Door-draw_box.md),
[`Door::set_attribute`](Door-set_attribute.md),
[`Door::cursor`](Door-cursor.md),
[`od_scroll`](../api/od_scroll.md),
[Rust errors](index.md#errors)
