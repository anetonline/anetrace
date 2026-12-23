# `Door::communications` (Rust)

Inspect the active transport.

## Synopsis

```rust
pub fn communications(&mut self) -> Result<Communications>
```

Related type · [`Communications`](types.md#communications)

## Description

`Communications` includes the selected `CommMethod`, serial configuration, socket request, nonzero handle identifier and DTR command. The number is diagnostic and may be stale after a hangup. A zero descriptor supplied by a launcher is reported as `None`. Serial settings can be present even when the driver ignores them.

## Errors

Returns `Error::SessionEnded` after shutdown.

## Example

```rust
let settings = door.communications()?;
if settings.method == CommMethod::Socket {
    door.println("Connected by socket")?;
}
```

## See also

[`Door::line_settings`](Door-line_settings.md),
[`DoorBuilder::serial`](DoorBuilder-serial.md),
[`DoorBuilder::socket`](DoorBuilder-socket.md)
