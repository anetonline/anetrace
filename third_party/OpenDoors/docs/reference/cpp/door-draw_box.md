# `door::draw_box` (C++20)

Draw a border and fill its interior with the current attribute.

## Synopsis

```cpp
void draw_box(rect area);
```

## Description

Pass `rect{left, top, right, bottom}` with zero-based, inclusive edges. The horizontal
coordinate comes first. The region from (2, 1) through (21, 5) is 20 columns wide and
five rows high. The box must fit entirely in the active window and within the first 80
columns and 25 rows, even on a larger terminal. Both dimensions must be at least two.
The operation overwrites existing cells. Save a snapshot first for a temporary
overlay.

## Return value

Returns `void` on success.

## Errors

Reversed, degenerate or oversized bounds report `errc::invalid_argument`. A position
outside the active window reports `errc::invalid_argument`. Missing screen
capabilities can report `errc::unsupported`.

## Example

`door` is an active `opendoors::door&`.

```cpp
opendoors::rect panel{2, 1, 21, 5};
door.draw_box(panel);
```

## See also

[`door::scroll`](door-scroll.md),
[`door::save_screen`](door-save_screen.md),
[`door::set_color`](door-set_color.md),
[`od_draw_box`](../api/od_draw_box.md),
[C++ exceptions](index.md#errors)
