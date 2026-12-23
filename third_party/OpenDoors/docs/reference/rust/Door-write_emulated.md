# `Door::write_emulated` (Rust)

Interpret a trusted terminal display stream.

## Synopsis

```rust
pub fn write_emulated(&mut self, bytes: &[u8], to: Destination) -> Result<()>
```

Related type · [`Destination`](types.md#destination)

## Description

Pass a NUL-free stream containing plain bytes, ANSI, AVATAR or supported BBS codes.
`Destination::Both` sends output to the caller and updates the virtual screen.
`Destination::Local` affects only the local display and leaves a remote session’s
virtual screen unchanged. Control codes can substitute caller information or pause for
input. Keep untrusted text out of the stream.

## Return value

Returns `Ok(())` on success.

## Errors

Embedded NUL or an oversized stream reports `Error::InvalidParameter`.
`Destination::Remote` reports `Error::Unsupported`. An operation that triggers native
shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.write_emulated(b"\x1b[1;36mReady\x1b[0m", Destination::Both)?;
```

## See also

[`Door::write_encoded`](Door-write_encoded.md),
[`Door::send_file`](Door-send_file.md),
[`Door::set_color`](Door-set_color.md),
[`od_disp_emu`](../api/od_disp_emu.md),
[Rust errors](index.md#errors)
