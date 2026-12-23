# `Door.WriteCells` (Go)

Replace a block of screen cells while preserving the cursor.

## Synopsis

```go
func (d *Door) WriteCells(r Rect, cells []Cell) error
```

## Description

Coordinates are zero-based and inclusive. The rectangle must fit the active window. Supply exactly `(r.Right-r.Left+1)*(r.Bottom-r.Top+1)` cells,
row by row without separators. Each `Cell` carries a rune and a complete IBM
attribute. OpenDoors updates the screen model and normally sends changed
areas to the remote terminal. Set `Settings.Options.FullPut` to send all cells.
The input slice can be reused on return.

## Return value

Nil after the block is accepted. This does not confirm delivery to a remote terminal.

## Errors

Invalid bounds give `ErrInvalidParameter`. Use a session with ANSI, AVATAR or RIP screen support. A missing graphics mode can give `ErrNoANSI`. A length mismatch gives `ErrInvalidParameter`. A rune outside CP437 gives `ErrEncoding` in strict mode or a question mark in replacement mode.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
r := od.Rect{Left: 4, Top: 3, Right: 5, Bottom: 3}
return d.WriteCells(r, []od.Cell{
    {Rune: 'O', Attribute: 0x1f},
    {Rune: 'K', Attribute: 0x1e},
})
```

## See also

[`Door.ReadCells`](Door-ReadCells.md),
[`Door.SetAttribute`](Door-SetAttribute.md),
[`Door.Repeat`](Door-Repeat.md),
[`od_puttext`](../api/od_puttext.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
