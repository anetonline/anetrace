# `Door.ReadEventTimeout` (Go)

Wait up to a relative timeout for a complete event.

## Synopsis

```go
func (d *Door) ReadEventTimeout(timeout time.Duration) (Event, bool, error)
```

## Description

Pass a nonnegative `time.Duration`. Finite waits round up to whole milliseconds. The
maximum is 4,294,967,294 ms. A positive wait uses one deadline across input and escape
translation. A partial remote UTF-8 sequence survives a timeout or an intervening
local event. Resume decoded reads to finish it. Clearing input discards it. Recompute
the time left to a fixed deadline after each event when servicing a frame. A zero
timeout checks the queue without an initial wait. V6 can still wait up to 250 ms
between bytes of an escape sequence during a poll. Use a positive remaining time for a
bounded animation frame.

## Return value

An `Event`, true and nil on success. Expiry returns a zero event, false and nil.
Handle the error before checking the boolean.

## Errors

An invalid wait reports `ErrInvalidParameter`. Expiry is a normal result. Malformed
remote UTF-8 reports `ErrEncoding` in strict mode. Replacement mode yields U+FFFD.
Carrier loss may report `ErrDisconnected` or `ErrSessionEnded` if the kernel has
already shut down.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
ev, ok, err := d.ReadEventTimeout(50 * time.Millisecond)
if err != nil {
    return err
}
if ok && ev.Key.Code == opendoors.KeyUp {
    return d.Println("Up")
}
return nil
```

## See also

[`Door.ReadEventUntil`](Door-ReadEventUntil.md),
[`Door.ReadEvent`](Door-ReadEvent.md),
[`Door.PollEvent`](Door-PollEvent.md),
[`Door.KeyPending`](Door-KeyPending.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Go errors](index.md#errors)
