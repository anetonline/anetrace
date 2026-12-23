# `Reservation::end` (Rust)

Cancel a pending request or release an acquired reservation.

## Synopsis

```rust
pub fn end(self) -> Result<()>
```

Related type · [`Reservation`](types.md#reservation)

## Description

This consumes the guard. Drop also attempts cleanup but cannot return a release error. Flush and close protected files before ending an acquired ticket.

## Errors

A failed native release returns an error. A previous wait failure that detached the registry leaves no ticket to release.

## Example

`door` is a `&mut Door` with a configured registry.

```rust
let ticket = door.request_reservation("Scores")?;
ticket.end()?;
```

## See also

[`Door::request_reservation`](Door-request_reservation.md),
[`Reservation::wait`](Reservation-wait.md),
[`od_reserve_end`](../api/od_reserve_end.md)
