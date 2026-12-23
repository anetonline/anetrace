# `DoorBuilder::inactivity_timeout` (Rust)

Choose an idle limit with an automatic warning.

## Synopsis

```rust
pub fn inactivity_timeout(self, limit: Duration) -> Self
```

## Description

For a limit above ten seconds the warning is ten seconds before expiry. At ten seconds
or less there is no warning. Zero disables the idle timer. This replaces both values
of any previous policy. Supply whole seconds through 32767.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

Opening the door reports `Error::InvalidParameter` for an invalid value. Correct the
setting before native startup.

## Example

```rust
use std::time::Duration;

let cfg = Door::builder().inactivity_timeout(Duration::from_secs(120));
```

## See also

[`DoorBuilder::inactivity`](DoorBuilder-inactivity.md),
[`Door::inactivity`](Door-inactivity.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
