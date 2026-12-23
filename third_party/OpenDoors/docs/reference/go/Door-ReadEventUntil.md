# `Door.ReadEventUntil` (Go)

Read a decoded key and its source against a shared session deadline.

## Synopsis

```go
func (d *Door) ReadEventUntil(end time.Duration) (Event, bool, error)
```

## Description

Pass an absolute duration from [Door.Elapsed](Door-Elapsed.md) plus the time budget. The range is zero through 4,294,967,295 seconds plus 999 ms. Fractions round up to the next millisecond.

The same deadline bounds escape translation and UTF-8 continuation bytes.
A partial UTF-8 character survives a timeout. Resume with a decoded read.
An expired deadline leaves both the native input queue and any key held
for replay by the Go decoder untouched. Use [PollEvent](Door-PollEvent.md)
to check for input now.

## Return value

An `Event` with `Key` and `Source`, true and nil on success. Expiry gives a zero event, false and nil.

## Errors

An out-of-range deadline gives `ErrInvalidParameter`. Malformed UTF-8 gives `ErrEncoding` in strict mode or U+FFFD in replacement mode. Caller loss can give `ErrDisconnected` or `ErrSessionEnded`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
now, err := d.Elapsed()
if err != nil {
    return err
}
end := now + 5*time.Second
for {
    event, ok, err := d.ReadEventUntil(end)
    if err != nil || !ok {
        return err
    }
    if event.Key.Code == od.KeyRune && event.Key.Rune == 'q' {
        return d.Println("Quit")
    }
}
```

## See also

[`Door.Elapsed`](Door-Elapsed.md),
[`Door.ReadEventTimeout`](Door-ReadEventTimeout.md),
[`Door.ReadInputUntil`](Door-ReadInputUntil.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
