# `Door.RequestReservation` (Go)

Join a named queue so a timeout can preserve your place.

## Synopsis

```go
func (d *Door) RequestReservation(name string) (*Reservation, error)
```

## Description

Set `Config.Registry` to the same file on every participating node.
Choose a case-sensitive name of 1–31 printable ASCII bytes. One session can
have one live request. A successful request only joins the queue. Wait for
acquisition before touching the resource.

Call `Close` after acquisition or cancellation. A pending request remains
live after a wait expires. Use [Door.WithReservation](Door-WithReservation.md)
for a single bounded wait with automatic release.

## Return value

A `*Reservation` whose copies share the same ticket and lifetime.

## Errors

Invalid names give `ErrInvalidParameter`. Another live request gives `ErrBusy`. A missing registry or synchronization failure can give `ErrNative`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
ticket, err := d.RequestReservation("scores")
if err != nil {
    return err
}
defer ticket.Close()
ok, err := ticket.Wait(time.Second)
if err != nil {
    return err
}
if !ok {
    return od.ErrTimeout
}
// Complete and flush protected writes here.
return ticket.Close()
```

## See also

[`Reservation.Wait`](Reservation-Wait.md),
[`Reservation.WaitUntil`](Reservation-WaitUntil.md),
[`Reservation.Close`](Reservation-Close.md),
[`Door.WithReservation`](Door-WithReservation.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
