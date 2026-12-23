# `Door.Cursor` (Go)

Read the cursor position without sending a terminal query.

## Synopsis

```go
func (d *Door) Cursor() (row, col int, err error)
```

## Description

The result is relative to the active window. Both coordinates start at zero. The value
comes from OpenDoors’ virtual screen for remote callers and the local text screen for
local use. Direct writes to the transport or unrecognized terminal sequences can leave
the model out of sync. Read the position before drawing temporary text.

## Return value

The row, column and a nil error. Check the error before using either coordinate.

## Errors

An invalid position returned by the native model reports `ErrInvalidParameter`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
row, col, err := d.Cursor()
if err != nil {
    return err
}
if err := d.Print("Working"); err != nil {
    return err
}
return d.SetCursor(row, col)
```

## See also

[`Door.SetCursor`](Door-SetCursor.md),
[`Door.Cell`](Door-Cell.md),
[`od_get_cursor`](../api/od_get_cursor.md),
[Go errors](index.md#errors)
