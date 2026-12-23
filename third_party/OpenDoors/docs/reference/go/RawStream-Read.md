# `RawStream.Read` (Go)

Read remote bytes under the current read deadline.

## Synopsis

```go
func (r *RawStream) Read(p []byte) (int, error)
```

## Description

The adapter calculates the time left after it obtains the session lock.
A zero deadline allows
indefinite waiting. Wait for the first byte, then take immediately available data. Use
`io.ReadFull` for a fixed-size field.

Like [Door.ReadRaw](Door-ReadRaw.md), a read returns the saved bytes of an
incomplete UTF-8 character first. A key held for replay blocks raw reads
with `ErrUnsupported`. Consume it with a decoded read or use
[Door.ClearInput](Door-ClearInput.md) to discard all pending input.

## Return value

A count and an error. Process `p[:n]` first, including when the error is non-nil. A
short read alone does not imply EOF.

## Errors

An elapsed deadline returns `0, ErrTimeout` before I/O. The adapter forwards transport
errors, including `ErrNoRemote` and `ErrSessionEnded`.

## Example

Use `d` inside a suppressed protocol exchange.

```go
s := d.RawStream()
var buf [512]byte
n, err := s.Read(buf[:])
if n > 0 {
    fmt.Fprintf(os.Stderr, "received %d bytes\n", n)
}
return err
```

## See also

[`Door.RawStream`](Door-RawStream.md),
[`Door.ReadRaw`](Door-ReadRaw.md),
[`RawStream.SetReadDeadline`](RawStream-SetReadDeadline.md),
[Go errors](index.md#errors)
