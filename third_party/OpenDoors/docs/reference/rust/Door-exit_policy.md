# `Door::exit_policy` (Rust)

Inspect automatic shutdown behavior.

## Synopsis

```rust
pub fn exit_policy(&mut self) -> Result<ExitPolicy>
```

Related type · [`ExitPolicy`](types.md#exitpolicy)

## Description

`ExitPolicy::default()` returns control to Rust on automatic shutdown and uses V6 defaults with fatal startup code 1. `levels: Some(ExitLevels { .. })` selects codes for fatal errors, lost carrier, hangup, expired time, inactivity, return to BBS and normal shutdown. Some fatal startup paths always exit. `terminate_on_automatic_exit` permits process termination inside a native call, which skips Rust destructors.

## Errors

An ended session reports `Error::SessionEnded`.

## Example

```rust
let policy = door.exit_policy()?;
```

## See also

[`Door::set_exit_policy`](Door-set_exit_policy.md),
[`DoorBuilder::exit_policy`](DoorBuilder-exit_policy.md)
