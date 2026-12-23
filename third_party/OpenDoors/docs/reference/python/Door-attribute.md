# `Door.attribute` (Python)

Current screen attribute when available.

## Synopsis

```python
door.attribute: int | None
```

## Description

Read the current IBM attribute byte without changing the display. Low bits select the
foreground and the high nibble describes the background and high bit. Skip
restoration when the attribute is unavailable.

## Return value

The numeric value, or `None` when unavailable.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
previous = door.attribute
door.set_attribute(14)
door.print("Notice")
if previous is not None:
    door.set_attribute(previous)
```

## See also

[`Door.parse_color`](Door-parse_color.md),
[`od_set_attrib`](../api/od_set_attrib.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
