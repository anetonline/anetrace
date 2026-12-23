# `Door.WriteEncoded` (Go)

Display a counted buffer of CP437 bytes.

## Synopsis

```go
func (d *Door) WriteEncoded(p []byte, to Destination) error
```

## Description

Choose `OutputBoth` to update the screen model and send to the caller, or
`OutputRemote` to suppress the local echo and screen update. The buffer can contain
NUL. Ordinary controls affect the display but the model does not interpret ANSI
sequences on this path. Use the emulation method for terminal commands.

Outgoing UTF-8 conversion and Telnet framing still apply. Success gives neither a
delivery acknowledgment nor a resume offset. Use raw I/O for byte protocols.

## Return value

Returns `nil` on success.

## Errors

`OutputLocal` reports `ErrUnsupported`. A remote-only write in a local session reports
`ErrNoRemote`. A count exceeding the native signed integer range reports
`ErrInvalidParameter`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.WriteEncoded([]byte{'A', 0, 'B'}, opendoors.OutputBoth)
```

## See also

[`Door.WriteEmulated`](Door-WriteEmulated.md),
[`Door.WriteRaw`](Door-WriteRaw.md),
[`Door.Print`](Door-Print.md),
[`od_disp`](../api/od_disp.md),
[Go errors](index.md#errors)
