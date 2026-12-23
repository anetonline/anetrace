# `door::elapsed` (C++20)

Read the session clock used for absolute deadlines.

## Synopsis

```cpp
std::chrono::milliseconds elapsed() const;
```

## Description

Add a duration to this value to set one deadline for several operations. Reuse that
deadline across retries so that each call consumes only the remaining budget.

## Return value

Elapsed `std::chrono::milliseconds` since native startup, independent of the
caller’s remaining time. The clock follows wall time. A backward clock adjustment
cannot reduce the elapsed value already reported.

## Errors

A native time query can fail. Using the door after shutdown
reports `errc::session_ended`.

## Example

Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto end = d.elapsed() + 2s;
auto input = d.read_event_until(end);
```

## See also

[`door::read_event_until`](door-read_event_until.md),
[`door::read_byte_event_until`](door-read_byte_event_until.md),
[`reservation::wait_until`](reservation-wait_until.md),
[`door::time_remaining`](door-time_remaining.md),
[`od_get_time`](../api/od_get_time.md),
[C++ exceptions](index.md#errors)
