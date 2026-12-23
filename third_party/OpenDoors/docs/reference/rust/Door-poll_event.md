# `Door::poll_event` (Rust)

Take a queued event without an initial wait.

## Synopsis

```rust
pub fn poll_event(&mut self) -> Result<Option<InputEvent>>
```

Related type · [`InputEvent`](types.md#inputevent)

## Description

A zero timeout checks the queue without an initial wait. V6 can still wait up to 250
ms between bytes of an escape sequence during a poll. Use a positive remaining time
for a bounded animation frame. Unlike the pending hint, this call consumes a complete
event when available. A partial remote UTF-8 sequence survives a timeout or an
intervening local event. Resume decoded reads to finish it. Clearing input discards
it.

## Return value

`Ok(Some(event))` on success or `Ok(None)` when no complete event arrives.

## Errors

Malformed remote UTF-8 reports `Error::Encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `Error::Disconnected` or `Error::SessionEnded`
if the kernel has already shut down.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if let Some(ev) = door.poll_event()? {
    if ev.source == InputSource::Remote { door.println("Caller key")?; }
}
```

## See also

[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`Door::key_pending`](Door-key_pending.md),
[`Door::clear_input`](Door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
