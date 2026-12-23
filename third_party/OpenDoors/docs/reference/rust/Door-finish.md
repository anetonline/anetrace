# `Door::finish` (Rust)

End the session and return the connected caller to the BBS.

## Synopsis

```rust
pub fn finish(mut self) -> Result<()>
```

## Description

Use checked shutdown to observe errors writing back eligible legacy caller records.
DOOR32.SYS and BBSDEV.DRP remain unchanged. Native shutdown is permanent even when it
reports an error. This consumes the door. Drain pending notifications first. The
destructor performs best-effort cleanup only when necessary.

## Return value

Returns `Ok(())` on success.

## Errors

A shutdown already initiated by the kernel needs no second native call. A native
shutdown diagnostic becomes `Error::Native`.

## Example

Use an owned `Door` from `init`.

```rust
let mut d = Door::builder().local().silent().init()?;
d.println("Goodbye")?;
d.finish()?;
```

## See also

[`Door::hangup`](Door-hangup.md),
[`DoorBuilder::run`](DoorBuilder-run.md),
[`od_exit`](../api/od_exit.md),
[Rust errors](index.md#errors)
