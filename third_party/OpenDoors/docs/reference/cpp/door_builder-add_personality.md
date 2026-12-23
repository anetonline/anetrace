# `door_builder::add_personality` (C++20)

Register a named operator layout before native initialization.

## Synopsis

```cpp
door_builder& add_personality(std::string_view name, int top, int bottom,
                              personality_handler callback);
```

## Description

Pass a case-insensitive name of 1 through 32 bytes. The zero-based inclusive range
from `top` through `bottom` gives the rows for ordinary door output. Rows 0 through
22 leave the bottom two rows for status. Up to seven custom personalities can be
registered.

The `personality_handler` is a `std::function<void(personality_action)>`. Handle
`initialize` and `deinitialize` to acquire and release keys. `display1` through
`display8` request full draws, and `update1` through `update8` request incremental
updates. `custom_key` signals an operator key. Keep captures alive until shutdown.
The [static console helpers](console-set_cursor.md) are available during
initialization.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

An invalid name, embedded NUL, reversed rows, rows outside 0 through 24,
an empty handler or an eighth registration reports `errc::invalid_argument`. Native registration runs at
startup and can report `errc::unsupported`.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().enable_personalities()
    .add_personality("Scores", 0, 22, [](personality_action action) {
        if (action == personality_action::display1) {
            // Draw the normal status display in rows 23 and 24.
        }
    });
```

## See also

[`door_builder::enable_personalities`](door_builder-enable_personalities.md),
[`door::set_personality`](door-set_personality.md),
[`console::add_key`](console-add_key.md),
[`od_add_personality`](../api/od_add_personality.md),
[C++ exceptions](index.md#errors)
