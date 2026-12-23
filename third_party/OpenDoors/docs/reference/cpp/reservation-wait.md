# `reservation::wait` (C++20)

Wait until the queued reservation is acquired.

## Synopsis

```cpp
void wait();
```

## Description

Use this after `request_reservation` or after a shorter wait expires. The same
ticket stays in the queue. Waiting has no timeout. Keep the guard alive until
protected writes have been flushed and files closed.

## Return value

Returns `void` after acquisition.

## Errors

Waiting after release reports `errc::invalid_argument`. A registry I/O failure
throws and detaches the ticket.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto ticket = d.request_reservation("Scores");
ticket.wait();
// Update and close the score file here.
ticket.release();
```

## See also

[`door::request_reservation`](door-request_reservation.md),
[`reservation::wait_for`](reservation-wait_for.md),
[`reservation::release`](reservation-release.md),
[`od_reserve_wait`](../api/od_reserve_wait.md),
[C++ exceptions](index.md#errors)
