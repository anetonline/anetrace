# `Door::sleep` (Rust)

Pause while continuing to service the session.

## Synopsis

```rust
pub fn sleep(&mut self, duration: Duration) -> Result<()>
```

## Description

Pass a `std::time::Duration`. Finite waits round up to whole milliseconds. The maximum
is 4,294,967,294 ms. A zero delay still services the kernel. Longer sleeps are broken
into short waits with periodic polling. Pending operator activity and scheduling can
extend elapsed wall time. This operation does not consume a key or reset the caller’s
idle timer.

## Return value

Returns `Ok(())` on success.

## Errors

Invalid or excessive delays report `Error::InvalidParameter`. An operation that
triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

door.println("Get ready")?;
door.sleep(Duration::from_millis(500))?;
door.println("Go!")?;
```

## See also

[`Door::poll`](Door-poll.md),
[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`od_sleep`](../api/od_sleep.md),
[`od_kernel`](../api/od_kernel.md),
[Rust errors](index.md#errors)
