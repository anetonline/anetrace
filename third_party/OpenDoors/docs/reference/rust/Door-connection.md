# `Door::connection` (Rust)

Check whether the session is local or has a live remote carrier.

## Synopsis

```rust
pub fn connection(&mut self) -> Result<Connection>
```

Related type · [`Connection`](types.md#connection)

## Description

A local session returns immediately. A remote query checks carrier and can itself
trigger shutdown. A disconnected result means the check completed and observed carrier
loss. With notifications enabled, the transition can also queue a disconnect event. A
successful check cannot guarantee that the next operation will succeed.

## Return value

`Ok(Connection::Local)`, `Ok(Connection::Connected)` or
`Ok(Connection::Disconnected)`.

## Errors

A failed carrier check can report `Error::Native`. Automatic shutdown can instead
produce `Error::SessionEnded` before any state is returned.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.connection()? == Connection::Local {
    door.println("Local preview")?;
}
```

## See also

[`Door::notify_hangup`](Door-notify_hangup.md),
[`Door::poll`](Door-poll.md),
[`Door::drain_notifications`](Door-drain_notifications.md),
[`Door::read_raw`](Door-read_raw.md),
[`od_carrier`](../api/od_carrier.md),
[Rust errors](index.md#errors)
