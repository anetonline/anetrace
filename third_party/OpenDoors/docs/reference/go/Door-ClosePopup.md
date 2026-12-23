# `Door.ClosePopup` (Go)

Remove a retained menu and restore the cells beneath it.

## Synopsis

```go
func (d *Door) ClosePopup(level int) error
```

## Description

Pass the same `Level` (0–10) used with `PopupMenu.Keep`. Release a
child menu before its parent. Closing an empty level is harmless in a live
session. Session cleanup also attempts to remove outstanding menus.

## Return value

Nil when the level is empty or the menu was removed.

## Errors

An out-of-range level gives `ErrInvalidParameter`. A native removal failure can return `ErrNative`. A closed session gives `ErrSessionEnded`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
_, err := d.Popup(od.PopupMenu{
    Level: 1, Keep: true, Items: []string{"^One", "^Two"},
})
if err != nil {
    return err
}
return d.ClosePopup(1)
```

## See also

[`Door.Popup`](Door-Popup.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
