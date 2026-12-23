# `Reservation::door` (Rust)

Borrow the session between waits.

## Synopsis

```rust
pub fn door(&mut self) -> &mut Door
```

Related type · [`Reservation`](types.md#reservation)

## Description

The returned borrow ends before another operation on the guard. Only one ticket can be outstanding. Keep acquired sections short and close protected files before releasing.

## Errors

Borrowing the door cannot fail.

## Example

`door` is a `&mut Door` with a configured registry.

```rust
let mut ticket = door.request_reservation("Scores")?;
ticket.door().poll()?;
```

## See also

[`Door::request_reservation`](Door-request_reservation.md),
[`Reservation::wait_until`](Reservation-wait_until.md),
[`od_reserve_request`](../api/od_reserve_request.md)
