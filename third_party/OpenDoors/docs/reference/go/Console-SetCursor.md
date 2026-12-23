# `Console.SetCursor` (Go)

Move the local text cursor during a personality operation.

## Synopsis

```go
func (c *Console) SetCursor(row, col int) error
```

## Description

Pass the zero-based row first and column second. Positions are relative to the active local window. Use `Bounds` before targeting a status row. The remote cursor is independent.

## Return value

Nil after the local move.

## Errors

Negative coordinates and positions beyond the current window give `ErrInvalidParameter`. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
if err := c.SetCursor(0, 0); err != nil {
    return err
}
return c.Printf("Online")
```

## See also

[`Console.Bounds`](Console-Bounds.md),
[`Console.Printf`](Console-Printf.md),
[`ODScrnSetCursorPos`](../personality/ODScrnSetCursorPos.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
