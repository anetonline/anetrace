# `DoorBuilder::telnet_binary_fallback` (Rust)

Describe BINARY directions inherited from the BBS.

## Synopsis

```rust
pub fn telnet_binary_fallback(self, mode: TelnetBinary) -> Self
```

Related type · [`TelnetBinary`](types.md#telnetbinary)

## Description

`TelnetBinary` has `None`, `Receive`, `Transmit` and `Both`. Receive means bytes
arriving at the door. Transmit means bytes sent to the peer. This overrides
`OPENDOORS_TELNET_BINARY` without changing the environment or starting negotiation. A
peer STATUS report can supersede the setting during input.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

Invalid mode strings fail during argument parsing. Failure to install a typed fallback
at startup reports `Error::Initialization`.

## Example

```rust
let cfg = Door::builder().telnet_binary_fallback(TelnetBinary::Both);
```

## See also

[`Door::telnet_binary`](Door-telnet_binary.md),
[`Door::write_raw`](Door-write_raw.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[`od_set_telnet_binary_fallback`](../api/od_set_telnet_binary_fallback.md),
[Rust errors](index.md#errors)
