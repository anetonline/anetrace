# `Door.chat` (Python)

Start native operator chat.

## Synopsis

```python
door.chat() -> None
```

## Description

Clear the pending page request and enter the native chat loop with configured colors
and hooks. The operator ends chat with Escape. Caller Escape does not end it. Ensure
an operator or stop callback is available before starting.

## Return value

Returns `None` on success.

## Errors

A pending decoded character raises `Unsupported`. A native failure can raise
`NativeError`. Inspect deferred callback errors separately.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.chat()
door.check_callbacks()
```

## See also

[`Door.chat_active`](Door-chat_active.md),
[`Door.page_sysop`](Door-page_sysop.md),
[`Door.drain_notifications`](Door-drain_notifications.md),
[`od_chat`](../api/od_chat.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
