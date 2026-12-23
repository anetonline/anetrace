# `door_builder::eight_bit` (C++20)

Set the initial eight-bit character capability.

## Synopsis

```cpp
door_builder& eight_bit(bool enabled);
```

## Description

The builder requests the setting before initialization. Launcher framing data can
override it. Query the actual value after startup with `door::eight_bit`. This
setting is independent of the session text encoding.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

Setting the default is deferred. A native failure is reported during startup.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().eight_bit(true);
```

## See also

[`door::eight_bit`](door-eight_bit.md),
[`door::set_eight_bit`](door-set_eight_bit.md),
[`door_builder::text_encoding`](door_builder-text_encoding.md),
[`od_set_user_8bit`](../api/od_set_user_8bit.md),
[C++ exceptions](index.md#errors)
