# `bitmap::wait` (C++20)

Read one local bitmap event or poll the window.

## Synopsis

```cpp
std::optional<bitmap_event> wait(std::optional<duration> timeout = {});
```

## Description

Omit the timeout to block or pass zero to poll. Finite waits round up to whole
milliseconds and must fall between zero and 4,294,967,294 ms. Read caller input
separately with `door::read_event`. On a `close_request`, close the bitmap before
doing anything else with it.

## Return value

An optional `bitmap_event` variant of `char32_t`, `extended_key`, `mouse_event` or
`close_request`. Timeout gives `std::nullopt`. Mouse events contain `action`
(`move`, `button` or `wheel`), logical pixel coordinates `x` and `y`, signed
`wheel_x` and `wheel_y` and the current `buttons` mask. Coordinates outside the
image are reported as -1.

## Errors

Invalid waits report `errc::invalid_argument`. Waiting or presenting after a close
request can report `errc::native`. Using a closed bitmap reports
`errc::invalid_argument`. An unavailable backend reports `errc::unsupported`.

## Example

Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto image = d.open_bitmap({320, 200, 2});
if (auto e = image.wait(20ms); e && std::holds_alternative<close_request>(*e))
    image.close();
```

## See also

[`mouse_event::pressed`](mouse_event-pressed.md),
[`bitmap::pointer_visible`](bitmap-pointer_visible.md),
[`bitmap::close`](bitmap-close.md),
[`od_local_bitmap_wait`](../api/od_local_bitmap_wait.md),
[C++ exceptions](index.md#errors)
