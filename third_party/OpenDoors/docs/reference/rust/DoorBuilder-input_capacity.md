# `DoorBuilder::input_capacity` (Rust)

Configure the number of input events that can be queued.

## Synopsis

```rust
pub fn input_capacity(self, capacity: u16) -> Self
```

## Description

The default is 255 usable events. V6 allocates one extra entry to distinguish full and empty. This queue combines local keys and accepted remote input.

## Errors

Initialization rejects zero and 65535.

## Example

```rust
let builder = opendoors::Door::builder().input_capacity(511);
```

## See also

[`Door::input_capacity`](Door-input_capacity.md)
