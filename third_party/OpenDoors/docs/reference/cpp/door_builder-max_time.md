# `door_builder::max_time` (C++20)

Cap the initial session length.

## Synopsis

```cpp
door_builder& max_time(std::chrono::minutes value);
```

## Description

Use whole minutes from 1 through 1440. Zero removes the door cap. The caller may
already have less time. With BBSDEV the earlier limit wins. For a live change after
startup use the time balance setter.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

Opening the door reports `errc::invalid_argument` for an invalid value. Correct the
setting before native startup.

## Example

Time literals use `std::chrono_literals`.

```cpp
auto cfg = opendoors::door::builder().max_time(30min);
```

## See also

[`door::time_remaining`](door-time_remaining.md),
[`door::set_time_remaining`](door-set_time_remaining.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
