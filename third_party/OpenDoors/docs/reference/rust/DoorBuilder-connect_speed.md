# `DoorBuilder::connect_speed` (Rust)

Supply the initial peer rate.

## Synopsis

```rust
pub fn connect_speed(self, rate: u32) -> Self
```

## Description

The rate can differ from the locked serial rate. V6 uses it for status displays and modem-speed simulation. Some drop files replace the supplied value. If the result is zero V6 copies the line rate.

## Return value

The updated builder. This consumes the previous value.

## Errors

The setter cannot fail. The setting takes effect during [initialization](DoorBuilder-init.md).

## Example

```rust
let config = Door::builder().connect_speed(14400);
```

## See also

[`DoorBuilder::baud`](DoorBuilder-baud.md),
[`Door::line_settings`](Door-line_settings.md)
