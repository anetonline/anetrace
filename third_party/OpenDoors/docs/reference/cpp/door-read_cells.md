# `door::read_cells` (C++20)

Copy a rectangular block of glyphs and attributes.

## Synopsis

```cpp
std::vector<screen_cell> read_cells(rect area) const;
```

## Description

Use zero-based `rect{left, top, right, bottom}` with inclusive edges in the active
window. The first element represents the upper-left cell. The index for an offset
within the region is `row * width + column`.

## Return value

A row-major `std::vector<screen_cell>`. Each cell contains a `char32_t character`
decoded from CP437 and an `unsigned char attribute`. Changes to the vector leave the
display alone.

## Errors

Negative, reversed, overflowing or out-of-window bounds report
`errc::invalid_argument`. An unsupported terminal can report `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto heading = d.read_cells({0, 0, 39, 0});
d.write_cells({0, 1, 39, 1}, heading);
```

## See also

[`door::cell`](door-cell.md),
[`door::write_cells`](door-write_cells.md),
[`door::save_screen`](door-save_screen.md),
[`od_gettext`](../api/od_gettext.md),
[C++ exceptions](index.md#errors)
