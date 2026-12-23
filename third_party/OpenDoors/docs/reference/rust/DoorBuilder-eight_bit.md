# `DoorBuilder::eight_bit` (Rust)

Set default character framing.

## Synopsis

```rust
pub fn eight_bit(self, enabled: bool) -> Self
```

## Description

DORINFO, CHAIN.TXT and GAP-style DOOR.SYS framing fields can override the default. BBSDEV sets eight-bit mode. Inspect `terminal()?.eight_bit` after startup and use `set_eight_bit` to record later negotiation. Encoding and Telnet BINARY remain independent.

## Return value

The updated builder. This consumes the previous value.

## Errors

The setter cannot fail. The setting takes effect during [initialization](DoorBuilder-init.md).

## Example

```rust
let config = Door::builder().eight_bit(true);
```

## See also

[`Door::terminal`](Door-terminal.md),
[`Door::set_eight_bit`](Door-set_eight_bit.md),
[`DoorBuilder::encoding`](DoorBuilder-encoding.md)
