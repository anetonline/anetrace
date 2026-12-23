# `Door::read_event_until` (Rust)

Read one decoded key before a session-clock deadline.

## Synopsis

```rust
pub fn read_event_until(&mut self, deadline: Duration) -> Result<Option<InputEvent>>
```

Related type · [`InputEvent`](types.md#inputevent)

## Description

Use `elapsed()` as the time base. The same deadline bounds every byte, including escape sequences. A reached deadline returns `None` and leaves queued input untouched. A partial UTF-8 character survives for the next read. Fractions of a millisecond round up.

## Errors

The rounded deadline must fit 32-bit seconds plus 0–999 milliseconds. Otherwise the method returns `Error::InvalidParameter`. The decoding and connection errors of [`read_event`](Door-read_event.md) apply.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
use std::time::Duration;

let end = door.elapsed()? + Duration::from_millis(50);
while let Some(event) = door.read_event_until(end)? {
    if event.key == Key::Char('q') { break; }
}
```

## See also

[`Door::elapsed`](Door-elapsed.md),
[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`Door::read_byte_event`](Door-read_byte_event.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Rust errors](index.md#errors)
