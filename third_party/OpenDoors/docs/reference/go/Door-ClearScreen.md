# `Door.ClearScreen` (Go)

Erase the active output window and home the cursor.

## Synopsis

```go
func (d *Door) ClearScreen() error
```

## Description

When clearing is enabled, the upper-left position becomes row 0, column 0. Cleared
cells receive the current attribute. Operator status lines outside the active window
are preserved. In a remote session the model follows the caller’s dimensions. Some
extended launcher records carry a preference that suppresses the clear. Plain text
terminals receive a form feed when clearing is allowed.

## Return value

Returns `nil` on success.

## Errors

A suppressed clear can still succeed. Do not infer terminal capabilities from success.
An operation that triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.ClearScreen(); err != nil {
    return err
}
return d.Println("Main menu")
```

## See also

[`Door.ClearLine`](Door-ClearLine.md),
[`Door.SetCursor`](Door-SetCursor.md),
[`Door.SaveScreen`](Door-SaveScreen.md),
[`od_clr_scr`](../api/od_clr_scr.md),
[Go errors](index.md#errors)
