# `reservation::wait_until` (C++20)

Try to acquire a ticket before a session deadline.

## Synopsis

```cpp
bool wait_until(std::chrono::milliseconds deadline);
```

## Description

Compute the absolute deadline with `door::elapsed`. Reuse it to share one budget
across several operations. Once the deadline is reached, a pending ticket
returns `false` without another registry scan. A ticket already acquired
returns `true`. Use `wait_for(0ms)` to try once without waiting.
Filesystem calls already in progress can outlast the deadline.

## Return value

`true` on acquisition or `false` while still pending. A timeout preserves the queue
position. Retry on the same guard or release it to cancel.

## Errors

A negative deadline or one whose seconds exceed the native [`DWORD`](../types.md#dword) range reports
`errc::invalid_argument`. Waiting after release reports `errc::invalid_argument`. A
registry I/O failure throws and detaches the ticket.

## Example

Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto end = d.elapsed() + 2s;
auto ticket = d.request_reservation("Scores");
if (ticket.wait_until(end)) {
    // Access the file only inside this branch.
}
```

## See also

[`door::elapsed`](door-elapsed.md),
[`reservation::wait_for`](reservation-wait_for.md),
[`reservation::release`](reservation-release.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[C++ exceptions](index.md#errors)
