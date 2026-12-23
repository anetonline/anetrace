# `door::sleep` (C++20)

Pause while continuing to service the session.

## Synopsis

```cpp
void sleep(duration delay);
```

## Description

Pass a nonnegative `opendoors::duration` (a floating-point millisecond duration) or a
convertible chrono value. Finite waits round up to whole milliseconds. The maximum is
4,294,967,294 ms. A zero delay still services the kernel. Longer sleeps are broken
into short waits with periodic polling. Pending operator activity and scheduling can
extend elapsed wall time. This operation does not consume a key or reset the caller’s
idle timer.

## Return value

Returns `void` on success.

## Errors

Invalid or excessive delays report `errc::invalid_argument`. Nonfinite values are
invalid. An operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`. Time literals use `std::chrono_literals`.

```cpp
door.println("Get ready");
door.sleep(500ms);
door.println("Go!");
```

## See also

[`door::poll`](door-poll.md),
[`door::read_event_for`](door-read_event_for.md),
[`od_sleep`](../api/od_sleep.md),
[`od_kernel`](../api/od_kernel.md),
[C++ exceptions](index.md#errors)
