# `Door.popup_menu` (Python)

Display a one-shot menu and return a zero-based index or navigation result.

## Synopsis

```python
door.popup_menu(menu: PopupMenu) -> int | PopupResult
```

Related types · [`PopupMenu`](types.md#popupmenu) · [`PopupResult`](types.md#popupresult)

## Description

Use 1–21 items within the first 80 columns and 25 rows. Mark a shortcut with one
caret before a character. Use Up and Down or 8 and 2 to move, Enter to choose and
optionally Escape to cancel. Pull-down mode accepts Left and Right or 4 and 6. The
covered cells are restored immediately.

## Return value

A zero-based integer index or `PopupResult.CANCELLED`, `LEFT` or `RIGHT`. Test index
zero explicitly.

## Errors

Invalid bounds, vertical bars in items, trailing or repeated carets and excessive
nesting raise `ValueError`. Plain text mode raises `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import PopupMenu

menu = PopupMenu(2, 4, ["^Open", "E^xit"], title="File", allow_cancel=True)
if door.popup_menu(menu) == 0:
    door.println("Open")
```

## See also

[`Door.display_style`](Door-display_style.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
