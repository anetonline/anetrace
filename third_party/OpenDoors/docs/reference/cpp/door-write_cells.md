# `door::write_cells` (C++20)

Replace a rectangle with a row-major sequence of screen cells.

## Synopsis

```cpp
void write_cells(rect area, std::span<const screen_cell> cells);
```

## Description

Use zero-based `rect{left, top, right, bottom}` with inclusive edges in the active
window. Supply exactly one `screen_cell` per position, left to right and top to
bottom. Each cell carries a Unicode character and an attribute byte. Conversion to
CP437 finishes before any cells are sent. The span is borrowed only for this call.

## Return value

Returns `void` on success.

## Errors

Invalid bounds or a mismatched cell count report `errc::invalid_argument`.
Unrepresentable glyphs report `errc::encoding` in strict mode. Some terminals cannot
restore cells.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
const screen_cell marker[] = {{U'O', 0x1f}, {U'K', 0x1f}};
d.write_cells({2, 1, 3, 1}, marker);
```

## See also

[`door::read_cells`](door-read_cells.md),
[`door::restore_screen`](door-restore_screen.md),
[`od_puttext`](../api/od_puttext.md),
[C++ exceptions](index.md#errors)
