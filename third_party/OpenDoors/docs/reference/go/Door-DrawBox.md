# `Door.DrawBox` (Go)

Draw a border and fill its interior with the current attribute.

## Synopsis

```go
func (d *Door) DrawBox(r Rect) error
```

## Description

Pass `Rect{Left, Top, Right, Bottom}` with zero-based, inclusive edges. The horizontal
coordinate comes first. The region from (2, 1) through (21, 5) is 20 columns wide and
five rows high. The box must fit entirely in the active window and within the first 80
columns and 25 rows, even on a larger terminal. Both dimensions must be at least two.
The operation overwrites existing cells. Save a snapshot first for a temporary
overlay.

## Return value

Returns `nil` on success.

## Errors

Reversed, degenerate or oversized bounds report `ErrInvalidParameter`. A position
outside the active window reports `ErrInvalidParameter`. Missing screen capabilities
can report `ErrNoANSI`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
panel := opendoors.Rect{Left: 2, Top: 1, Right: 21, Bottom: 5}
return d.DrawBox(panel)
```

## See also

[`Door.WithWindow`](Door-WithWindow.md),
[`Door.Scroll`](Door-Scroll.md),
[`Door.SaveScreen`](Door-SaveScreen.md),
[`Door.SetColor`](Door-SetColor.md),
[`od_draw_box`](../api/od_draw_box.md),
[Go errors](index.md#errors)
