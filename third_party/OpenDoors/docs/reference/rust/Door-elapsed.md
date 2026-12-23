# `Door::elapsed` (Rust)

Read wall time since the start of session initialization.

## Synopsis

```rust
pub fn elapsed(&mut self) -> Result<Duration>
```

## Description

The value has millisecond precision. Forward clock jumps affect it immediately. V6 clamps backward jumps to the last value returned. Use this clock for absolute input deadlines.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

let deadline = door.elapsed()? + Duration::from_millis(100);
let event = door.read_event_until(deadline)?;
```

## See also

[`Door::read_event_until`](Door-read_event_until.md),
[`Door::sleep`](Door-sleep.md),
[`od_get_time`](../api/od_get_time.md),
[Rust errors](index.md#errors)
