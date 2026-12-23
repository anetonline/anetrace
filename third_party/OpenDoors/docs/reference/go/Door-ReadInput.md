# `Door.ReadInput` (Go)

Read one byte or scan code with a relative wait.

## Synopsis

```go
func (d *Door) ReadInput(mode InputMode, timeout time.Duration) (Input, bool, error)
```

## Description

`Input.Source` is `od.LocalInput` or `od.RemoteInput`. If `Extended` is true,
`Byte` holds a scan code. Otherwise it holds a single input byte, which may be
part of a UTF-8 character. On Telnet the protocol framing has already been processed. Choose `ReadEvent` for decoded text.

| InputMode | Translation |
| --- | --- |
| `od.PreserveControls` (zero) | Decode terminal key sequences and preserve control bytes. |
| `od.TranslateControls` | Also map shortcuts such as Ctrl-E to Up and Ctrl-X to Down. |
| `od.CP437Input` | Translate control shortcuts and return CP437 bytes. |
| `od.CP437PreserveControls` | Translate escape sequences and preserve control bytes in CP437. |
| `od.RawInput` | Preserve remote bytes including escape sequences. Local extended events may still occur. |

Both CP437 modes skip malformed and unmappable characters, including orphaned
continuation bytes after a raw read. A CP437 poll can stop after 64 samples.
The other modes return wire bytes, including any saved UTF-8 prefix.

Use zero to poll or `od.WaitForever` to wait indefinitely. Positive durations round up to milliseconds, up to 4,294,967,294 ms. A positive finite wait
covers the entire sequence. A zero poll with translation can still wait up
to 250 ms between bytes after the first byte arrives.

## Return value

The `Input`, true and nil when available. A byte of zero is valid. Expiry gives a zero value, false and nil.

## Errors

An unknown mode or invalid wait gives `ErrInvalidParameter`. A replayed key blocks wire byte reads with `ErrUnsupported` until a decoded read consumes it. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
in, ok, err := d.ReadInput(od.PreserveControls, time.Second)
if err != nil || !ok {
    return err
}
return d.Printf("Byte %02x, extended %t", in.Byte, in.Extended)
```

## See also

[`Door.ReadInputUntil`](Door-ReadInputUntil.md),
[`Door.ReadEvent`](Door-ReadEvent.md),
[`Door.ReadRaw`](Door-ReadRaw.md),
[`od_get_input`](../api/od_get_input.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
