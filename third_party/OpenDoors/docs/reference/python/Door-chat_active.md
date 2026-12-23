# `Door.chat_active` (Python)

Whether native operator chat is running.

## Synopsis

```python
door.chat_active: bool
```

Related types · [`ChatControl`](types.md#chatcontrol)

## Description

Read the current native flag outside a callback. For a running chat, capture a
`ChatControl` before entering the loop so a kernel or operator callback can query it
without reentering the door.

## Return value

A Boolean sampled at the time of the call.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if not door.chat_active:
    print("Chat inactive")
```

## See also

[`Door.chat`](Door-chat.md),
[`Door.drain_notifications`](Door-drain_notifications.md),
[`od_chat`](../api/od_chat.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
