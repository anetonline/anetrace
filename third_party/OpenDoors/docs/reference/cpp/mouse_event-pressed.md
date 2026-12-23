# `mouse_event::pressed` (C++20)

Test whether a mouse button was held when the event was recorded.

## Synopsis

```cpp
bool pressed(mouse_button b) const noexcept;
```

## Description

Pass `mouse_button::left`, `middle`, `right`, `x1` or `x2`.
Use the qualified type `opendoors::mouse_event` on Windows to avoid a clash
with the Windows function of the same name. The test reads the event’s
button mask, so it also works on motion and wheel events.

## Return value

`true` when the selected bit is present. A held button can remain set across many
events.

## Errors

This operation is `noexcept`.

## Example

Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto image = d.open_bitmap({320, 200, 2});
if (auto e = image.wait(20ms)) {
    if (auto m = std::get_if<opendoors::mouse_event>(&*e); m && m->pressed(mouse_button::left))
        d.println("Left button held");
}
```

## See also

[`bitmap::wait`](bitmap-wait.md),
[`bitmap::pointer_visible`](bitmap-pointer_visible.md),
[`od_local_bitmap_wait`](../api/od_local_bitmap_wait.md),
[C++ exceptions](index.md#errors)
