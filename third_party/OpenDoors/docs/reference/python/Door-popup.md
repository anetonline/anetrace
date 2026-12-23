# `Door.popup` (Python)

Retain the menu between selections inside a with block.

## Synopsis

```python
door.popup(menu: PopupMenu) -> AbstractContextManager[Popup]
```

Related types · [`Popup`](types.md#popup) · [`PopupMenu`](types.md#popupmenu)

## Description

The first `choose()` displays the menu. Further selections resume the highlight. Open
a nested menu through the door, up to eleven levels. Cancellation or horizontal
navigation dismisses the level. The next selection starts over. Context exit removes
any retained menu.

## Return value

A context manager yielding a `Popup` with a `choose()` method.

## Errors

Menu validation takes place on selection. A closed or covered handle raises
`OwnershipError`. Cleanup failures are grouped with a body exception.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import PopupMenu

menu = PopupMenu(2, 4, ["^Play", "E^xit"])
with door.popup(menu) as popup:
    while popup.choose() == 0:
        door.poll()
```

## See also

[`Door.popup_menu`](Door-popup_menu.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
