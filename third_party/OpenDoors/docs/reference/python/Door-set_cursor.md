# `Door.set_cursor` (Python)

Move to a position in the active text window.

## Synopsis

```python
door.set_cursor(row: int, column: int) -> None
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The active window can be
smaller than the reported terminal dimensions. AVATAR addresses at most index 254 in
either direction. An invalid move leaves the cursor unchanged.

## Return value

Returns `None` on success.

## Errors

A position outside the active window reports `ValueError`. Missing screen capabilities
can report `Unsupported`. Use integer coordinates. Booleans and fractional values
raise `TypeError`.

## Example

`door` is inside its `with` block.

```python
door.set_cursor(0, 0)
door.print("Title")
```

## See also

[`Door.cursor`](Door-cursor.md),
[`Door.cell`](Door-cell.md),
[`Door.terminal`](Door-terminal.md),
[`od_set_cursor`](../api/od_set_cursor.md),
[Python exceptions](index.md#ownership-and-errors)
