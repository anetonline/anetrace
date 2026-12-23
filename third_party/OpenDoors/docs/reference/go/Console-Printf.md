# `Console.Printf` (Go)

Format Go values and display them only on the operator console.

## Synopsis

```go
func (c *Console) Printf(format string, args ...any) error
```

## Description

Uses `fmt.Sprintf`, then the session CP437 conversion policy. Output starts at the local cursor with the current attribute. Line endings pass through unchanged. Native color markup is literal. Use a fixed format when printing variable text.

## Return value

Nil when the local write is dispatched. No byte count is reported.

## Errors

Strict conversion can give `ErrEncoding`. Encoded output over 2,147,483,647 bytes gives `ErrInvalidParameter`. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
s, err := c.Settings()
if err != nil {
    return err
}
return c.Printf("Calls %d", s.System.Calls)
```

## See also

[`Console.SetCursor`](Console-SetCursor.md),
[`Console.SetAttribute`](Console-SetAttribute.md),
[`Door.Printf`](Door-Printf.md),
[`ODScrnDisplayBuffer`](../personality/ODScrnDisplayBuffer.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
