# `Reservation::poll` (Rust)

Check the queue once.

## Synopsis

```rust
pub fn poll(&mut self) -> Result<ReservationStatus>
```

Related types · [`Reservation`](types.md#reservation) · [`ReservationStatus`](types.md#reservationstatus)

## Description

Returns `ReservationStatus::Acquired` when access is granted. A busy registry or an earlier ticket yields `ReservationStatus::Pending`. Keep the same guard for the next wait.

## Errors

A registry failure detaches synchronization and returns an error. Native shutdown can return `Error::SessionEnded`.

## Example

`door` is a `&mut Door` with a configured registry.

```rust
let mut ticket = door.request_reservation("Scores")?;
let state = ticket.poll()?;
```

## See also

[`Door::request_reservation`](Door-request_reservation.md),
[`Reservation::wait_timeout`](Reservation-wait_timeout.md),
[`od_reserve_wait`](../api/od_reserve_wait.md)
