# `Door.SetColor` (Go)

Select foreground and background colors for subsequent output.

## Synopsis

```go
func (d *Door) SetColor(fg, bg Color) error
```

## Description

Pass the foreground first. The foreground occupies the low four bits of the IBM
attribute. A bright background sets bit 7, which some terminals interpret as blink.
The current selection also affects newly cleared cells. Use the `opendoors` package
constants of type `Color`.

| Index | Color | Index | Color |
| --- | --- | --- | --- |
| 0 | `Black` | 8 | `DarkGrey` |
| 1 | `Blue` | 9 | `LightBlue` |
| 2 | `Green` | 10 | `LightGreen` |
| 3 | `Cyan` | 11 | `LightCyan` |
| 4 | `Red` | 12 | `LightRed` |
| 5 | `Magenta` | 13 | `LightMagenta` |
| 6 | `Brown` | 14 | `Yellow` |
| 7 | `Grey` | 15 | `White` |

## Return value

Returns `nil` on success.

## Errors

A terminal without suitable color support reports `ErrNoANSI`. Indices above `White`
return `ErrInvalidParameter`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.SetColor(opendoors.Yellow, opendoors.Blue); err != nil {
    return err
}
return d.Println("Scoreboard")
```

## See also

[`Door.SetAttribute`](Door-SetAttribute.md),
[`Door.Cell`](Door-Cell.md),
[`Door.Terminal`](Door-Terminal.md),
[`od_set_color`](../api/od_set_color.md),
[Go errors](index.md#errors)
