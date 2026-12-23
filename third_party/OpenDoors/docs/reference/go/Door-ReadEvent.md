# `Door.ReadEvent` (Go)

Read a complete key together with its origin.

## Synopsis

```go
func (d *Door) ReadEvent() (Event, error)
```

## Description

`Event.Key` holds the key. `Event.Source` is `LocalInput` or `RemoteInput`. Local
keyboard bytes use CP437. Remote character decoding follows the connection encoding. A
partial remote UTF-8 sequence survives a timeout or an intervening local event. Resume
decoded reads to finish it. Clearing input discards it.

## Return value

An `Event` and nil error once a complete key arrives.

## Errors

Malformed remote UTF-8 reports `ErrEncoding` in strict mode. Replacement mode yields
U+FFFD. Carrier loss may report `ErrDisconnected` or `ErrSessionEnded` if the kernel
has already shut down.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
ev, err := d.ReadEvent()
if err != nil {
    return err
}
if ev.Source == opendoors.LocalInput {
    return d.Println("Local key")
}
return nil
```

## See also

[`Door.ReadKey`](Door-ReadKey.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`Door.ReadEventTimeout`](Door-ReadEventTimeout.md),
[`od_get_input`](../api/od_get_input.md),
[Go errors](index.md#errors)
