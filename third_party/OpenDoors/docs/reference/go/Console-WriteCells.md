# `Console.WriteCells` (Go)

Replace a local rectangle with a row-major slice of cells.

## Synopsis

```go
func (c *Console) WriteCells(r Rect, cells []Cell) error
```

## Description

Coordinates are zero-based and inclusive. The rectangle must fit the active window. Supply exactly `(Right-Left+1)*(Bottom-Top+1)` cells, each with a CP437-representable rune and IBM attribute. The remote terminal receives no output.

## Return value

Nil on completion. The slice can be reused immediately.

## Errors

Invalid bounds or a length mismatch give `ErrInvalidParameter`. Strict conversion gives `ErrEncoding` for unsupported runes. Replacement mode writes `?`. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
return c.WriteCells(od.Rect{}, []od.Cell{
    {Rune: '*', Attribute: 0x1e},
})
```

## See also

[`Console.Bounds`](Console-Bounds.md),
[`Console.ReadCells`](Console-ReadCells.md),
[`Door.WriteCells`](Door-WriteCells.md),
[`ODScrnPutText`](../personality/ODScrnPutText.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
