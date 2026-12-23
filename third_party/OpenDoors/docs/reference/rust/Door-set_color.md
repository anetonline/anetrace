# `Door::set_color` (Rust)

Select foreground and background colors for subsequent output.

## Synopsis

```rust
pub fn set_color(&mut self, foreground: Color, background: Color) -> Result<()>
```

Related type · [`Color`](types.md#color)

## Description

Pass the foreground first. The foreground occupies the low four bits of the IBM
attribute. A bright background sets bit 7, which some terminals interpret as blink.
The current selection also affects newly cleared cells. Use variants of `Color`.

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

Returns `Ok(())` on success.

## Errors

A terminal without suitable color support reports `Error::NoAnsi`. The enum restricts
both arguments to valid palette entries.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_color(Color::Yellow, Color::Blue)?;
door.println("Scoreboard")?;
```

## See also

[`Door::set_attribute`](Door-set_attribute.md),
[`Door::cell`](Door-cell.md),
[`Door::terminal`](Door-terminal.md),
[`od_set_color`](../api/od_set_color.md),
[Rust errors](index.md#errors)
