# `door::time_remaining` (C++20)

Read the live session balance in whole minutes.

## Synopsis

```cpp
time_balance time_remaining() const;
```

## Description

The cooperative kernel updates the native counter. Poll first after lengthy
computation. A counter saturated at 32767 cannot distinguish unlimited time from a
distant deadline. A smaller balance is finite. Negative native values read as zero.

## Return value

A `time_balance` containing `std::chrono::minutes` or the marker `at_maximum`.

## Errors

An operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`. Time literals use `std::chrono_literals`.

```cpp
auto left = door.time_remaining();
if (auto m = std::get_if<std::chrono::minutes>(&left); m && *m < 2min)
    door.println("Finish this round");
```

## See also

[`door::poll`](door-poll.md),
[`door::inactivity`](door-inactivity.md),
[`door::set_time_remaining`](door-set_time_remaining.md),
[`od_kernel`](../api/od_kernel.md),
[C++ exceptions](index.md#errors)
