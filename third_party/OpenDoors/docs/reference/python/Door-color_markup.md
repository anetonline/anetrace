# `Door.color_markup` (Python)

Delimiters for explicitly marked-up output.

## Synopsis

```python
door.color_markup: ColorMarkup
door.color_markup = value
```

Related types · [`ColorMarkup`](types.md#colormarkup)

## Description

A backtick initially surrounds color names. Set `attribute_prefix` to introduce raw
attribute bytes. Use `None` for either marker to disable that syntax. A shared marker
favors named colors. Ordinary print calls stay literal.

## Return value

The current `ColorMarkup` value.

## Errors

Each marker must fit one nonzero CP437 byte. Invalid settings leave both markers
unchanged.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import ColorMarkup

door.color_markup = ColorMarkup(delimiter="@", attribute_prefix=None)
door.print_colored("@bright cyan@Ready@grey@")
```

## See also

[`Door.print_colored`](Door-print_colored.md),
[`od_printf`](../api/od_printf.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
