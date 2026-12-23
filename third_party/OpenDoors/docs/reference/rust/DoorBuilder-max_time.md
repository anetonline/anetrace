# `DoorBuilder::max_time` (Rust)

Cap the initial session length.

## Synopsis

```rust
pub fn max_time(self, time: Duration) -> Self
```

## Description

Use whole minutes from 1 through 1440. Zero removes the door cap. The caller may
already have less time. With BBSDEV the earlier limit wins. For a live change after
startup use the time balance setter.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

Opening the door reports `Error::InvalidParameter` for an invalid value. Correct the
setting before native startup.

## Example

```rust
use std::time::Duration;

let cfg = Door::builder().max_time(Duration::from_secs(30 * 60));
```

## See also

[`Door::time_remaining`](Door-time_remaining.md),
[`Door::set_time_remaining`](Door-set_time_remaining.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
