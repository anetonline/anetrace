# `Door::shutdown` (Rust)

Close the session with an explicit status and hangup choice.

## Synopsis

```rust
pub fn shutdown(self, shutdown: Shutdown) -> Result<()>
```

Related type · [`Shutdown`](types.md#shutdown)

## Description

The signed code is passed to V6 for shutdown and normal-exit logging. This consumes the door and returns to Rust. The default value keeps the caller connected and uses zero. `hangup: true` requests disconnection.

## Errors

Cleanup failures include drop-file and log errors. A previously completed shutdown requires no second cleanup.

## Example

```rust
let door = opendoors::Door::builder().local().silent().init()?;
door.shutdown(opendoors::Shutdown { code: 40, hangup: false })?;
```

## See also

[`Door::finish`](Door-finish.md),
[`Door::hangup`](Door-hangup.md),
[`Door::exit_process`](Door-exit_process.md)
