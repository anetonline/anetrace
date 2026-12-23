# `Door.ReadRaw` (Go)

Receive remote bytes before key and character translation.

## Synopsis

```go
func (d *Door) ReadRaw(p []byte, timeout time.Duration) (int, error)
```

## Description

Supply a destination slice. Wait for the first byte, then drain immediately available
input up to capacity. A short read does not mark end of stream. Zero capacity returns
immediately. `WaitForever` removes the deadline. Zero requests a single attempt.
Finite waits round up to whole milliseconds. The maximum is 4,294,967,294 ms.

Telnet commands are consumed and IAC escaping is undone. NVT can translate CR
sequences. A local operator key is held for a decoded read. A raw read returns any saved
UTF-8 prefix first. A replayed event or operator key blocks the stream with
`ErrUnsupported` until a decoded read consumes it or the input is cleared.

## Return value

The number of bytes in `p[:n]` and an error. Consume those bytes before inspecting the
error. A short successful read has a nil error.

## Errors

Expiry before progress reports `ErrTimeout`. A nonempty read on a local session
reports `ErrNoRemote`. An operator key before progress reports `ErrUnsupported`.
Invalid timeouts report `ErrInvalidParameter`.

## Example

Inside a suppressed remote exchange, collect a two-byte header. This example allows
one second per call. For a single frame budget recompute the remaining time before
every read.

```go
var header [2]byte
for used := 0; used < len(header); {
    n, err := d.ReadRaw(header[used:], time.Second)
    used += n
    if err != nil {
        return fmt.Errorf("header after %d bytes: %w", used, err)
    }
}
return nil
```

## See also

[`Door.WriteRaw`](Door-WriteRaw.md),
[`Door.WithUnsolicitedOutputDisabled`](Door-WithUnsolicitedOutputDisabled.md),
[`Door.TelnetBinary`](Door-TelnetBinary.md),
[`Door.ReadEvent`](Door-ReadEvent.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`Door.RawStream`](Door-RawStream.md),
[`od_get_input`](../api/od_get_input.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Go errors](index.md#errors)
