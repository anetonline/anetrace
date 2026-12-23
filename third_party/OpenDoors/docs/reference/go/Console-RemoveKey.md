# `Console.RemoveKey` (Go)

Unregister a personality key during finalization.

## Synopsis

```go
func (c *Console) RemoveKey(key uint16) error
```

## Description

Pass the same IBM key code used with `AddKey`. The first match is removed. The last active entry can move into that slot along with its callback. Look up keys by code if you need to find them again.

## Return value

Nil when processed, including when the key is absent.

## Errors

Missing keys produce no diagnostic. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
return c.RemoveKey(0x6800)
```

## See also

[`Console.AddKey`](Console-AddKey.md),
[`Console.Settings`](Console-Settings.md),
[`ODStatRemoveKey`](../personality/ODStatRemoveKey.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
