# `Inactivity::new` (Rust)

Construct an inactivity policy.

## Synopsis

```rust
pub const fn new(timeout: Duration, warning: Duration) -> Self
```

Related type · [`Inactivity`](types.md#inactivity)

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Supply the timeout first. `Inactivity::DISABLED` is
the two-zero policy.

## Return value

An `Inactivity` value suitable for the builder or a live update.

## Errors

Construction is infallible. Validation occurs at initialization or in
`set_inactivity`. Invalid values produce `Error::InvalidParameter`.

## Example

With an active `&mut Door`, apply the policy immediately.

```rust
use std::time::Duration;

door.set_inactivity(Inactivity::new(Duration::from_secs(300), Duration::from_secs(30)))?;
```

## See also

[`DoorBuilder::inactivity`](DoorBuilder-inactivity.md),
[`Door::set_inactivity`](Door-set_inactivity.md),
[Rust errors](index.md#errors)
