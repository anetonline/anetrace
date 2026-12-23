# `Door::input_capacity` (Rust)

Inspect the configured usable event count.

## Synopsis

```rust
pub fn input_capacity(&mut self) -> Result<u16>
```

## Description

The default queue admits 255 events. Capacity is fixed at startup and does not measure the current queue length.

## Errors

An ended session reports `Error::SessionEnded`.

## Example

```rust
let capacity = door.input_capacity()?;
```

## See also

[`DoorBuilder::input_capacity`](DoorBuilder-input_capacity.md),
[`Door::key_pending`](Door-key_pending.md)
