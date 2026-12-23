# `door::open_window` (C++20)

Save the covered cells and draw a temporary bordered window.

## Synopsis

```cpp
[[nodiscard]] window open_window(rect area, std::string_view title = {}, window_style style = {});
```

## Description

Use zero-based `rect{left, top, right, bottom}` with inclusive edges in the active
window. The rectangle must fit in 80 columns by 25 rows and measure at least three
cells on each axis. The optional UTF-8 title is converted to CP437 and shortened to
fit. `window_style` holds three attribute bytes, `border` (0x1f), `title` (0x1e) and
`interior` (0x17).

Keep the guard inside the session. Restore overlapping windows in reverse order.
Scope exit attempts restoration silently. Call `close` explicitly to check it.

## Return value

A noncopyable, nonmovable `window`. Bind it to a local variable to keep it visible.

## Errors

Embedded NUL reports `errc::invalid_argument`. In strict mode invalid UTF-8 or a
character outside CP437 reports `errc::encoding`. Invalid geometry, unsupported
terminals or native allocation failures can prevent creation. If a callback
throws after native creation succeeds, the binding releases the handle and
attempts to restore the saved cells before propagating the exception.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto panel = d.open_window({4, 2, 37, 8}, "Help", {.border = 0x2f});
d.set_cursor(4, 6);
d.print("Press a key.");
d.read_key();
panel.close();
```

## See also

[`window::close`](window-close.md),
[`door::draw_box`](door-draw_box.md),
[`door::save_screen`](door-save_screen.md),
[`od_window_create`](../api/od_window_create.md),
[C++ exceptions](index.md#errors)
