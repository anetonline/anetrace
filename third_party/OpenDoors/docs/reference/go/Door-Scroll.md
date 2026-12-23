# `Door.Scroll` (Go)

Move the contents of a rectangle vertically.

## Synopsis

```go
func (d *Door) Scroll(r Rect, distance int) error
```

## Description

Pass `Rect{Left, Top, Right, Bottom}` with zero-based, inclusive edges. The horizontal
coordinate comes first. The region from (2, 1) through (21, 5) is 20 columns wide and
five rows high. A positive distance moves text up, a negative distance moves it down
and zero leaves cells unchanged. A distance at least the region’s height in magnitude
clears the region. New cells take the current attribute. The cursor returns to its
original position.

## Return value

Returns `nil` on success.

## Errors

Reversed edges or a distance outside −32768 through 32767 report
`ErrInvalidParameter`. A position outside the active window reports
`ErrInvalidParameter`. Missing screen capabilities can report `ErrNoANSI`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
panel := opendoors.Rect{Left: 2, Top: 1, Right: 21, Bottom: 5}
return d.Scroll(panel, 1)
```

## See also

[`Door.DrawBox`](Door-DrawBox.md),
[`Door.SetAttribute`](Door-SetAttribute.md),
[`Door.Cursor`](Door-Cursor.md),
[`od_scroll`](../api/od_scroll.md),
[Go errors](index.md#errors)
