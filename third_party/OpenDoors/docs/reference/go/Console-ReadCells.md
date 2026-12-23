# `Console.ReadCells` (Go)

Copy character and attribute pairs from the local console.

## Synopsis

```go
func (c *Console) ReadCells(r Rect) ([]Cell, error)
```

## Description

Coordinates are zero-based and inclusive. The rectangle must fit the active window. Use `c.Bounds()` for this callback. The source is the operator’s screen even during a remote call. The slice is independent of future redraws.

## Return value

A row-major `[]Cell` with CP437-decoded runes and IBM attributes.

## Errors

Unordered edges or positions outside the local window give `ErrInvalidParameter`. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
cells, err := c.ReadCells(od.Rect{})
if err != nil {
    return err
}
return c.SetAttribute(cells[0].Attribute)
```

## See also

[`Console.WriteCells`](Console-WriteCells.md),
[`Console.Bounds`](Console-Bounds.md),
[`Door.ReadCells`](Door-ReadCells.md),
[`ODScrnGetText`](../personality/ODScrnGetText.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
