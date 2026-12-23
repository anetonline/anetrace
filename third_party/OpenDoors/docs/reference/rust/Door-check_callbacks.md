# `Door::check_callbacks` (Rust)

Take the first pending callback failure.

## Synopsis

```rust
pub fn check_callbacks(&mut self) -> Result<()>
```

## Description

Call after an operation that might dispatch callbacks. Checking clears the pending error and works even after automatic shutdown. A callback failure leaves the native operation's result intact. Initialization and explicit shutdown also check for errors.

## Errors

A caught panic gives `Error::CallbackPanicked`. A build using `panic=abort` still aborts.

## Example

```rust
door.poll()?;
door.check_callbacks()?;
```

## See also

[`DoorBuilder::hooks`](DoorBuilder-hooks.md),
[`Door::finish`](Door-finish.md)
