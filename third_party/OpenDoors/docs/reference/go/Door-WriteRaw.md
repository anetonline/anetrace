# `Door.WriteRaw` (Go)

Send a counted block to the remote transport with progress reporting.

## Synopsis

```go
func (d *Door) WriteRaw(p []byte, timeout time.Duration) (int, error)
```

## Description

Use caller-encoded bytes. NUL is valid. There is no display conversion, emulation or
local echo. Telnet always doubles IAC. Outside transmit BINARY, a lone CR becomes CR
NUL. Keep CR LF in one block. Split blocks larger than `math.MaxInt32`.

`WaitForever` removes the deadline. Zero requests a single attempt. Finite waits round
up to whole milliseconds. The maximum is 4,294,967,294 ms. The timeout covers retries
for this block. A timeout may leave part of a Telnet escape on the wire. Retry the
exact unaccepted suffix before sending any new data. Count original input bytes,
including an escaped byte only after its full representation has been accepted. Stop
on other errors.

## Return value

`n, nil` for complete acceptance. On error, `n` is still the accepted prefix length.
Only the receiving application can confirm delivery.

## Errors

Use `errors.Is` to check `ErrTimeout`. Local sessions return `ErrNoRemote`. Invalid
size or duration returns `ErrInvalidParameter`.

## Example

Inside the output suppression scope, allow one bounded retry. A second failure ends
the transfer.

```go
p := []byte{1, 2}
n, err := d.WriteRaw(p, 100*time.Millisecond)
if errors.Is(err, opendoors.ErrTimeout) {
    _, err = d.WriteRaw(p[n:], time.Second)
}
return err
```

## See also

[`Door.ReadRaw`](Door-ReadRaw.md),
[`Door.WithUnsolicitedOutputDisabled`](Door-WithUnsolicitedOutputDisabled.md),
[`Door.TelnetBinary`](Door-TelnetBinary.md),
[`RawStream.Write`](RawStream-Write.md),
[`od_send`](../api/od_send.md),
[Go errors](index.md#errors)
