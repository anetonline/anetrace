# `door::scroll` (C++20)

Move the contents of a rectangle vertically.

## Synopsis

```cpp
void scroll(rect area, int distance);
void scroll(rect area, int distance, scroll_mode mode);
```

## Description

Pass `rect{left, top, right, bottom}` with zero-based, inclusive edges. The horizontal
coordinate comes first. The region from (2, 1) through (21, 5) is 20 columns wide and
five rows high. A positive distance moves text up, a negative distance moves it down
and zero leaves cells unchanged. A distance at least the region’s height in magnitude
clears the region. New cells take the current attribute. The cursor returns to its
original position.

The two-argument form uses `scroll_mode::clear`. If you will overwrite
every exposed cell immediately, `scroll_mode::preserve` allows ANSI to
skip clearing. AVATAR can still clear those cells.

## Return value

Returns `void` on success.

## Errors

Reversed edges report `errc::invalid_argument`. A position outside the active window
reports `errc::invalid_argument`. Missing screen capabilities can report
`errc::unsupported`.

## Example

`door` is an active `opendoors::door&`.

```cpp
opendoors::rect panel{2, 1, 21, 5};
door.scroll(panel, 1);
```

## See also

[`door::draw_box`](door-draw_box.md),
[`door::set_attribute`](door-set_attribute.md),
[`door::cursor`](door-cursor.md),
[`od_scroll`](../api/od_scroll.md),
[C++ exceptions](index.md#errors)
