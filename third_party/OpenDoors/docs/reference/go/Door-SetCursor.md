# `Door.SetCursor` (Go)

Move to a position in the active text window.

## Synopsis

```go
func (d *Door) SetCursor(row, col int) error
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The active window can be
smaller than the reported terminal dimensions. AVATAR addresses at most index 254 in
either direction. An invalid move leaves the cursor unchanged.

## Return value

Returns `nil` on success.

## Errors

A position outside the active window reports `ErrInvalidParameter`. Missing screen
capabilities can report `ErrNoANSI`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.SetCursor(0, 0)
```

## See also

[`Door.Cursor`](Door-Cursor.md),
[`Door.Cell`](Door-Cell.md),
[`Door.Terminal`](Door-Terminal.md),
[`od_set_cursor`](../api/od_set_cursor.md),
[Go errors](index.md#errors)
