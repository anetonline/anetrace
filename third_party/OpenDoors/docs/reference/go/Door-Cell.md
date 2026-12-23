# `Door.Cell` (Go)

Read one character and attribute without moving the cursor.

## Synopsis

```go
func (d *Door) Cell(row, col int) (Cell, error)
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The library decodes one
CP437 screen byte to a character even on a UTF-8 connection. The attribute is the byte
stored at that location, which can differ from the current drawing attribute. The read
leaves the character and attribute unchanged.

## Return value

A `Cell` with `Rune` and `Attribute` plus a nil error.

## Errors

A location outside the current window reports `ErrInvalidParameter`. Failure to read
the screen can report `ErrNative`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
first, err := d.Cell(0, 0)
if err != nil {
    return err
}
return d.SetAttribute(first.Attribute)
```

## See also

[`Door.ReadCells`](Door-ReadCells.md),
[`Door.WriteCells`](Door-WriteCells.md),
[`Door.Cursor`](Door-Cursor.md),
[`Door.SetAttribute`](Door-SetAttribute.md),
[`Door.SaveScreen`](Door-SaveScreen.md),
[`od_gettext`](../api/od_gettext.md),
[Go errors](index.md#errors)
