# `Door.ScrollWithoutClear` (Go)

Move rows when the application will immediately redraw exposed cells.

## Synopsis

```go
func (d *Door) ScrollWithoutClear(r Rect, distance int) error
```

## Description

Coordinates are zero-based and inclusive. The rectangle must fit the active window. Positive distances scroll up and expose rows at the bottom.
Negative distances scroll down. Zero leaves the region alone. Movement is
clamped to the height. ANSI can omit clearing. AVATAR still blanks the exposed
rows. Redraw every exposed cell before depending on its contents.

## Return value

Nil on success. Use [Door.Scroll](Door-Scroll.md) for automatic clearing.

## Errors

Bad bounds and distances outside the signed 32-bit range give `ErrInvalidParameter`. Missing graphics support gives `ErrNoANSI`. AVATAR has a maximum coordinate of 254 in Go.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
r := od.Rect{Right: 39, Bottom: 10}
if err := d.ScrollWithoutClear(r, 1); err != nil {
    return err
}
if err := d.SetCursor(r.Bottom, r.Left); err != nil {
    return err
}
return d.Repeat(' ', r.Right-r.Left+1)
```

## See also

[`Door.Scroll`](Door-Scroll.md),
[`Door.WriteCells`](Door-WriteCells.md),
[`od_scroll`](../api/od_scroll.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
