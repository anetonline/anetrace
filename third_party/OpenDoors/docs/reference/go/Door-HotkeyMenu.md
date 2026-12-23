# `Door.HotkeyMenu` (Go)

Display a menu file and decide whether to wait after the last line.

## Synopsis

```go
func (d *Door) HotkeyMenu(path, choices string, wait bool) (rune, bool, error)
```

## Description

Pass a nonempty CP437 choice string. Matching ignores letter case and
returns the spelling in `choices`. Include `"\r"` to accept Enter.

Use a trusted display file path. Omitting the extension allows OpenDoors
to choose a compatible variant. A valid response interrupts display. With `wait` true,
the caller can still respond after the file finishes. False has the same
behavior as [Door.ShowMenu](Door-ShowMenu.md).

## Return value

The matching rune, true and nil. A file that cannot be opened or a completed display with no choice in non-waiting mode gives zero, false and nil.

## Errors

An empty path, empty choices or embedded NUL gives `ErrInvalidParameter`. Choices outside CP437 and non-ASCII Windows paths give `ErrEncoding`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
key, ok, err := d.HotkeyMenu("MAIL", "RQ\r", true)
if err != nil {
    return err
}
if !ok {
    return d.Println("Menu unavailable")
}
return d.Printf("Selection %q", key)
```

## See also

[`Door.Menu`](Door-Menu.md),
[`Door.ShowMenu`](Door-ShowMenu.md),
[`Door.Choose`](Door-Choose.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
