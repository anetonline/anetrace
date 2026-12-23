# `Door::read_byte_timeout` (Rust)

Read one remote byte with an explicit time limit.

## Synopsis

```rust
pub fn read_byte_timeout(&mut self, timeout: Duration) -> Result<Option<u8>>
```

## Description

This is the single-byte form of `read_raw`. The byte has passed through transport
framing but has not been decoded into a character. A zero duration polls once. Finite
waits round up to whole milliseconds. The maximum is 4,294,967,294 ms. A saved UTF-8
prefix is returned first. A pending operator key or replay yields `Error::Unsupported`.

## Return value

`Ok(Some(byte))` when received, including `Ok(Some(0))` for NUL. Expiry maps to
`Ok(None)`.

## Errors

Only a timeout becomes `None`. Local sessions and pending operator keys can give
`Error::Unsupported`. Disconnect and shutdown propagate.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

let next = door.read_byte_timeout(Duration::from_millis(100))?;
match next {
    Some(0) => door.reset_inactivity()?,
    Some(_) => {},
    None => door.poll()?,
}
```

## See also

[`Door::read_raw`](Door-read_raw.md),
[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`Door::clear_input`](Door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
