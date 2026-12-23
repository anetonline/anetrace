# `Door.color_name` (Python)

Get the localized color word.

## Synopsis

```python
door.color_name(word: ColorWord) -> str
```

Related types · [`ColorWord`](types.md#colorword)

## Description

Read the effective spelling for a `ColorWord`. Supply translations in the
`color_names` mapping at startup. Use the result with the color parser or markup
delimiters.

## Return value

The active spelling as a string.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import ColorWord

red = door.color_name(ColorWord.RED)
door.set_attribute(door.parse_color(red))
```

## See also

[`Door.parse_color`](Door-parse_color.md),
[`Door.print_colored`](Door-print_colored.md),
[`od_color_config`](../api/od_color_config.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
