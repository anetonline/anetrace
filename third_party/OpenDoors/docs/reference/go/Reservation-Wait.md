# `Reservation.Wait` (Go)

Wait up to a relative duration for an outstanding ticket.

## Synopsis

```go
func (r *Reservation) Wait(timeout time.Duration) (bool, error)
```

## Description

Use zero to poll or `od.WaitForever` to wait indefinitely. Positive durations round up to milliseconds, up to 4,294,967,294 ms.

The kernel continues cooperative servicing. The timeout applies to the
wait, leaving the application responsible for keeping protected work short.
Always check the error before the acquired flag.

## Return value

True and nil grants access until release. False and nil means pending. Wait again on the same ticket or cancel it with `Close`. Expiry does not return `ErrTimeout`.

## Errors

Invalid durations give `ErrInvalidParameter`. A nil, zero or expired ticket in a live session gives `ErrInvalidParameter`. Registry I/O or locking failure can give `ErrNative` and detaches synchronization. Stop using that request.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Here `r` is the ticket from [Door.RequestReservation](Door-RequestReservation.md) and `d` is its door.

```go
defer r.Close()
ok, err := r.Wait(0)
if err != nil {
    return err
}
if !ok {
    return od.ErrTimeout
}
// Access the resource here.
return r.Close()
```

## See also

[`Reservation.WaitUntil`](Reservation-WaitUntil.md),
[`Reservation.Close`](Reservation-Close.md),
[`Door.RequestReservation`](Door-RequestReservation.md),
[`od_reserve_wait`](../api/od_reserve_wait.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
