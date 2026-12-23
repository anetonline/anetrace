# `reservation::wait_for` (C++20)

Try to acquire an existing ticket within a relative timeout.

## Synopsis

```cpp
bool wait_for(duration timeout);
```

## Description

Pass zero to poll once. Finite waits round up to whole milliseconds and must fall
between zero and 4,294,967,294 ms. The timeout limits ticket waiting. It cannot
interrupt blocking filesystem calls. The convenience method `door::reserve` cancels
its ticket on timeout.

## Return value

`true` on acquisition or `false` while still pending. A timeout preserves the queue
position. Retry on the same guard or release it to cancel.

## Errors

An invalid duration reports `errc::invalid_argument`. Waiting after release reports
`errc::invalid_argument`. A registry I/O failure throws and detaches the ticket.

## Example

Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto ticket = d.request_reservation("Scores");
if (!ticket.wait_for(0ms))
    ticket.wait();
// The ticket is now held.
```

## See also

[`door::request_reservation`](door-request_reservation.md),
[`reservation::wait`](reservation-wait.md),
[`reservation::wait_until`](reservation-wait_until.md),
[`door::reserve`](door-reserve.md),
[`od_reserve_wait`](../api/od_reserve_wait.md),
[C++ exceptions](index.md#errors)
