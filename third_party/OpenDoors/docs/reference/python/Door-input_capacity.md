# `Door.input_capacity` (Python)

Native input queue capacity.

## Synopsis

```python
door.input_capacity: int
```

## Description

The default native queue holds 255 events. This fixed limit counts slots, regardless
of how many are occupied. Use `key_pending()` to check for input.

## Return value

The usable slot count as an integer.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
print(f"Queue capacity {door.input_capacity}")
```

## See also

[`Door.key_pending`](Door-key_pending.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
