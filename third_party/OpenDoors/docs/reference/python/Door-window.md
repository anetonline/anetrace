# `Door.window` (Python)

Draw a temporary framed window and restore its contents on exit.

## Synopsis

```python
door.window(
    rect: Rect, title: str = '', style: WindowStyle = WindowStyle()
) -> AbstractContextManager[None]
```

Related types · [`Rect`](types.md#rect) · [`WindowStyle`](types.md#windowstyle)

## Description

Use an inclusive rectangle at least three cells wide and high within the first 80
columns and 25 rows. V6 centers and truncates the title, omitting it below seven
columns. Drawing still uses the original coordinates. Position the cursor yourself.
The frame does not clip output. Nested windows close in reverse order and restore
only covered cells, leaving cursor and attribute changes in effect.

## Return value

A single-use context manager. Entry draws the frame and yields `None`. Exit restores
the covered rectangle.

## Errors

Invalid bounds or NUL raise `ValueError`. Plain text can raise `Unsupported`. A
restoration error and a body exception are reported together.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Rect

with door.window(Rect(1, 1, 25, 5), "Confirm"):
    door.set_cursor(3, 3)
    door.print("Continue? [Y/N]")
    answer = door.answer("YN")
```

## See also

[`Door.draw_box`](Door-draw_box.md),
[`Door.read_cells`](Door-read_cells.md),
[`od_window_create`](../api/od_window_create.md),
[`od_window_remove`](../api/od_window_remove.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
