# `Door::read_event` (Rust)

Read a complete key together with its origin.

## Synopsis

```rust
pub fn read_event(&mut self) -> Result<InputEvent>
```

Related type · [`InputEvent`](types.md#inputevent)

## Description

`InputEvent.key` holds the key. `InputEvent.source` is `InputSource::Local` or
`InputSource::Remote`. Local keyboard bytes use CP437. Remote character decoding
follows the connection encoding. A partial remote UTF-8 sequence survives a timeout or
an intervening local event. Resume decoded reads to finish it. Clearing input discards
it.

## Return value

`Ok(InputEvent)` after a complete key arrives.

## Errors

Malformed remote UTF-8 reports `Error::Encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `Error::Disconnected` or `Error::SessionEnded`
if the kernel has already shut down.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let ev = door.read_event()?;
if ev.source == InputSource::Local { door.println("Local key")?; }
```

## See also

[`Door::read_key`](Door-read_key.md),
[`Door::clear_input`](Door-clear_input.md),
[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
