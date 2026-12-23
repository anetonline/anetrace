# `Door.LocalDisplayIsTTY` (Go)

Check whether the operator display uses a Unix terminal.

## Synopsis

```go
func (d *Door) LocalDisplayIsTTY() (bool, error)
```

## Description

An interactive Unix login or an output-only operator display for a
socket caller can use a TTY. Graphical, disabled, unavailable and Windows
displays return false. A TTY used for the caller’s standard I/O also returns
false. The query leaves the backend and terminal settings alone.

## Return value

A boolean describing the local display. Use [Door.Connection](Door-Connection.md) to determine whether the caller is remote.

## Errors

Check for `ErrBusy` or `ErrSessionEnded` before interpreting false.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
tty, err := d.LocalDisplayIsTTY()
if err != nil {
    return err
}
return d.Printf("Operator display uses a TTY: %t", tty)
```

## See also

[`Door.Connection`](Door-Connection.md),
[`Door.WithBitmap`](Door-WithBitmap.md),
[`od_local_display_is_tty`](../api/od_local_display_is_tty.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
