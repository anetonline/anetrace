# `Door.set_attribute` (Python)

Set the complete IBM-PC display attribute byte.

## Synopsis

```python
door.set_attribute(attribute: int) -> None
```

## Description

Bits 0–2 select the foreground, bit 3 adds intensity, bits 4–6 select the background
and bit 7 requests blink or bright background. For example, `0x1e` selects yellow on
blue. The setting affects subsequent output. Existing cells retain their attributes.
Use a saved cell’s attribute to match text already on screen.

## Return value

Returns `None` on success.

## Errors

A terminal without suitable support reports `Unsupported`. Pass an integer from 0 to
255. Other values raise `TypeError` or `ValueError`.

## Example

`door` is inside its `with` block.

```python
door.set_attribute(0x1e)
door.println("Notice")
```

## See also

[`Door.set_color`](Door-set_color.md),
[`Door.cell`](Door-cell.md),
[`od_set_attrib`](../api/od_set_attrib.md),
[Python exceptions](index.md#ownership-and-errors)
