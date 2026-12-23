# `Door.display_style` (Python)

Frame glyphs and built-in attributes for future drawing.

## Synopsis

```python
door.display_style: DisplayStyle
door.display_style = value
```

Related types · [`Border`](types.md#border) · [`DisplayStyle`](types.md#displaystyle)

## Description

Assign a `DisplayStyle` to change built-in chat, listing prompt, local window and
menu attributes. The nested `Border` supplies frame glyph bytes. Changes apply to
subsequent drawing.

## Return value

The current `DisplayStyle` value.

## Errors

Use unsigned bytes throughout. Invalid fields fail before the live style changes.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from dataclasses import replace

door.display_style = replace(door.display_style, menu_title=0x1e)
```

## See also

[`Door.popup_menu`](Door-popup_menu.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
