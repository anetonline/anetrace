# `Reservation::wait_until` (Rust)

Wait until a fixed session deadline.

## Synopsis

```rust
pub fn wait_until(&mut self, deadline: Duration) -> Result<ReservationStatus>
```

Related types · [`Reservation`](types.md#reservation) · [`ReservationStatus`](types.md#reservationstatus)

## Description

Use the same time base as [`Door::elapsed`](Door-elapsed.md). A new ticket with an expired deadline remains `ReservationStatus::Pending` without scanning. An already granted ticket stays `ReservationStatus::Acquired`. The deadline rounds up to milliseconds and must fit 32-bit seconds plus 0–999 milliseconds.

## Errors

An out-of-range interval or deadline returns `Error::InvalidParameter` before waiting. A registry failure detaches synchronization and returns an error. Native shutdown can return `Error::SessionEnded`.

## Example

`door` is a `&mut Door` with a configured registry.

```rust
use std::time::Duration;

let mut ticket = door.request_reservation("Scores")?;
let end = ticket.door().elapsed()? + Duration::from_secs(1);
let state = ticket.wait_until(end)?;
```

## See also

[`Door::request_reservation`](Door-request_reservation.md),
[`Reservation::poll`](Reservation-poll.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md)
