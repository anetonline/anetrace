# `Door.unbind_key` (Python)

Remove an application hotkey, returning whether it existed.

## Synopsis

```python
door.unbind_key(key: OperatorKey) -> bool
```

Related types · [`OperatorKey`](types.md#operatorkey) · [`Personality`](types.md#personality)

## Description

Remove only an application registration. The native table can reorder remaining keys.
Personality keys must be removed from the personality handler.

## Return value

True for a removed registration, false for an absent or personality-owned key.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import OperatorKey

removed = door.unbind_key(OperatorKey(147))
```

## See also

[`Door.bind_key`](Door-bind_key.md),
[`Door.hotkeys`](Door-hotkeys.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
