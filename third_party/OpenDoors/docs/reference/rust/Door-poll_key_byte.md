# `Door::poll_key_byte` (Rust)

Poll for a non-LF byte on the shared input queue.

## Synopsis

```rust
pub fn poll_key_byte(&mut self) -> Result<Option<u8>>
```

## Description

LF bytes are discarded. The legacy queue returns the same sentinel for NUL and no input, so both yield `None`. For distinct NUL events use `read_byte_event` with `InputMode::Raw`.

## Errors

A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.poll_key_byte()? == Some(27) { return Ok(()); }
```

## See also

[`Door::read_key_byte`](Door-read_key_byte.md),
[`Door::read_byte_event`](Door-read_byte_event.md),
[`od_get_key`](../api/od_get_key.md),
[Rust errors](index.md#errors)
