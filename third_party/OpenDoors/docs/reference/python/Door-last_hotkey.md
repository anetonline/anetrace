# `Door.last_hotkey` (Python)

Last custom operator key if still recorded.

## Synopsis

```python
door.last_hotkey: OperatorKey | None
```

Related types · [`OperatorKey`](types.md#operatorkey)

## Description

A personality can clear the last reported custom key. Use the application handler to
count repeated activations. This property is a snapshot, not an input queue.

## Return value

An `OperatorKey` or `None` if no custom key is recorded.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
last = door.last_hotkey
if last is not None:
    print(last.scan, last.ascii)
```

## See also

[`Door.hotkeys`](Door-hotkeys.md),
[`Door.bind_key`](Door-bind_key.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
