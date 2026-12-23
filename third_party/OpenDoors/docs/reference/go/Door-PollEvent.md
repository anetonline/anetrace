# `Door.PollEvent` (Go)

Take a queued event without an initial wait.

## Synopsis

```go
func (d *Door) PollEvent() (Event, bool, error)
```

## Description

A zero timeout checks the queue without an initial wait. V6 can still wait up to 250
ms between bytes of an escape sequence during a poll. Use a positive remaining time
for a bounded animation frame. Unlike the pending hint, this call consumes a complete
event when available. A partial remote UTF-8 sequence survives a timeout or an
intervening local event. Resume decoded reads to finish it. Clearing input discards
it.

## Return value

An `Event`, true and nil on success. Expiry returns a zero event, false and nil.
Handle the error before checking the boolean.

## Errors

Malformed remote UTF-8 reports `ErrEncoding` in strict mode. Replacement mode yields
U+FFFD. Carrier loss may report `ErrDisconnected` or `ErrSessionEnded` if the kernel
has already shut down.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
ev, ok, err := d.PollEvent()
if err != nil {
    return err
}
if ok && ev.Source == opendoors.RemoteInput {
    return d.Println("Caller key")
}
return nil
```

## See also

[`Door.ReadEventTimeout`](Door-ReadEventTimeout.md),
[`Door.KeyPending`](Door-KeyPending.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`od_get_input`](../api/od_get_input.md),
[Go errors](index.md#errors)
