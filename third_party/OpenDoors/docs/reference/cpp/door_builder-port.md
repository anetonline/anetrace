# `door_builder::port` (C++20)

Force the native serial port by zero-based index.

## Synopsis

```cpp
door_builder& port(int index);
```

## Description

Pass 0 for the first port, 1 for the second, and so on. The builder schedules
[`od_set_port`](../api/od_set_port.md) before initialization. The choice overrides a launcher port even
for index zero. A direct assignment of zero to `fields::port` leaves V6 unable to
distinguish an explicit choice of COM1 from the default.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

Values outside 0 through 255 report `errc::invalid_argument`. Native selection can
fail at startup.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().port(1);
```

## See also

[`door_builder::eight_bit`](door_builder-eight_bit.md),
[`door::set_dtr`](door-set_dtr.md),
[`od_set_port`](../api/od_set_port.md),
[C++ exceptions](index.md#errors)
