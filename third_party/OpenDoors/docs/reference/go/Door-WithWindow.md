# `Door.WithWindow` (Go)

Draw a temporary bordered window and restore the underlying cells.

## Synopsis

```go
func (d *Door) WithWindow(r Rect, style WindowStyle, work func() error) (err error)
```

## Description

Pass an inclusive zero-based rectangle at least three cells wide and
high inside the first 80 columns and 25 rows. `WindowStyle.Border`,
`Heading` and `Interior` are IBM attributes. An empty `Title` omits the
heading. Titles are centered, shortened to fit and omitted below seven
columns. `Settings.Options.BoxChars` controls the border glyphs.

The callback can use the door. Cursor coordinates still refer to the
original active window. Move the cursor into the interior explicitly.
Overlapping windows restore in reverse order of opening. If an earlier
callback returns or panics first, restoration waits until the later windows
close. The call performing restoration reports any cleanup errors. If the session already ended, cleanup can only
release storage.

## Return value

The callback error and any restoration errors reported by this call are joined. A failed open skips the callback.

## Errors

Invalid geometry, a nil callback or NUL in the title gives `ErrInvalidParameter`. Strict encoding can give `ErrEncoding`. ANSI or AVATAR is required (`ErrNoANSI`).

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
box := od.Rect{Left: 4, Top: 3, Right: 35, Bottom: 7}
style := od.WindowStyle{Title: "Help", Border: 0x1f, Heading: 0x1e, Interior: 0x17}
return d.WithWindow(box, style, func() error {
    if err := d.SetCursor(5, 6); err != nil {
        return err
    }
    if err := d.Print("Press any key"); err != nil {
        return err
    }
    _, err := d.ReadKey()
    return err
})
```

## See also

[`Door.DrawBox`](Door-DrawBox.md),
[`Door.Popup`](Door-Popup.md),
[`Door.SetCursor`](Door-SetCursor.md),
[`od_window_create`](../api/od_window_create.md),
[`od_window_remove`](../api/od_window_remove.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
