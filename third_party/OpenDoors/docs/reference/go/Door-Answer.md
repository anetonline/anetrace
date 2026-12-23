# `Door.Answer` (Go)

Wait for a printable choice without echo.

## Synopsis

```go
func (d *Door) Answer(choices string) (rune, error)
```

## Description

Supply a nonempty sequence of printable ASCII characters (codes 32–126). The call
consumes keys until an ASCII character matches, ignoring case. Navigation keys and
unrelated characters are skipped. Enter cannot be included. Use a decoded key read to
implement a default on Enter. The call neither displays a prompt nor adds a newline.

## Return value

A `rune` and nil error using the first matching spelling in the choices. For `"YN"`,
pressing lowercase y returns uppercase Y.

## Errors

An empty set, control character or non-ASCII choice reports `ErrInvalidParameter`.
Malformed remote UTF-8 reports `ErrEncoding` in strict mode. In replacement mode
the call skips U+FFFD and keeps waiting for a match. Carrier loss may report
`ErrDisconnected` or `ErrSessionEnded` if the kernel has already shut down.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.Print("Play again? [YN] "); err != nil {
    return err
}
key, err := d.Answer("YN")
if err != nil {
    return err
}
if key == 'Y' {
    return d.Println("Starting")
}
return nil
```

## See also

[`Door.Choose`](Door-Choose.md),
[`Door.HotkeyMenu`](Door-HotkeyMenu.md),
[`Door.ReadKey`](Door-ReadKey.md),
[`Door.ReadLine`](Door-ReadLine.md),
[`Door.Menu`](Door-Menu.md),
[`od_get_input`](../api/od_get_input.md),
[Go errors](index.md#errors)
