# `Door::exit_process` (Rust)

Close the session and terminate the host process.

## Synopsis

```rust
pub fn exit_process(self, shutdown: Shutdown) -> !
```

Related type · [`Shutdown`](types.md#shutdown)

## Description

This operation passes the explicit status and hangup request through returning shutdown, then calls `std::process::exit` with the same code. Unix process status retains only the low byte. Remaining Rust destructors do not run.

## Errors

The requested exit code takes precedence over cleanup errors. Use returning shutdown to inspect those errors.

## Example

```rust
fn done(door: opendoors::Door) -> ! {
    door.exit_process(opendoors::Shutdown::default())
}
```

## See also

[`Door::shutdown`](Door-shutdown.md),
[`DoorBuilder::exit_policy`](DoorBuilder-exit_policy.md)
