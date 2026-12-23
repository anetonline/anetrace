# `Reservation.Close` (Go)

Release an acquired reservation or cancel a pending request.

## Synopsis

```go
func (r *Reservation) Close() error
```

## Description

Finish buffered writes and close protected files first. Closing retires the
ticket for all copies. A second close in the live session leaves any newer
request alone. Check the first close error because the ticket cannot be
retried. Close before the session callback returns.

## Return value

Nil after successful removal or when this valid ticket has already been retired in the live session.

## Errors

A nil or zero handle gives `ErrInvalidParameter`. An expired door gives `ErrSessionEnded`. A registry failure can give `ErrNative`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Here `r` is the ticket from [Door.RequestReservation](Door-RequestReservation.md) and `d` is its door.

```go
ok, err := r.Wait(0)
if err != nil {
    return errors.Join(err, r.Close())
}
if !ok {
    return errors.Join(od.ErrTimeout, r.Close())
}
// Finish the protected operation.
return r.Close()
```

## See also

[`Door.RequestReservation`](Door-RequestReservation.md),
[`Reservation.Wait`](Reservation-Wait.md),
[`Door.WithReservation`](Door-WithReservation.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
