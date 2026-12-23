# `door::set_personality` (C++20)

Activate an operator personality by name.

## Synopsis

```cpp
void set_personality(std::string_view name);
```

## Description

Choose `STANDARD`, `OD_ONEROW`, `REMOTEACCESS`, `WILDCAT`, `PCBOARD` or a registered
custom name. Native lookup ignores case and compares up to 32 bytes. Switching
layouts deinitializes the previous handler, initializes the new one and selects its
normal status display. Selecting the current layout again is harmless.

## Return value

Returns `void` on success.

## Errors

An empty name or embedded NUL reports `errc::invalid_argument`. Unknown names can
fail. Platforms without console personalities report `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.set_personality("OD_ONEROW");
```

## See also

[`door_builder::enable_personalities`](door_builder-enable_personalities.md),
[`door_builder::add_personality`](door_builder-add_personality.md),
[`door::set_status_line`](door-set_status_line.md),
[`od_set_personality`](../api/od_set_personality.md),
[C++ exceptions](index.md#errors)
