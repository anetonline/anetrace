# `Door.drain_notifications` (Python)

Take the queued operator and session notifications.

## Synopsis

```python
door.drain_notifications() -> list[Notification]
```

## Description

Enable `notifications=True` before startup. The application then takes over display of
time and inactivity warnings. Any [callbacks](startup.md#operator-callbacks) you
register still run synchronously. Even a chat cancelled by `before_chat` queues
both `CHAT_STARTED` and `CHAT_ENDED`. Drain after calls on the owner thread.
The oldest 32 events are kept in order. A trailing overflow entry counts
newer events dropped since the previous drain. A time message holds at most 160 CP437
bytes before conversion.

`Notification.kind` is a `NotificationKind`. Handle `CHAT_STARTED`, `CHAT_ENDED`,
`TIME_MESSAGE` (read `message`), `DISCONNECTED`, `SESSION_ENDING` and `OVERFLOW` (read
`dropped`). Unused payload fields are `None`. A disconnect event reflects an observed
loss of carrier. A shutdown event alone cannot tell you why the session ended.

## Return value

A list of `Notification` values. Drain after automatic native shutdown before leaving
the context. Reading removes these events and resets the overflow count.

## Errors

Wrong-thread or closed-context access raises `OwnershipError`. Overflow is data in the
batch. Do not attempt to display messages on an ended session.

## Example

Handle a batch while the session is active.

```python
import sys
from opendoors import NotificationKind

for note in door.drain_notifications():
    if note.kind is NotificationKind.TIME_MESSAGE and note.message is not None:
        door.print(note.message)
    elif note.kind is NotificationKind.OVERFLOW:
        print("Notifications lost:", note.dropped, file=sys.stderr)
```

## See also

[`Door`](Door.md),
[`Door.poll`](Door-poll.md),
[`Door.connection`](Door-connection.md),
[`od_kernel`](../api/od_kernel.md),
[Python exceptions](index.md#ownership-and-errors)
