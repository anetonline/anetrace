# `Door.chat_control` (Python)

A stop handle safe to use in an owner-thread callback.

## Synopsis

```python
door.chat_control: ChatControl
```

Related types · [`ChatControl`](types.md#chatcontrol)

## Description

Capture the handle before starting chat. In a kernel or key callback, call
`control.is_active()` to test the loop and `control.end()` to request a stop. After
shutdown, queries return false and stopping is harmless.

## Return value

The current `ChatControl` value.

## Errors

Only use this handle on the owner thread in the original process. Reentering the door
itself from a native hook raises `OwnershipError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import OperatorKey

control = door.chat_control
door.bind_key(OperatorKey(147), control.end)
```

## See also

[`Door.chat`](Door-chat.md),
[`Door.chat_active`](Door-chat_active.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
