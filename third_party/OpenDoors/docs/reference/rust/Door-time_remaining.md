# `Door::time_remaining` (Rust)

Read the live session balance in whole minutes.

## Synopsis

```rust
pub fn time_remaining(&mut self) -> Result<TimeRemaining>
```

Related type · [`TimeRemaining`](types.md#timeremaining)

## Description

The cooperative kernel updates the native counter. Poll first after lengthy
computation. A counter saturated at 32767 cannot distinguish unlimited time from a
distant deadline. A smaller balance is finite. Negative native values read as zero.

## Return value

`Ok(TimeRemaining::Finite(duration))` or `Ok(TimeRemaining::AtMaximum)`.

## Errors

Borrow the active door on the opening thread. It cannot cross threads. An operation
that triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

if let TimeRemaining::Finite(left) = door.time_remaining()? {
    if left < Duration::from_secs(120) { door.println("Finish this round")?; }
}
```

## See also

[`Door::poll`](Door-poll.md),
[`Door::inactivity`](Door-inactivity.md),
[`Door::set_time_remaining`](Door-set_time_remaining.md),
[`od_kernel`](../api/od_kernel.md),
[Rust errors](index.md#errors)
