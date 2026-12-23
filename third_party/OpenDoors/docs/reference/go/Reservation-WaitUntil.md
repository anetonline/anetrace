# `Reservation.WaitUntil` (Go)

Wait for a ticket using an absolute session-time limit.

## Synopsis

```go
func (r *Reservation) WaitUntil(end time.Duration) (bool, error)
```

## Description

Pass an absolute duration from [Door.Elapsed](Door-Elapsed.md) plus the time budget. The range is zero through 4,294,967,295 seconds plus 999 ms. Fractions round up to the next millisecond. A deadline already reached
returns pending immediately. To try once regardless of the current clock
use `Wait(0)`. Reuse the same end value across input and ticket waits.

## Return value

True and nil grants access until release. False and nil means pending. Wait again on the same ticket or cancel it with `Close`. Expiry does not return `ErrTimeout`.

## Errors

An invalid deadline gives `ErrInvalidParameter`. A nil, zero or expired ticket in a live session gives `ErrInvalidParameter`. Registry I/O or locking failure can give `ErrNative` and detaches synchronization. Stop using that request.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Here `r` is the ticket from [Door.RequestReservation](Door-RequestReservation.md) and `d` is its door.

```go
defer r.Close()
now, err := d.Elapsed()
if err != nil {
    return err
}
ok, err := r.WaitUntil(now + 500*time.Millisecond)
if err != nil {
    return err
}
if !ok {
    return od.ErrTimeout
}
// Finish shared file work before releasing.
return r.Close()
```

## See also

[`Reservation.Wait`](Reservation-Wait.md),
[`Reservation.Close`](Reservation-Close.md),
[`Door.Elapsed`](Door-Elapsed.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
