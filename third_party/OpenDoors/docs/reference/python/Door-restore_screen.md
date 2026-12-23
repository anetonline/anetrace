# `Door.restore_screen` (Python)

Redraw a previously captured session screen.

## Synopsis

```python
door.restore_screen(screen: SavedScreen) -> None
```

## Description

Supply an unchanged snapshot from the same session. Current rows, columns and storage
size must match. After restoring cells the library restores the saved window, cursor,
attribute and scrolling flag. Plain remote terminals receive a best-effort text
rendering. If the terminal has resized, redraw the application from its data instead.

## Return value

Returns `None` on success.

## Errors

Incompatible dimensions or size report `ValueError`. Pass a `SavedScreen` object. An
unrelated object raises `TypeError`. A failure during output can leave a partially
updated terminal.

## Example

`door` is inside its `with` block.

```python
saved = door.save_screen()
door.clear_screen()
door.restore_screen(saved)
```

## See also

[`Door.save_screen`](Door-save_screen.md),
[`Door.clear_screen`](Door-clear_screen.md),
[`od_restore_screen_ex`](../api/od_restore_screen_ex.md),
[Python exceptions](index.md#ownership-and-errors)
