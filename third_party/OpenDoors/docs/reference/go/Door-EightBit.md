# `Door.EightBit` (Go)

Check whether OpenDoors considers the character path eight-bit clean.

## Synopsis

```go
func (d *Door) EightBit() (bool, error)
```

## Description

This flag describes framing. ANSI capability, UTF-8 encoding and the two
Telnet BINARY directions are separate properties. The initial flag is false
unless set by startup options or a launcher record. BBSDEV sets it true.

## Return value

True for an eight-bit path and false for a seven-bit path. Check the error before using the flag.

## Errors

An expired door gives `ErrSessionEnded`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
wide, err := d.EightBit()
if err != nil {
    return err
}
if wide {
    return d.Repeat('─', 40)
}
return d.Repeat('-', 40)
```

## See also

[`Door.SetEightBit`](Door-SetEightBit.md),
[`Door.TelnetBinary`](Door-TelnetBinary.md),
[`Door.Terminal`](Door-Terminal.md),
[`od_get_user_8bit`](../api/od_get_user_8bit.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
