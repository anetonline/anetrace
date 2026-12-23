# `Door.cursor` (Python)

Read the cursor position without sending a terminal query.

## Synopsis

```python
door.cursor: tuple[int, int]
```

## Description

The result is relative to the active window. Both coordinates start at zero. The value
comes from OpenDoors’ virtual screen for remote callers and the local text screen for
local use. Direct writes to the transport or unrecognized terminal sequences can leave
the model out of sync. Read the position before drawing temporary text.

## Return value

A read-only `(row, column)` tuple of integers.

## Errors

An invalid position returned by the native model reports `ValueError`. Use the thread
and process that entered the context. Reentry, a closed owner or a different thread
raises `OwnershipError`.

## Example

`door` is inside its `with` block.

```python
saved = door.cursor
door.print("Working")
door.set_cursor(*saved)
```

## See also

[`Door.set_cursor`](Door-set_cursor.md),
[`Door.cell`](Door-cell.md),
[`od_get_cursor`](../api/od_get_cursor.md),
[Python exceptions](index.md#ownership-and-errors)
