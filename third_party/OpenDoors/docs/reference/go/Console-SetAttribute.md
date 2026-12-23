# `Console.SetAttribute` (Go)

Choose the IBM attribute for subsequent console text.

## Synopsis

```go
func (c *Console) SetAttribute(attr byte) error
```

## Description

Supply the complete attribute byte. The low four bits select the foreground, bits 4–6 the background and bit 7 the blink or bright-background bit. This affects operator output only.

## Return value

Nil after the local attribute is selected.

## Errors

Every byte is a valid attribute. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
if err := c.SetAttribute(0x1e); err != nil {
    return err
}
return c.Printf("Waiting")
```

## See also

[`Console.Printf`](Console-Printf.md),
[`Door.SetAttribute`](Door-SetAttribute.md),
[`ODScrnSetAttribute`](../personality/ODScrnSetAttribute.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
