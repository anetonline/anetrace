# `Door.connection` (Python)

Check whether the session is local or has a live remote carrier.

## Synopsis

```python
door.connection: Connection
```

## Description

A local session returns immediately. A remote query checks carrier and can itself
trigger shutdown. A disconnected result means the check completed and observed carrier
loss. With notifications enabled, the transition can also queue a disconnect event. A
successful check cannot guarantee that the next operation will succeed.

## Return value

`Connection.LOCAL`, `Connection.CONNECTED` or `Connection.DISCONNECTED`.

## Errors

A failed carrier check can report `NativeError`. Automatic shutdown can instead
produce `SessionEnded` before any state is returned.

## Example

`door` is inside its `with` block.

```python
from opendoors import Connection

if door.connection is Connection.LOCAL:
    door.println("Local preview")
```

## See also

[`Door.notify_hangup`](Door-notify_hangup.md),
[`Door.poll`](Door-poll.md),
[`Door.drain_notifications`](Door-drain_notifications.md),
[`Door.read_raw`](Door-read_raw.md),
[`od_carrier`](../api/od_carrier.md),
[Python exceptions](index.md#ownership-and-errors)
