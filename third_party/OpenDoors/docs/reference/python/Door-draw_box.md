# `Door.draw_box` (Python)

Draw a border and fill its interior with the current attribute.

## Synopsis

```python
door.draw_box(rect: Rect) -> None
```

## Description

Pass `Rect(left, top, right, bottom)` with zero-based, inclusive edges. The horizontal
coordinate comes first. The region from (2, 1) through (21, 5) is 20 columns wide and
five rows high. The box must fit entirely in the active window and within the first 80
columns and 25 rows, even on a larger terminal. Both dimensions must be at least two.
The operation overwrites existing cells. Save a snapshot first for a temporary
overlay.

## Return value

Returns `None` on success.

## Errors

Reversed, degenerate or oversized bounds report `ValueError`. A position outside the
active window reports `ValueError`. Missing screen capabilities can report
`Unsupported`. Pass a `Rect` instance. A plain tuple raises `TypeError`.

## Example

`door` is inside its `with` block.

```python
from opendoors import Rect

panel = Rect(2, 1, 21, 5)
door.draw_box(panel)
```

## See also

[`Door.scroll`](Door-scroll.md),
[`Door.save_screen`](Door-save_screen.md),
[`Door.set_color`](Door-set_color.md),
[`od_draw_box`](../api/od_draw_box.md),
[Python exceptions](index.md#ownership-and-errors)
