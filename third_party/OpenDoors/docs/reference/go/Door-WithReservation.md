# `Door.WithReservation` (Go)

Acquire a named reservation for a short shared-file operation.

## Synopsis

```go
func (d *Door) WithReservation(name string, timeout time.Duration, work func() error) (err error)
```

## Description

Configure `Config.Registry` with the same path for every cooperating node. Use 1–31
printable ASCII bytes for the case-sensitive name. Distinct resources may proceed
independently. V6 allows one outstanding request per session. Local sessions share one
identity. See [multi-node operation](../../guides/multinode.md#named-reservations).

Supply a non-nil callback. It runs synchronously while the ticket is held. The session lock
is free during the work, so the callback and other goroutines can call the
door. Another reservation request returns `ErrBusy`. Native shutdown releases
the ticket even if work is still running. Avoid calls that may end the session
until protected writes are complete. Deferred release runs even on panic. `WaitForever`
removes the deadline. Zero requests a single attempt. Finite waits round up to whole
milliseconds. The maximum is 4,294,967,294 ms. The timeout bounds ticket waiting. It
cannot interrupt a blocking filesystem call and does not bound work after acquisition.
Prompt before requesting the ticket. Flush and close files before release.

## Return value

A nil result after both callback and release succeed.

## Errors

An invalid name reports `ErrInvalidParameter`. An expired wait reports `ErrTimeout`
and triggers cancellation. An unconfigured registry, a second ticket or a
synchronization error can prevent acquisition. Work is skipped on acquisition failure.
A release error can be joined with the callback error.

## Example

Read a score file with a two-second acquisition budget and a configured registry.

```go
var scores []byte
err := d.WithReservation("Scores", 2*time.Second, func() error {
    var err error
    scores, err = os.ReadFile("scores.txt")
    return err
})
if err != nil {
    return err
}
return d.Printf("Read %d bytes\n", len(scores))
```

## See also

[`Door.RequestReservation`](Door-RequestReservation.md),
[`Reservation.Wait`](Reservation-Wait.md),
[`Config.Validate`](Config-Validate.md),
[`Door.Log`](Door-Log.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[Go errors](index.md#errors)
