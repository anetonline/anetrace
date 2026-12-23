# `Door::with_reservation` (Rust)

Acquire a named reservation for a short shared-file operation.

## Synopsis

```rust
pub fn with_reservation<T>(
    &mut self,
    name: &str,
    timeout: Duration,
    work: impl FnOnce() -> Result<T>,
) -> Result<T>
```

## Description

Configure `DoorBuilder::registry` with the same path for every cooperating node. Use
1–31 printable ASCII bytes for the case-sensitive name. Distinct resources may proceed
independently. V6 allows one outstanding request per session. Local sessions share one
identity. See [multi-node operation](../../guides/multinode.md#named-reservations).

The closure receives no door borrow. Finish protected work inside it. Unwinding
attempts release. A zero duration tries once. Finite waits round up to whole
milliseconds. The maximum is 4,294,967,294 ms. The timeout bounds ticket waiting. It
cannot interrupt a blocking filesystem call and does not bound work after acquisition.
Prompt before requesting the ticket. Flush and close files before release.

## Return value

`Ok(value)` from the closure after successful release.

## Errors

An invalid name reports `Error::InvalidParameter`. An expired wait reports
`Error::Timeout` and triggers cancellation. An unconfigured registry, a second ticket
or a synchronization error can prevent acquisition. `Error::Cleanup` preserves both a
work error and a release error.

## Example

Read a score file with a two-second acquisition budget and a configured registry.

```rust
use std::time::Duration;

let scores = door.with_reservation("Scores", Duration::from_secs(2), || {
    Ok(std::fs::read("scores.txt")?)
})?;
door.println(format_args!("Read {} bytes", scores.len()))?;
```

## See also

[`DoorBuilder::registry`](DoorBuilder-registry.md),
[`Door::log`](Door-log.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[Rust errors](index.md#errors)
