# `Door.SetDTR` (Go)

Raise or lower Data Terminal Ready on the active connection.

## Synopsis

```go
func (d *Door) SetDTR(high bool) error
```

## Description

True raises DTR. False lowers it and can disconnect a modem. On a socket
**lowering DTR closes the connection**. Raising it cannot reopen the socket.
Use [Door.Hangup](Door-Hangup.md) to disconnect and end a normal session.

For serial callback workflows that must keep the session alive during
carrier loss, configure `od.DisableCarrierDetection` before lowering DTR,
check [Door.Connection](Door-Connection.md) and raise DTR before another
call. Modem configuration determines whether carrier drops.

## Return value

Nil when the driver accepts the request. Carrier loss can occur later.

## Errors

Local mode gives `ErrNoRemote`. Unsupported operations, including raising DTR on sockets and changing it on standard I/O or Door32, can give `ErrNative`. Carrier loss can end the session.

## Example

Use `d` in a live serial session to reassert the signal.

```go
return d.SetDTR(true)
```

## See also

[`Door.Hangup`](Door-Hangup.md),
[`Door.Connection`](Door-Connection.md),
[`Door.UpdateSettings`](Door-UpdateSettings.md),
[`od_set_dtr`](../api/od_set_dtr.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
