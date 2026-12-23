# `Door::inactivity` (Rust)

Inspect the active idle policy.

## Synopsis

```rust
pub fn inactivity(&mut self) -> Result<Inactivity>
```

Related type · [`Inactivity`](types.md#inactivity)

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Read again after making changes. Modifying the
returned copy leaves the session unchanged.

## Return value

`Ok(Inactivity)` with `timeout` and `warning` as durations.

## Errors

Borrow the active door on the opening thread. It cannot cross threads. An operation
that triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

let policy = door.inactivity()?;
if policy.timeout > Duration::ZERO { door.println("Idle timer enabled")?; }
```

## See also

[`Door::reset_inactivity`](Door-reset_inactivity.md),
[`Door::time_remaining`](Door-time_remaining.md),
[`Door::set_inactivity`](Door-set_inactivity.md),
[Rust errors](index.md#errors)
