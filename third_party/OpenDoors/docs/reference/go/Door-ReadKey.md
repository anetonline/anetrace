# `Door.ReadKey` (Go)

Read a decoded key without its source.

## Synopsis

```go
func (d *Door) ReadKey() (Key, error)
```

## Description

This consumes one key and discards the local or remote origin. Ordinary controls
remain characters. The native translator recognizes terminal sequences and remote
NUL-prefixed scan codes. Use raw input to preserve protocol bytes.

Inspect `Key.Code` first. `KeyRune` carries `Rune` and `KeyExtended` carries the
original `Scan` byte. Named special keys include `KeyShiftTab`, `KeyHome`, `KeyEnd`,
`KeyUp`, `KeyDown`, `KeyLeft`, `KeyRight`, `KeyPageUp`, `KeyPageDown`, `KeyInsert`,
`KeyDelete`, `KeyF1` through `KeyF12`.

## Return value

A `Key` and nil error. Only inspect the key on success.

## Errors

Malformed remote UTF-8 reports `ErrEncoding` in strict mode. Replacement mode yields
U+FFFD. Carrier loss may report `ErrDisconnected` or `ErrSessionEnded` if the kernel
has already shut down.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
key, err := d.ReadKey()
if err != nil {
    return err
}
if key.Code == opendoors.KeyRune && key.Rune == 'q' {
    return d.Println("Quit")
}
return nil
```

## See also

[`Door.ReadEvent`](Door-ReadEvent.md),
[`Door.Answer`](Door-Answer.md),
[`Door.ReadRaw`](Door-ReadRaw.md),
[`od_get_input`](../api/od_get_input.md),
[Go errors](index.md#errors)
