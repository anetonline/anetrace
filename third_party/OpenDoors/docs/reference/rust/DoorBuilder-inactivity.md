# `DoorBuilder::inactivity` (Rust)

Set the idle timeout and advance warning used at startup.

## Synopsis

```rust
pub fn inactivity(self, policy: Inactivity) -> Self
```

Related type · [`Inactivity`](types.md#inactivity)

## Description

The warning is time before expiry. Both values must be whole seconds from 0 through
32767 with warning at most timeout. Set both to zero to disable idle checks. Omitting
this setting keeps native defaults. The policy is validated before startup and applied
to the initialized session.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

Opening the door reports `Error::InvalidParameter` for an invalid value. Correct the
setting before native startup.

## Example

```rust
use std::time::Duration;

let cfg = Door::builder().inactivity(Inactivity::new(Duration::from_secs(300), Duration::from_secs(30)));
```

## See also

[`Door::inactivity`](Door-inactivity.md),
[`Door::set_inactivity`](Door-set_inactivity.md),
[`Door::reset_inactivity`](Door-reset_inactivity.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
