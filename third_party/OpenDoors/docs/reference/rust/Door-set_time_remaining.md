# `Door::set_time_remaining` (Rust)

Replace the live minute counter.

## Synopsis

```rust
pub fn set_time_remaining(&mut self, remaining: Duration) -> Result<()>
```

## Description

Use whole minutes from zero through 32766, leaving room for any startup deduction. If
the launcher granted 90 minutes and the door withheld 30, a balance of 5 can be
written back as 35 to an eligible legacy record. DOOR32.SYS and BBSDEV.DRP stay
unchanged. A live zero balance means no time left. A zero startup cap removes the cap.
This replaces the current balance rather than adding a duration. Check the current
value first if enforcing a smaller limit.

## Return value

Returns `Ok(())` on success.

## Errors

An invalid balance reports `Error::InvalidParameter`. An operation that triggers
native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

door.set_time_remaining(Duration::from_secs(5 * 60))?;
```

## See also

[`Door::time_remaining`](Door-time_remaining.md),
[`Door::reset_inactivity`](Door-reset_inactivity.md),
[`od_exit`](../api/od_exit.md),
[Rust errors](index.md#errors)
