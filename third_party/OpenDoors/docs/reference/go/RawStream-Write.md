# `RawStream.Write` (Go)

Send remote bytes under the current write deadline.

## Synopsis

```go
func (r *RawStream) Write(p []byte) (int, error)
```

## Description

The adapter calculates the time left after it obtains the session lock.
A zero deadline allows
indefinite waiting. Use caller-encoded bytes. NUL is valid. There is no display
conversion, emulation or local echo. Telnet always doubles IAC. Outside transmit
BINARY, a lone CR becomes CR NUL. Keep CR LF in one block. A timeout may leave part of
a Telnet escape on the wire. Retry the exact unaccepted suffix before sending any new
data. Count original input bytes, including an escaped byte only after its full
representation has been accepted. Stop on other errors.

## Return value

A count and an error. `n` counts accepted bytes from `p`. A timeout leaves `p[n:]`
outstanding.

## Errors

An elapsed deadline returns `0, ErrTimeout` before I/O. The adapter forwards transport
errors, including `ErrNoRemote` and `ErrSessionEnded`.

## Example

Use `d` inside a suppressed protocol exchange.

```go
s := d.RawStream()
n, err := s.Write([]byte("OK\r\n"))
if err != nil {
    return fmt.Errorf("accepted %d bytes: %w", n, err)
}
return nil
```

## See also

[`Door.RawStream`](Door-RawStream.md),
[`Door.WriteRaw`](Door-WriteRaw.md),
[`RawStream.SetWriteDeadline`](RawStream-SetWriteDeadline.md),
[Go errors](index.md#errors)
