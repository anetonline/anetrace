# `Door::set_inactivity` (Rust)

Replace both idle timers for the active caller.

## Synopsis

```rust
pub fn set_inactivity(&mut self, policy: Inactivity) -> Result<()>
```

Related type · [`Inactivity`](types.md#inactivity)

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Use the separate reset operation to record current
activity. Use `Inactivity::DISABLED` to turn off both timers.

## Return value

Returns `Ok(())` on success.

## Errors

An invalid policy reports `Error::InvalidParameter`. An operation that triggers native
shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

door.set_inactivity(Inactivity::new(Duration::from_secs(300), Duration::from_secs(30)))?;
```

## See also

[`Door::inactivity`](Door-inactivity.md),
[`Door::reset_inactivity`](Door-reset_inactivity.md),
[`Door::drain_notifications`](Door-drain_notifications.md),
[Rust errors](index.md#errors)
