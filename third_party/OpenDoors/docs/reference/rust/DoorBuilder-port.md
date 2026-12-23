# `DoorBuilder::port` (Rust)

Select a serial port explicitly.

## Synopsis

```rust
pub fn port(self, port: u8) -> Self
```

## Description

The range is zero through 255. Zero selects COM1 and overrides a port in a launch record. A port selection alone does not open a serial connection.

## Return value

The updated builder. This consumes the previous value.

## Errors

The setter cannot fail. The setting takes effect during [initialization](DoorBuilder-init.md).

## Example

```rust
let config = Door::builder().port(0);
```

## See also

[`Door::line_settings`](Door-line_settings.md),
[`DoorBuilder::baud`](DoorBuilder-baud.md)
