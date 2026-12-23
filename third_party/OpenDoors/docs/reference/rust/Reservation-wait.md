# `Reservation::wait` (Rust)

Wait until the named reservation is acquired.

## Synopsis

```rust
pub fn wait(&mut self) -> Result<()>
```

Related type · [`Reservation`](types.md#reservation)

## Description

The native kernel continues cooperative processing. On success the ticket remains acquired until explicit release or drop. Avoid prompts while holding it.

## Errors

A registry failure detaches synchronization and returns an error. Native shutdown can return `Error::SessionEnded`.

## Example

`door` is a `&mut Door` with a configured registry.

```rust
let mut ticket = door.request_reservation("Scores")?;
ticket.wait()?;
```

## See also

[`Door::request_reservation`](Door-request_reservation.md),
[`Reservation::end`](Reservation-end.md),
[`od_reserve_wait`](../api/od_reserve_wait.md)
