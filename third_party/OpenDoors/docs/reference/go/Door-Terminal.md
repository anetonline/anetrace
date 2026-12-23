# `Door.Terminal` (Go)

Copy the advertised screen dimensions and capabilities.

## Synopsis

```go
func (d *Door) Terminal() (Terminal, error)
```

## Description

The reported dimensions describe the session screen. A smaller active window can still
limit drawing. Check ANSI capability before cursor positioning. RIP capability is
independent. The effective encoding includes launcher overrides and governs remote
text input. Display cells remain CP437. Read a new snapshot to observe changed
settings.

## Return value

A `Terminal` and nil error. `Columns` and `Rows` are integers, `ANSI` is boolean,
`RIP` is numeric and `Encoding` is `CP437` or `UTF8`.

## Errors

This reads the session state without probing the peer. An operation that triggers native shutdown
reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
t, err := d.Terminal()
if err != nil {
    return err
}
if t.ANSI && t.Columns >= 40 {
    return d.SetCursor(0, 39)
}
return nil
```

## See also

[`Door.Connection`](Door-Connection.md),
[`Door.SetCursor`](Door-SetCursor.md),
[`Door.ReadLine`](Door-ReadLine.md),
[Go errors](index.md#errors)
