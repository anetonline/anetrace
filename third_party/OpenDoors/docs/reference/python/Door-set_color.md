# `Door.set_color` (Python)

Select foreground and background colors for subsequent output.

## Synopsis

```python
door.set_color(foreground: Color, background: Color) -> None
```

## Description

Pass the foreground first. The foreground occupies the low four bits of the IBM
attribute. A bright background sets bit 7, which some terminals interpret as blink.
The current selection also affects newly cleared cells. Use `Color` members or integer
palette indices.

| Index | Color | Index | Color |
| --- | --- | --- | --- |
| 0 | `BLACK` | 8 | `DARK_GREY` |
| 1 | `BLUE` | 9 | `LIGHT_BLUE` |
| 2 | `GREEN` | 10 | `LIGHT_GREEN` |
| 3 | `CYAN` | 11 | `LIGHT_CYAN` |
| 4 | `RED` | 12 | `LIGHT_RED` |
| 5 | `MAGENTA` | 13 | `LIGHT_MAGENTA` |
| 6 | `BROWN` | 14 | `YELLOW` |
| 7 | `GREY` | 15 | `WHITE` |

## Return value

Returns `None` on success.

## Errors

A terminal without suitable color support reports `Unsupported`. Indices outside 0–15
raise `ValueError`.

## Example

`door` is inside its `with` block.

```python
from opendoors import Color

door.set_color(Color.YELLOW, Color.BLUE)
door.println("Scoreboard")
```

## See also

[`Door.set_attribute`](Door-set_attribute.md),
[`Door.cell`](Door-cell.md),
[`Door.terminal`](Door-terminal.md),
[`od_set_color`](../api/od_set_color.md),
[Python exceptions](index.md#ownership-and-errors)
