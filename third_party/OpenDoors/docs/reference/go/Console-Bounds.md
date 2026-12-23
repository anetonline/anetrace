# `Console.Bounds` (Go)

Get the current local drawing limits.

## Synopsis

```go
func (c *Console) Bounds() (Rect, error)
```

## Description

The active local window can change between initialization, status drawing
and normal output. Query it during the operation that uses it. The remote
terminal can have different dimensions.

## Return value

An inclusive `Rect` with `Left` and `Top` zero. Width and height are `Right+1` and `Bottom+1`.

## Errors

Check the error before interpreting a zero rectangle. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
area, err := c.Bounds()
if err != nil {
    return err
}
return c.SetCursor(area.Bottom, 0)
```

## See also

[`Console.SetCursor`](Console-SetCursor.md),
[`Console.ReadCells`](Console-ReadCells.md),
[`Door.Terminal`](Door-Terminal.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
