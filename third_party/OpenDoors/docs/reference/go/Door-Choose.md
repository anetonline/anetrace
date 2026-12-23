# `Door.Choose` (Go)

Wait for one of a set of answers, including control characters.

## Synopsis

```go
func (d *Door) Choose(choices string) (rune, error)
```

## Description

Pass a nonempty CP437 choice string. Matching ignores letter case and
returns the spelling in `choices`. Include `"\r"` to accept Enter.

The native byte reader filters LF and ignores keys outside the choice set.
Use [Door.Answer](Door-Answer.md) for a prompt driven by decoded input.

## Return value

The matching choice as a Go rune. The method does not print the prompt or echo the selection.

## Errors

Empty choices, LF-only choices or embedded NUL give `ErrInvalidParameter`. Characters outside CP437 give `ErrEncoding`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
if err := d.Print("Continue? [Y/n] "); err != nil {
    return err
}
key, err := d.Choose("YN\r")
if err != nil || key == 'N' {
    return err
}
return d.Println("Continuing")
```

## See also

[`Door.Answer`](Door-Answer.md),
[`Door.HotkeyMenu`](Door-HotkeyMenu.md),
[`Door.ReadKeyByte`](Door-ReadKeyByte.md),
[`od_get_answer`](../api/od_get_answer.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
