# `Door.check_callbacks` (Python)

Raise the first pending exception from a synchronous native hook.

## Synopsis

```python
door.check_callbacks() -> None
```

## Description

Call after operations that can dispatch synchronous hooks. The first pending Python
exception is saved across the native boundary and consumed here. A failed before-chat
handler cancels entry. Startup checks its own hooks. Shutdown reports any unconsumed
failure.

## Return value

Returns `None` on success.

## Errors

Raises the original Python exception. A second call succeeds unless another hook has
failed. This is independent of the optional notification queue.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.poll()
door.check_callbacks()
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
