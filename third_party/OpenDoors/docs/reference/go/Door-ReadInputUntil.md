# `Door.ReadInputUntil` (Go)

Read a single byte or scan code before an absolute deadline.

## Synopsis

```go
func (d *Door) ReadInputUntil(mode InputMode, end time.Duration) (Input, bool, error)
```

## Description

Pass an absolute duration from [Door.Elapsed](Door-Elapsed.md) plus the time budget. The range is zero through 4,294,967,295 seconds plus 999 ms. Fractions round up to the next millisecond.

Use the [ReadInput modes](Door-ReadInput.md) to choose escape translation,
control shortcuts, CP437 or raw remote input. `Input.Source` identifies the keyboard
or caller. `Input.Extended` marks a scan code in `Input.Byte`. Translation
stops waiting at `end`. A past deadline leaves the queue untouched.
For a nonblocking initial check, use `ReadInput(mode, 0)`.

## Return value

The `Input`, true and nil when available. A byte of zero is valid. Expiry gives a zero value, false and nil.

## Errors

An invalid mode or deadline gives `ErrInvalidParameter`. A replayed key blocks wire byte reads with `ErrUnsupported` until a decoded read consumes it. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
now, err := d.Elapsed()
if err != nil {
    return err
}
in, ok, err := d.ReadInputUntil(od.RawInput, now+100*time.Millisecond)
if err != nil || !ok {
    return err
}
return d.Printf("Received %02x", in.Byte)
```

## See also

[`Door.Elapsed`](Door-Elapsed.md),
[`Door.ReadInput`](Door-ReadInput.md),
[`Door.ReadEventUntil`](Door-ReadEventUntil.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
