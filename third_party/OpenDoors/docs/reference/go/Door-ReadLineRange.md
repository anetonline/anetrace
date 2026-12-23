# `Door.ReadLineRange` (Go)

Echo a line while restricting input to a range of byte values.

## Synopsis

```go
func (d *Door) ReadLineRange(capacity int, low, high byte) (string, error)
```

## Description

Set `capacity` to 1–65,534 bytes. The native editor applies the inclusive
`low` and `high` bounds to individual bytes and ignores out-of-range or
excess input. Backspace removes the preceding byte. CR finishes input even
outside the allowed range and echoes a line break. The native key reader
skips LF. For Unicode input or lines terminated by LF, use
[Door.ReadLine](Door-ReadLine.md).
Avoid NUL in text because it terminates the native string.

## Return value

A Go string decoded from CP437 without the line ending. Empty input succeeds.

## Errors

Bad capacity or `low > high` gives `ErrInvalidParameter`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
digits, err := d.ReadLineRange(4, '0', '9')
if err != nil {
    return err
}
return d.Printf("Extension %s", digits)
```

## See also

[`Door.ReadLine`](Door-ReadLine.md),
[`Door.EditField`](Door-EditField.md),
[`od_input_str`](../api/od_input_str.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
