# `DoorBuilder::exit_policy` (Rust)

Choose automatic exit behavior before initialization.

## Synopsis

```rust
pub fn exit_policy(self, policy: ExitPolicy) -> Self
```

Related type · [`ExitPolicy`](types.md#exitpolicy)

## Description

`ExitPolicy::default()` returns control to Rust on automatic shutdown and uses V6 defaults with fatal startup code 1. `levels: Some(ExitLevels { .. })` selects codes for fatal errors, lost carrier, hangup, expired time, inactivity, return to BBS and normal shutdown. Some fatal startup paths always exit. `terminate_on_automatic_exit` permits process termination inside a native call, which skips Rust destructors.

## Errors

This builder method is infallible. Initialization validates the settings before claiming the session.

## Example

```rust
let policy = opendoors::ExitPolicy::default();
let builder = opendoors::Door::builder().exit_policy(policy);
```

## See also

[`Door::set_exit_policy`](Door-set_exit_policy.md),
[`Door::exit_policy`](Door-exit_policy.md),
[`Door::shutdown`](Door-shutdown.md)
