# `Door.SetEightBit` (Go)

Override the character framing recorded for this call.

## Synopsis

```go
func (d *Door) SetEightBit(enabled bool) error
```

## Description

Pass true for eight bits or false for seven. Use a result learned from
the caller or launcher. This operation does not negotiate Telnet BINARY,
set a text encoding or probe terminal support. To provide a default before
initialization use `Setup.EightBit`. DORINFO, CHAIN.TXT, GAP-style DOOR.SYS
and BBSDEV records can override that default.

## Return value

Nil when the flag was recorded. A subsequent `EightBit` reads the new value.

## Errors

After shutdown the setter gives `ErrSessionEnded`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.SetEightBit(true)
```

## See also

[`Door.EightBit`](Door-EightBit.md),
[`Config.RunWith`](Config-RunWith.md),
[`Door.TelnetBinary`](Door-TelnetBinary.md),
[`od_set_user_8bit`](../api/od_set_user_8bit.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
