# `Door::write_encoded` (Rust)

Display a counted buffer of CP437 bytes.

## Synopsis

```rust
pub fn write_encoded(&mut self, bytes: &[u8], to: Destination) -> Result<()>
```

Related type · [`Destination`](types.md#destination)

## Description

Choose `Destination::Both` to update the screen model and send to the caller, or
`Destination::Remote` to suppress the local echo and screen update. The buffer can
contain NUL. Ordinary controls affect the display but the model does not interpret
ANSI sequences on this path. Use the emulation method for terminal commands.

Outgoing UTF-8 conversion and Telnet framing still apply. Success gives neither a
delivery acknowledgment nor a resume offset. Use raw I/O for byte protocols.

## Return value

Returns `Ok(())` on success.

## Errors

`Destination::Local` reports `Error::Unsupported`. A remote-only write in a local
session reports `Error::Unsupported`. A count exceeding the native signed integer
range reports `Error::InvalidParameter`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.write_encoded(b"A\0B", Destination::Both)?;
```

## See also

[`Door::write_emulated`](Door-write_emulated.md),
[`Door::write_raw`](Door-write_raw.md),
[`Door::print`](Door-print.md),
[`od_disp`](../api/od_disp.md),
[Rust errors](index.md#errors)
