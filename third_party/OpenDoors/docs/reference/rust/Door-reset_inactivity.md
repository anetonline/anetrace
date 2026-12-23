# `Door::reset_inactivity` (Rust)

Start a new idle interval and rearm the warning.

## Synopsis

```rust
pub fn reset_inactivity(&mut self) -> Result<()>
```

## Description

Use this after meaningful protocol progress. The current time becomes the last
activity time. The configured policy, session minutes, queued keys and current I/O
deadlines are unchanged. Resetting the timer does not enable disabled checks or
reverse a shutdown already in progress.

## Return value

Returns `Ok(())` on success.

## Errors

An unavailable native input queue can report `Error::Native`. An operation that
triggers native shutdown reports `Error::SessionEnded`.

## Example

During a remote transfer with unsolicited output suppressed, allow one second
for the peer to acknowledge the block. Only an ACK (0x06) counts as progress.

```rust
use std::time::Duration;

if door.read_byte_timeout(Duration::from_secs(1))? == Some(0x06) {
    door.reset_inactivity()?;
}
```

## See also

[`Door::inactivity`](Door-inactivity.md),
[`Door::read_raw`](Door-read_raw.md),
[`Door::poll`](Door-poll.md),
[`od_reset_inactivity`](../api/od_reset_inactivity.md),
[Rust errors](index.md#errors)
