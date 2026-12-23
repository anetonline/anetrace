# `Door.hotkeys` (Python)

Additional keys registered by the application or personality.

## Synopsis

```python
door.hotkeys: list[OperatorKey]
```

Related types · [`OperatorKey`](types.md#operatorkey)

## Description

The returned list includes application and personality registrations. Sixteen
additional slots are shared. Modifying the list has no effect on live mappings. Use
`bind_key` and `unbind_key` to make changes.

## Return value

The current `list[OperatorKey]` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
available = 16 - len(door.hotkeys)
```

## See also

[`Door.bind_key`](Door-bind_key.md),
[`Door.last_hotkey`](Door-last_hotkey.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
