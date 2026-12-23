# `Door.print_colored` (Python)

Display trusted text with color markup.

## Synopsis

```python
door.print_colored(text: str) -> None
```

Related types · [`Color`](types.md#color)

## Description

Use trusted markup only. Color changes persist across calls. Percent signs are
literal. To include caller text, send it separately with `print()` and consider
filtering terminal controls.

## Return value

Returns `None` on success.

## Errors

NUL raises `ValueError`. Unrepresentable characters can raise `UnicodeError` under
strict CP437 conversion.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.print_colored("`bright green`Online`grey`")
```

## See also

[`Door.print`](Door-print.md),
[`Door.write_colored`](Door-write_colored.md),
[`Door.color_markup`](Door-color_markup.md),
[`od_printf`](../api/od_printf.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
