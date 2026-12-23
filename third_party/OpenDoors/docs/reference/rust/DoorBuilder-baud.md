# `DoorBuilder::baud` (Rust)

Supply the computer-to-modem line rate.

## Synopsis

```rust
pub fn baud(self, rate: u32) -> Self
```

## Description

Zero leaves the rate to the launcher. V6 reserves one for streams without a serial rate. Larger rates can override the drop file’s speed for a remote session. Explicit local mode controls its own rate.

## Return value

The updated builder. This consumes the previous value.

## Errors

The setter cannot fail. The setting takes effect during [initialization](DoorBuilder-init.md).

## Example

```rust
let config = Door::builder().baud(57600);
```

## See also

[`DoorBuilder::connect_speed`](DoorBuilder-connect_speed.md),
[`Door::line_settings`](Door-line_settings.md)
