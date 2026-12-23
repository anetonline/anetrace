# `Door.ReadLine` (Go)

Edit and echo a bounded line of caller input.

## Synopsis

```go
func (d *Door) ReadLine(capacity int) (string, error)
```

## Description

The capacity is 1 through 65534 bytes in the active connection encoding, excluding the
terminator. A character that would exceed the remaining space is ignored. Backspace
and Delete remove the last character and free its full byte width. The editor keeps
waiting for Enter even at capacity.

CR, LF and CR LF each terminate one line. CR returns immediately. The next decoded
read skips a paired LF from that source. A raw read still sees it. Echo uses CP437
cells even on UTF-8 sessions. Replacement mode can echo `?` while retaining the
original character in the returned string.

## Return value

A Go `string` and nil error without the line ending. Enter on an empty line returns
empty text.

## Errors

Invalid capacity reports `ErrInvalidParameter`. In strict mode an unrepresentable echo
can report `ErrEncoding` after earlier characters have been echoed. An operation that
triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.Print("Name: "); err != nil {
    return err
}
name, err := d.ReadLine(30)
if err != nil {
    return err
}
if name == "" {
    return d.Println("Guest")
}
return nil
```

## See also

[`Door.ReadLineRange`](Door-ReadLineRange.md),
[`Door.EditText`](Door-EditText.md),
[`Door.EditField`](Door-EditField.md),
[`Door.Answer`](Door-Answer.md),
[`Door.ReadEvent`](Door-ReadEvent.md),
[`Door.Terminal`](Door-Terminal.md),
[`od_get_input`](../api/od_get_input.md),
[Go errors](index.md#errors)
