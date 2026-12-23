# `Door.bind_key` (Python)

Call handler synchronously on a local operator key.

## Synopsis

```python
door.bind_key(key: OperatorKey, handler: Callable[[], None]) -> None
```

Related types · [`OperatorKey`](types.md#operatorkey)

## Description

Register a synchronous no-argument handler for a local operator key. It stays alive
until unbound or shutdown. Built-in commands have priority. Keep the handler brief
and save work for the main loop. Use `check_callbacks()` for exceptions.

## Return value

Returns `None` on success.

## Errors

A disabled or duplicate key and a full sixteen-slot table raise `ValueError`. A
non-callable handler raises `TypeError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import OperatorKey

requests = []
key = OperatorKey(147)
door.bind_key(key, lambda: requests.append("refresh"))
```

## See also

[`Door.unbind_key`](Door-unbind_key.md),
[`Door.hotkeys`](Door-hotkeys.md),
[`Door.check_callbacks`](Door-check_callbacks.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
