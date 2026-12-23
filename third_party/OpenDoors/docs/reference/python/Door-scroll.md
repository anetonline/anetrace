# `Door.scroll` (Python)

Move the contents of a rectangle vertically.

## Synopsis

```python
door.scroll(rect: Rect, distance: int, *, overwrite: bool = False) -> None
```

## Description

Pass `Rect(left, top, right, bottom)` with zero-based, inclusive edges. The horizontal
coordinate comes first. The region from (2, 1) through (21, 5) is 20 columns wide and
five rows high. A positive distance moves text up, a negative distance moves it down
and zero leaves cells unchanged. A distance at least the region’s height in magnitude
clears the region. New cells take the current attribute. The cursor returns to its
original position. With `overwrite=True`, ANSI skips clearing the exposed
rows. Use it only when replacing every exposed cell immediately. AVATAR
still clears the exposed rows.

## Return value

Returns `None` on success.

## Errors

Reversed edges or a distance outside −2,147,483,648 through 2,147,483,647 report `ValueError`. A
position outside the active window reports `ValueError`. Missing screen capabilities
can report `Unsupported`.

## Example

`door` is inside its `with` block.

```python
from opendoors import Rect

panel = Rect(2, 1, 21, 5)
door.scroll(panel, 1)
```

## See also

[`Door.draw_box`](Door-draw_box.md),
[`Door.set_attribute`](Door-set_attribute.md),
[`Door.cursor`](Door-cursor.md),
[`od_scroll`](../api/od_scroll.md),
[Python exceptions](index.md#ownership-and-errors)
