# `Door.write_cells` (Python)

Replace an inclusive rectangle with row-major character/attribute pairs.

## Synopsis

```python
door.write_cells(rect: Rect, cells: Sequence[Cell]) -> None
```

Related types · [`Cell`](types.md#cell) · [`Rect`](types.md#rect)

## Description

Supply exactly one cell per position in row-major order. The entire rectangle is
checked and encoded before drawing. The cursor and current attribute stay in place.
OpenDoors may skip unchanged remote cells.

## Return value

Returns `None` on success.

## Errors

Invalid coordinates or counts raise `ValueError`. Strict conversion raises
`UnicodeError` before drawing. Plain text can raise `Unsupported`. AVATAR positions
beyond 255 can cause native errors.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Cell, Rect

door.write_cells(Rect(1, 2, 10, 2), [Cell("─", 14)] * 10)
```

## See also

[`Door.read_cells`](Door-read_cells.md),
[`Door.attribute`](Door-attribute.md),
[`od_puttext`](../api/od_puttext.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
