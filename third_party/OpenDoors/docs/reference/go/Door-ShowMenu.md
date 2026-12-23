# `Door.ShowMenu` (Go)

Let a hotkey interrupt a file and return when display finishes.

## Synopsis

```go
func (d *Door) ShowMenu(path, choices string) (rune, bool, error)
```

## Description

Pass a nonempty CP437 choice string. Matching ignores letter case and
returns the spelling in `choices`. Include `"\r"` to accept Enter.

Use a trusted display file path. Omitting the extension allows OpenDoors
to choose a compatible variant. A valid response interrupts display.

This is `HotkeyMenu(path, choices, false)`. Sending the file itself takes
time. There is no additional wait for an answer afterward.

## Return value

The selected rune, true and nil, or zero, false and nil if no key matched or the file could not be opened. Those two outcomes are indistinguishable.

## Errors

An empty path, empty choices or embedded NUL gives `ErrInvalidParameter`. Choices outside CP437 and non-ASCII Windows paths give `ErrEncoding`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
key, ok, err := d.ShowMenu("INTRO", "SQ")
if err != nil || !ok {
    return err
}
return d.Printf("Shortcut %c", key)
```

## See also

[`Door.HotkeyMenu`](Door-HotkeyMenu.md),
[`Door.SendFile`](Door-SendFile.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
