# `Door.take_diagnostic` (Python)

Return and clear the last diagnostic.

## Synopsis

```python
door.take_diagnostic() -> int | None
```

## Description

Copy the current diagnostic and clear its native slot. A second read gives `None`
unless another operation has recorded a code. Use `last_diagnostic` for a
non-consuming read.

## Return value

The numeric value, or `None` when unavailable.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
code = door.take_diagnostic()
if code is not None:
    print(f"OpenDoors diagnostic {code}")
```

## See also

[`Door.last_diagnostic`](Door-last_diagnostic.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
