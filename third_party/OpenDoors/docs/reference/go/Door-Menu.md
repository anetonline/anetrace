# `Door.Menu` (Go)

Display a file and wait for a valid hotkey.

## Synopsis

```go
func (d *Door) Menu(path, choices string) (rune, bool, error)
```

## Description

Supply a nonempty display path and a nonempty sequence of printable ASCII choices.
Omit the extension to select a compatible variant. A valid key can interrupt display
before the end of the file. Otherwise the call waits for a choice. Matching ignores
case and returns the spelling in the choices. Use [HotkeyMenu](Door-HotkeyMenu.md) for Enter,
other controls or display without waiting. Use native path bytes on Unix and
ASCII paths on Windows. Embedded NULs are invalid.

## Return value

The selected rune, true and nil. Failure to open the file returns zero, false and nil.
Check the error first. Use the missing-file result to draw a plain fallback menu.

## Errors

Invalid choices report `ErrInvalidParameter`. Other native failures can report
`ErrNative`. Complete any partial character and consume any replayed key first.
Otherwise the call reports `ErrUnsupported`. Clearing input explicitly discards both
and all queued type-ahead.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
key, ok, err := d.Menu("MAIN", "PQ")
if err != nil {
    return err
}
if !ok {
    if err := d.Print("Play or quit? [PQ] "); err != nil {
        return err
    }
    key, err = d.Answer("PQ")
    if err != nil {
        return err
    }
}
return d.Printf("Selected %c\n", key)
```

## See also

[`Door.SendFile`](Door-SendFile.md),
[`Door.Answer`](Door-Answer.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Go errors](index.md#errors)
