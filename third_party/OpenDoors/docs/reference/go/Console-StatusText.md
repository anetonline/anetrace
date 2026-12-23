# `Console.StatusText` (Go)

Copy the shared status work string.

## Synopsis

```go
func (c *Console) StatusText() (string, error)
```

## Description

The built-in console personalities share a short CP437 work buffer. Read it when needed within this callback. Another operation can replace the contents. Keep persistent state in Go.

## Return value

A detached Go string of up to 79 decoded cells.

## Errors

An empty buffer is valid. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
text, err := c.StatusText()
if err != nil {
    return err
}
return c.Printf("%s", text)
```

## See also

[`Console.SetStatusText`](Console-SetStatusText.md),
[`Console.Printf`](Console-Printf.md),
[`szStatusText`](../personality/szStatusText.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
