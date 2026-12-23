# `Reservation::wait_timeout` (Rust)

Wait for a relative interval without cancelling the ticket.

## Synopsis

```rust
pub fn wait_timeout(&mut self, duration: Duration) -> Result<ReservationStatus>
```

Related types · [`Reservation`](types.md#reservation) · [`ReservationStatus`](types.md#reservationstatus)

## Description

Zero polls once. Positive intervals round up to milliseconds and must fit below `u32::MAX` milliseconds. A timeout returns `ReservationStatus::Pending`. `ReservationStatus::Acquired` permits protected file access.

## Errors

An out-of-range interval or deadline returns `Error::InvalidParameter` before waiting. A registry failure detaches synchronization and returns an error. Native shutdown can return `Error::SessionEnded`.

## Example

`door` is a `&mut Door` with a configured registry.

```rust
use std::time::Duration;

let mut ticket = door.request_reservation("Scores")?;
let state = ticket.wait_timeout(Duration::from_millis(20))?;
```

## See also

[`Door::request_reservation`](Door-request_reservation.md),
[`Reservation::wait_until`](Reservation-wait_until.md),
[`od_reserve_wait`](../api/od_reserve_wait.md)
