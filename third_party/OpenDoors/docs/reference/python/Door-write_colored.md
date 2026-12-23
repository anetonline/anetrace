# `Door.write_colored` (Python)

Display marked-up CP437 bytes.

## Synopsis

```python
door.write_colored(data: bytes) -> None
```

## Description

Send CP437 display bytes with the selected color markers. An attribute prefix
consumes the following byte as an attribute. This is display output. Use `write_raw`
for binary payloads.

## Return value

Returns `None` on success.

## Errors

Embedded NUL raises `ValueError`. The native display can fail after some output has
appeared.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import ColorMarkup

door.color_markup = ColorMarkup(None, "\x01")
door.write_colored(b"\x01\x0eWarning\x01\x07")
```

## See also

[`Door.print_colored`](Door-print_colored.md),
[`Door.attribute`](Door-attribute.md),
[`od_printf`](../api/od_printf.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
