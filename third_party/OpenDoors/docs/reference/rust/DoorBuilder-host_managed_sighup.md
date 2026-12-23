# `DoorBuilder::host_managed_sighup` (Rust)

Leave Unix hangup signals to the host.

## Synopsis

```rust
pub fn host_managed_sighup(self, enabled: bool) -> Self
```

## Description

Available on Unix. Pass `true` before initialization to keep OpenDoors from
blocking, checking or consuming `SIGHUP`. Arrange delivery in the host and
forward each hangup with [`Door::notify_hangup`](Door-notify_hangup.md).
An end of stream still indicates carrier loss. The default is `false`.

## Return value

The updated builder.

## Errors

No validation errors.

## Example

After arranging signal delivery, configure the builder.

```rust
let builder = opendoors::Door::builder().host_managed_sighup(true);
```

## See also

[`DoorBuilder::init`](DoorBuilder-init.md),
[`od_notify_hangup()`](../api/od_notify_hangup.md)
