# `Door.Popup` (Go)

Show a highlighted menu and read a selection or navigation command.

## Synopsis

```go
func (d *Door) Popup(menu PopupMenu) (int, error)
```

## Description

Set `PopupMenu.Left` and `Top` to the zero-based upper-left corner.
The framed menu and optional `Title` must fit the 80×25 display and the
active screen. Supply 1–21 nonempty `Items`, each at most 76 CP437 cells.
The first letter acts as a hotkey unless a caret marks another character.
Use `"E^xit"` for X. A trailing caret and a vertical bar in an item are invalid.

Move with Up and Down or 8 and 2. Enter chooses the highlighted row.
`AllowCancel` enables Escape and `PullDown` enables left and right navigation.

Each `Level` from 0 through 10 can hold one menu. By default a choice
restores the covered cells. With `Keep` choosing any item retains the menu, including item zero. Resume with just `PopupMenu{Level: n}`.
Use another level for a submenu. Cancellation and horizontal navigation
remove the menu even with `Keep`. Close retained levels in reverse order.

## Return value

A zero-based item index or `od.PopupCancel`, `od.PopupLeft` or `od.PopupRight`
with nil error. Check for negative results before indexing `Items`.

## Errors

Bad labels, geometry, level, a new menu on an occupied level or resuming
an empty level give `ErrInvalidParameter`. Strict encoding can give `ErrEncoding`.
The display requires ANSI or AVATAR (`ErrNoANSI`). Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
items := []string{"^Read", "^Write", "E^xit"}
i, err := d.Popup(od.PopupMenu{
    Title: "Mail", Items: items, Left: 12, Top: 4, AllowCancel: true,
})
if err != nil || i < 0 {
    return err
}
return d.Printf("Selected item %d", i+1)
```

## See also

[`Door.ClosePopup`](Door-ClosePopup.md),
[`EditorMenu.Popup`](EditorMenu-Popup.md),
[`Door.HotkeyMenu`](Door-HotkeyMenu.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
