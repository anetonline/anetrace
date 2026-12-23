# `Door.WriteEmulated` (Go)

Interpret a trusted terminal display stream.

## Synopsis

```go
func (d *Door) WriteEmulated(p []byte, to Destination) error
```

## Description

Pass a NUL-free stream containing plain bytes, ANSI, AVATAR or supported BBS codes.
`OutputBoth` sends output to the caller and updates the virtual screen. `OutputLocal`
affects only the local display and leaves a remote session’s virtual screen unchanged.
Control codes can substitute caller information or pause for input. Keep untrusted
text out of the stream.

## Return value

Returns `nil` on success.

## Errors

Embedded NUL or an oversized stream reports `ErrInvalidParameter`. `OutputRemote`
reports `ErrUnsupported`. An operation that triggers native shutdown reports
`ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.WriteEmulated([]byte("\x1b[1;36mReady\x1b[0m"), opendoors.OutputBoth)
```

## See also

[`Door.WriteEncoded`](Door-WriteEncoded.md),
[`Door.SendFile`](Door-SendFile.md),
[`Door.SetColor`](Door-SetColor.md),
[`od_disp_emu`](../api/od_disp_emu.md),
[Go errors](index.md#errors)
