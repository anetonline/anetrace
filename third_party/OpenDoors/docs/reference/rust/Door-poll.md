# `Door::poll` (Rust)

Service the cooperative kernel during application work.

## Synopsis

```rust
pub fn poll(&mut self) -> Result<()>
```

## Description

Call periodically when calculations or other work keep the door away from normal input
and output for about a second. The kernel processes carrier checks, elapsed time, idle
warnings and pending operator commands. It may collect input without returning a key.
For keyboard polling use the event reader. Borrow the active door on the opening
thread. It cannot cross threads.

## Return value

Returns `Ok(())` on success.

## Errors

Carrier loss, a time limit or an operator action can end the session during the call.
Stop normal work on `Error::SessionEnded`. A generic shutdown does not identify the
cause.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
for _ in 0..10 {
    door.poll()?;
    // Process one bounded batch of records.
}
```

## See also

[`Door::sleep`](Door-sleep.md),
[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`Door::drain_notifications`](Door-drain_notifications.md),
[`od_kernel`](../api/od_kernel.md),
[Rust errors](index.md#errors)
