# `Console.SetStatusText` (Go)

Replace the shared console personality work string.

## Synopsis

```go
func (c *Console) SetStatusText(text string) error
```

## Description

Supply up to 79 CP437 bytes without NUL. The empty string clears the buffer. Setting text alone draws nothing. Use `Printf` for immediate output. The next callback can overwrite this scratch space.

## Return value

Nil after the string is copied.

## Errors

An embedded NUL or overlong value gives `ErrInvalidParameter`. A strict conversion failure gives `ErrEncoding`. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
if err := c.SetStatusText("Index ready"); err != nil {
    return err
}
return c.RequestUpdate()
```

## See also

[`Console.StatusText`](Console-StatusText.md),
[`Console.RequestUpdate`](Console-RequestUpdate.md),
[`szStatusText`](../personality/szStatusText.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
