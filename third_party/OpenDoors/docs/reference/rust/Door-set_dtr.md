# `Door::set_dtr` (Rust)

Raise or lower Data Terminal Ready.

## Synopsis

```rust
pub fn set_dtr(&mut self, high: bool) -> Result<()>
```

## Description

Passing false may disconnect a modem and closes a socket. Raising DTR on a serial line permits another call if the driver supports it. A closed socket cannot be raised. Automatic carrier processing may end the door on disconnect.

## Errors

A zero-rate local session yields `Error::Unsupported`. Unsupported drivers, including stdio, and driver failures yield `Error::Native`. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
// Deliberately disconnect while keeping the door running.
door.set_carrier_detection(false)?;
door.set_dtr(false)?;
```

## See also

[`Door::set_carrier_detection`](Door-set_carrier_detection.md),
[`Door::connection`](Door-connection.md),
[`Door::hangup`](Door-hangup.md),
[`od_set_dtr`](../api/od_set_dtr.md),
[Rust errors](index.md#errors)
