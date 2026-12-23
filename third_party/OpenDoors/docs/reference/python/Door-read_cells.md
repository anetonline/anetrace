# `Door.read_cells` (Python)

Copy an inclusive rectangle in row-major order.

## Synopsis

```python
door.read_cells(rect: Rect) -> list[Cell]
```

Related types · [`Cell`](types.md#cell) · [`Rect`](types.md#rect)

## Description

Coordinates are inclusive and zero-based. The first cell is the top left. Each row
runs left to right. The virtual caller screen can extend beyond the operator display.
The cursor stays in place.

## Return value

The current `list[Cell]` value.

## Errors

Reversed or out-of-window coordinates raise `ValueError`. A plain text session can
raise `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Rect

row = door.read_cells(Rect(0, 0, 9, 0))
text = "".join(cell.character for cell in row)
```

## See also

[`Door.cell`](Door-cell.md),
[`Door.write_cells`](Door-write_cells.md),
[`Door.save_screen`](Door-save_screen.md),
[`od_gettext`](../api/od_gettext.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
