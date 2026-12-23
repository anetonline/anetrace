# `Door::set_carrier_detection` (Rust)

Choose whether OpenDoors handles carrier loss automatically.

## Synopsis

```rust
pub fn set_carrier_detection(&mut self, enabled: bool) -> Result<()>
```

## Description

Pass false before deliberately disconnecting a caller if the door needs to continue running. Check carrier with `connection()` and restore the prior policy when appropriate. The setting preserves other disable flags.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_carrier_detection(false)?;
let connection = door.connection()?;
```

## See also

[`Door::connection`](Door-connection.md),
[`Door::set_dtr`](Door-set_dtr.md),
[`Door::line_settings`](Door-line_settings.md),
[`od_carrier`](../api/od_carrier.md),
[Rust errors](index.md#errors)
