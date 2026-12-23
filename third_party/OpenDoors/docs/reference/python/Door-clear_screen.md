# `Door.clear_screen` (Python)

Erase the active output window and home the cursor.

## Synopsis

```python
door.clear_screen() -> None
```

## Description

When clearing is enabled, the upper-left position becomes row 0, column 0. Cleared
cells receive the current attribute. Operator status lines outside the active window
are preserved. In a remote session the model follows the caller’s dimensions. Some
extended launcher records carry a preference that suppresses the clear. Plain text
terminals receive a form feed when clearing is allowed.

## Return value

Returns `None` on success.

## Errors

A suppressed clear can still succeed. Do not infer terminal capabilities from success.
An operation that triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
door.clear_screen()
door.println("Main menu")
```

## See also

[`Door.clear_line`](Door-clear_line.md),
[`Door.set_cursor`](Door-set_cursor.md),
[`Door.save_screen`](Door-save_screen.md),
[`od_clr_scr`](../api/od_clr_scr.md),
[Python exceptions](index.md#ownership-and-errors)
