# `Door::request_reservation` (Rust)

Queue a reservation and borrow the door until the ticket is released.

## Synopsis

```rust
pub fn request_reservation(&mut self, name: &str) -> Result<Reservation<'_>>
```

Related type · [`Reservation`](types.md#reservation)

## Description

Set a common registry path with [`DoorBuilder::registry`](DoorBuilder-registry.md). All nodes using this name must wait for acquisition before accessing the shared file. [Poll](Reservation-poll.md), [wait](Reservation-wait.md), or set a [timeout](Reservation-wait_timeout.md) or [deadline](Reservation-wait_until.md). A pending ticket keeps its place. Use [`door()`](Reservation-door.md) for session work and [`end()`](Reservation-end.md) to report cancellation or release errors. Dropping the guard attempts cleanup.

## Errors

Names require 1–31 printable ASCII bytes. An empty, invalid or duplicate outstanding request, missing registry or synchronization failure returns an error.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let mut ticket = door.request_reservation("Scores")?;
ticket.wait()?;
let scores = std::fs::read("scores.dat")?;
ticket.end()?;
```

## See also

[`Door::with_reservation`](Door-with_reservation.md),
[`Door::elapsed`](Door-elapsed.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[Rust errors](index.md#errors)
