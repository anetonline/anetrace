# `Door.Connection` (Go)

Check whether the session is local or has a live remote carrier.

## Synopsis

```go
func (d *Door) Connection() (Connection, error)
```

## Description

A local session returns immediately. A remote query checks carrier and can itself
trigger shutdown. A disconnected result means the check completed and observed carrier
loss. With notifications enabled, the transition can also queue a disconnect event. A
successful check cannot guarantee that the next operation will succeed.

## Return value

`Local`, `Connected` or `Disconnected` and a nil error.

## Errors

A failed carrier check can report `ErrNative`. Automatic shutdown can instead produce
`ErrSessionEnded` before any state is returned.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
state, err := d.Connection()
if err != nil {
    return err
}
if state == opendoors.Local {
    return d.Println("Local preview")
}
return nil
```

## See also

[`NotifyHangup`](NotifyHangup.md),
[`Door.Poll`](Door-Poll.md),
[`Door.DrainNotifications`](Door-DrainNotifications.md),
[`Door.ReadRaw`](Door-ReadRaw.md),
[`od_carrier`](../api/od_carrier.md),
[Go errors](index.md#errors)
