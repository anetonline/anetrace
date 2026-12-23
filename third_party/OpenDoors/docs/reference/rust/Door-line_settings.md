# `Door::line_settings` (Rust)

Sample the configured port, rates and carrier-loss policy.

## Synopsis

```rust
pub fn line_settings(&mut self) -> Result<LineSettings>
```

Related type · [`LineSettings`](types.md#linesettings)

## Description

`port: Option<u16>` holds the zero-based port or `None` for a negative marker. Some transports leave the default port at zero. `baud: u32` reports the line rate, with zero for local display and one possible for sockets or Unix stdio. `connect_speed: u32` reports the peer rate, defaulting to the line rate. `carrier_detection: bool` controls automatic processing of carrier loss.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let line = door.line_settings()?;
door.println(format_args!("Peer speed {}", line.connect_speed))?;
```

## See also

[`Door::connection`](Door-connection.md),
[`Door::set_carrier_detection`](Door-set_carrier_detection.md),
[`od_set_port`](../api/od_set_port.md),
[Rust errors](index.md#errors)
