# `door::set_color` (C++20)

Select foreground and background colors for subsequent output.

## Synopsis

```cpp
void set_color(color foreground, color background);
```

## Description

Pass the foreground first. The foreground occupies the low four bits of the IBM
attribute. A bright background sets bit 7, which some terminals interpret as blink.
The current selection also affects newly cleared cells. Use the scoped
`opendoors::color` values.

| Index | Color | Index | Color |
| --- | --- | --- | --- |
| 0 | `black` | 8 | `dark_gray` |
| 1 | `blue` | 9 | `light_blue` |
| 2 | `green` | 10 | `light_green` |
| 3 | `cyan` | 11 | `light_cyan` |
| 4 | `red` | 12 | `light_red` |
| 5 | `magenta` | 13 | `light_magenta` |
| 6 | `brown` | 14 | `yellow` |
| 7 | `light_gray` | 15 | `white` |

## Return value

Returns `void` on success.

## Errors

A terminal without suitable color support reports `errc::unsupported`. Use named
palette values.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.set_color(opendoors::color::yellow, opendoors::color::blue);
door.println("Scoreboard");
```

## See also

[`door::set_attribute`](door-set_attribute.md),
[`door::cell`](door-cell.md),
[`door::terminal`](door-terminal.md),
[`od_set_color`](../api/od_set_color.md),
[C++ exceptions](index.md#errors)
