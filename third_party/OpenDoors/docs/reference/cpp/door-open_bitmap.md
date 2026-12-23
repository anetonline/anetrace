# `door::open_bitmap` (C++20)

Switch the local operator window to indexed bitmap mode.

## Synopsis

```cpp
[[nodiscard]] bitmap open_bitmap(bitmap_mode mode);
```

## Description

Pass `bitmap_mode{width, height, colors, aspect_width, aspect_height}`. Logical
dimensions must be positive. The palette has 1 through 256 entries and defaults to
256. Leave both aspect dimensions zero for the logical aspect or supply both to
request a ratio such as 4 to 3.

Only one bitmap may be active. Supported windows include in-process X11 and Wayland
displays and the Windows console GDI display. Remote terminal output continues
during a call.

## Return value

A noncopyable, nonmovable `bitmap`. Close it before the door ends. Scope exit also restores text mode.

## Errors

Invalid dimensions, palette size or incomplete aspect pairs report
`errc::invalid_argument`. An unavailable backend or mode reports
`errc::unsupported`. A second bitmap can report `errc::native`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto image = d.open_bitmap({320, 200, 2, 4, 3});
const rgb palette[] = {{0, 0, 0}, {255, 255, 255}};
std::vector<unsigned char> pixels(320 * 200, 1);
image.present(pixels, palette);
```

## See also

[`bitmap::present`](bitmap-present.md),
[`bitmap::wait`](bitmap-wait.md),
[`bitmap::close`](bitmap-close.md),
[`od_local_bitmap_open`](../api/od_local_bitmap_open.md),
[C++ exceptions](index.md#errors)
