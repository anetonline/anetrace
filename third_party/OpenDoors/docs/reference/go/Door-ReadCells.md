# `Door.ReadCells` (Go)

Copy a rectangular block of text and IBM attributes.

## Synopsis

```go
func (d *Door) ReadCells(r Rect) ([]Cell, error)
```

## Description

Coordinates are zero-based and inclusive. The rectangle must fit the active window. In a remote call the source is the virtual session screen,
including cells outside the operator’s visible area. The cursor stays in place.
A zero `Rect` selects just the upper-left cell.

## Return value

A detached `[]Cell`, left to right then top to bottom. The cell at relative
offset `(x, y)` is `cells[y*width+x]`, where `width = r.Right-r.Left+1`.
Each cell has a CP437-decoded `Rune` and a complete `Attribute` byte.

## Errors

Invalid bounds give `ErrInvalidParameter`. Use a session with ANSI, AVATAR or RIP screen support. A missing graphics mode can give `ErrNoANSI`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
r := od.Rect{Left: 2, Top: 1, Right: 20, Bottom: 1}
cells, err := d.ReadCells(r)
if err != nil {
    return err
}
for i := range cells {
    cells[i].Attribute = 0x1f
}
return d.WriteCells(r, cells)
```

## See also

[`Door.Cell`](Door-Cell.md),
[`Door.WriteCells`](Door-WriteCells.md),
[`Door.SaveScreen`](Door-SaveScreen.md),
[`od_gettext`](../api/od_gettext.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
