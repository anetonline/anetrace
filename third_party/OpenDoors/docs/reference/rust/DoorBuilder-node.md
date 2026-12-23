# `DoorBuilder::node` (Rust)

Supply the default BBS node number.

## Synopsis

```rust
pub fn node(self, node: u16) -> Self
```

## Description

Use 1 through 65535. Leave the option unset for native discovery. Launcher data may
override the default. Read the system snapshot after startup for the actual node
before selecting per-node files.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

Opening the door reports `Error::InvalidParameter` for an invalid value. Correct the
setting before native startup.

## Example

```rust
let cfg = Door::builder().node(3);
```

## See also

[`Door::system`](Door-system.md),
[`DoorBuilder::registry`](DoorBuilder-registry.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
