# `Console.AddKey` (Go)

Register a custom key when initializing a personality.

## Synopsis

```go
func (c *Console) AddKey(key uint16) error
```

## Description

Pass an IBM key code with the scan byte high and ASCII byte low. During
`od.PersonalityHotKey` inspect `uint16(s.Keys.LastHotKey)` from `c.Settings()`.
Reserve a unique code and remove it during `od.FinalizePersonality`.
Personality keys share 16 slots with `Setup.HotKeys`.

## Return value

Nil when the request was issued. A full table silently ignores the addition. Inspect `Keys.HotKeyCount` when space matters.

## Errors

The native helper does not report duplicate codes or overflow. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
return c.AddKey(0x6800)
```

## See also

[`Console.RemoveKey`](Console-RemoveKey.md),
[`Console.Settings`](Console-Settings.md),
[`ODStatAddKey`](../personality/ODStatAddKey.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
