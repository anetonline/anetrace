# `Door::set_exit_policy` (Rust)

Choose how subsequent automatic exits are handled.

## Synopsis

```rust
pub fn set_exit_policy(&mut self, policy: ExitPolicy) -> Result<()>
```

Related type · [`ExitPolicy`](types.md#exitpolicy)

## Description

`ExitPolicy::default()` returns control to Rust on automatic shutdown and uses V6 defaults with fatal startup code 1. `levels: Some(ExitLevels { .. })` selects codes for fatal errors, lost carrier, hangup, expired time, inactivity, return to BBS and normal shutdown. Some fatal startup paths always exit. `terminate_on_automatic_exit` permits process termination inside a native call, which skips Rust destructors. Explicit shutdown and drop always return to Rust.

## Errors

An ended session reports `Error::SessionEnded`.

## Example

```rust
door.set_exit_policy(opendoors::ExitPolicy::default())?;
```

## See also

[`Door::exit_policy`](Door-exit_policy.md),
[`Door::exit_process`](Door-exit_process.md)
