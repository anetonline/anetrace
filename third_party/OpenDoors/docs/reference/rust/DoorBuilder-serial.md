# `DoorBuilder::serial` (Rust)

Configure a numbered serial port.

## Synopsis

```rust
pub fn serial(mut self, options: SerialOptions) -> Self
```

Related type · [`SerialOptions`](types.md#serialoptions)

## Description

`SerialOptions` sets flow control, receive and transmit buffer sizes, and legacy address, IRQ, FIFO and FOSSIL settings. Zero selects native defaults. OpenDoors skips numbered-port setup for existing handles. UART and FOSSIL settings have no hardware effect on Unix or Windows.

## Errors

Initialization rejects IRQ values above 14 and unknown FIFO thresholds.

## Example

```rust
let builder = Door::builder().serial(SerialOptions {
    flow: FlowControl::RtsCts,
    ..Default::default()
});
```

## See also

[`DoorBuilder::port`](DoorBuilder-port.md),
[`DoorBuilder::baud`](DoorBuilder-baud.md),
[`Door::communications`](Door-communications.md)
