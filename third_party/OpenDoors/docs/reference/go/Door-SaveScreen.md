# `Door.SaveScreen` (Go)

Capture the entire session screen and display state.

## Synopsis

```go
func (d *Door) SaveScreen() (*Screen, error)
```

## Description

The snapshot owns character and attribute bytes, cursor position, window boundaries,
current attribute and scrolling state. Remote sessions use the virtual screen, which
can be larger than the local display. A local snapshot records scrolling as enabled.
The binding queries the required size, so no caller-supplied buffer is needed.

Keep this opaque value inside the session. Capture again after a resize. It is
unsuitable for persistent storage or transfer to another door.

## Return value

A `*Screen` and nil error.

## Errors

An unavailable screen or failed native capture can report `ErrNative`. Stop if the
session ends instead of trying to restore an incomplete capture.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
saved, err := d.SaveScreen()
if err != nil {
    return err
}
if err := d.Println("Press a key to return"); err != nil {
    return err
}
if _, err := d.ReadKey(); err != nil {
    return err
}
return d.RestoreScreen(saved)
```

## See also

[`Door.SaveLocalScreen`](Door-SaveLocalScreen.md),
[`Door.ScreenSnapshotSize`](Door-ScreenSnapshotSize.md),
[`Door.RestoreScreen`](Door-RestoreScreen.md),
[`Door.Terminal`](Door-Terminal.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[`od_save_screen_ex`](../api/od_save_screen_ex.md),
[Go errors](index.md#errors)
