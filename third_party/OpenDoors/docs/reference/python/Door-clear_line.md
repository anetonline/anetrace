# `Door.clear_line` (Python)

Erase from the cursor to the end of the current line.

## Synopsis

```python
door.clear_line() -> None
```

## Description

The cursor returns to its starting position. Text to the left stays intact. Use this
before overwriting a long value with a shorter value. In plain ASCII mode the library
sends spaces and backspaces and deliberately skips the last column to avoid wrapping
or scrolling. A clear at the final column may erase nothing.

## Return value

Returns `None` on success.

## Errors

Success does not guarantee erasure of the final column in plain mode. An operation
that triggers native shutdown reports `SessionEnded`.

## Example

On an ANSI screen with room for a status field, preserve the first eight columns.

```python
door.set_cursor(1, 8)
door.clear_line()
door.print("Ready")
```

## See also

[`Door.cursor`](Door-cursor.md),
[`Door.set_cursor`](Door-set_cursor.md),
[`Door.clear_screen`](Door-clear_screen.md),
[`od_clr_line`](../api/od_clr_line.md),
[Python exceptions](index.md#ownership-and-errors)
