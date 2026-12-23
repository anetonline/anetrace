# `door::connection` (C++20)

Check whether the session is local or has a live remote carrier.

## Synopsis

```cpp
opendoors::connection connection() const;
```

## Description

A local session returns immediately. A remote query checks carrier and can itself
trigger shutdown. A disconnected result means the check completed and observed carrier
loss. With notifications enabled, the transition can also queue a disconnect event. A
successful check cannot guarantee that the next operation will succeed.

## Return value

`connection::local`, `connection::connected` or `connection::disconnected`.

## Errors

A failed carrier check can report `errc::native`. Automatic shutdown can instead
produce `errc::session_ended` before any state is returned.

## Example

`door` is an active `opendoors::door&`.

```cpp
if (door.connection() == opendoors::connection::local)
    door.println("Local preview");
```

## See also

[`door::notify_hangup`](door-notify_hangup.md),
[`door::poll`](door-poll.md),
[`door::drain_notifications`](door-drain_notifications.md),
[`door::read_raw`](door-read_raw.md),
[`od_carrier`](../api/od_carrier.md),
[C++ exceptions](index.md#errors)
