# `Door::read_event_timeout` (Rust)

Wait up to a relative timeout for a complete event.

## Synopsis

```rust
pub fn read_event_timeout(&mut self, timeout: Duration) -> Result<Option<InputEvent>>
```

Related type · [`InputEvent`](types.md#inputevent)

## Description

Pass a `std::time::Duration`. Finite waits round up to whole milliseconds. The maximum
is 4,294,967,294 ms. A positive wait uses one deadline across input and escape
translation. A partial remote UTF-8 sequence survives a timeout or an intervening
local event. Resume decoded reads to finish it. Clearing input discards it. Use
[`read_event_until`](Door-read_event_until.md) to share one deadline across a frame. A zero
timeout checks the queue without an initial wait. V6 can still wait up to 250 ms
between bytes of an escape sequence during a poll. Use a positive remaining time for a
bounded animation frame.

## Return value

`Ok(Some(event))` on success or `Ok(None)` when no complete event arrives.

## Errors

An invalid wait reports `Error::InvalidParameter`. Expiry is a normal result.
Malformed remote UTF-8 reports `Error::Encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `Error::Disconnected` or `Error::SessionEnded`
if the kernel has already shut down.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

if let Some(ev) = door.read_event_timeout(Duration::from_millis(50))? {
    if ev.key == Key::Up { door.println("Up")?; }
}
```

## See also

[`Door::read_event`](Door-read_event.md),
[`Door::poll_event`](Door-poll_event.md),
[`Door::key_pending`](Door-key_pending.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Rust errors](index.md#errors)
