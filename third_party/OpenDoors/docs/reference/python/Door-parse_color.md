# `Door.parse_color` (Python)

Parse a localized attribute description.

## Synopsis

```python
door.parse_color(description: str) -> int
```

## Description

The first recognized color sets the foreground. Later colors replace the background.
Bright and flashing set intensity and blink. Unknown words are ignored. A description
without recognized words gives grey on black, 0x07. Parsing leaves the current
attribute alone.

## Return value

An IBM attribute byte from 0 through 255.

## Errors

NUL raises `ValueError`. Strict CP437 conversion can raise `UnicodeError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.set_attribute(door.parse_color("bright yellow on blue"))
```

## See also

[`Door.color_name`](Door-color_name.md),
[`Door.attribute`](Door-attribute.md),
[`Door.print_colored`](Door-print_colored.md),
[`od_color_config`](../api/od_color_config.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
