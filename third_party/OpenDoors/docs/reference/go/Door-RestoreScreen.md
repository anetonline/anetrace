# `Door.RestoreScreen` (Go)

Redraw a previously captured session screen.

## Synopsis

```go
func (d *Door) RestoreScreen(screen *Screen) error
```

## Description

Supply an unchanged snapshot from the same session. Current rows, columns and storage
size must match. After restoring cells the library restores the saved window, cursor,
attribute and scrolling flag. Plain remote terminals receive a best-effort text
rendering. If the terminal has resized, redraw the application from its data instead.

## Return value

Returns `nil` on success.

## Errors

Incompatible dimensions or size report `ErrInvalidParameter`. A nil or foreign screen
returns `ErrInvalidParameter`. A failure during output can leave a partially updated
terminal.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
saved, err := d.SaveScreen()
if err != nil {
    return err
}
if err := d.ClearScreen(); err != nil {
    return err
}
return d.RestoreScreen(saved)
```

## See also

[`Door.SaveScreen`](Door-SaveScreen.md),
[`Door.ClearScreen`](Door-ClearScreen.md),
[`od_restore_screen_ex`](../api/od_restore_screen_ex.md),
[Go errors](index.md#errors)
