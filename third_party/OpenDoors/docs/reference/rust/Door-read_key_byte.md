# `Door::read_key_byte` (Rust)

Wait for one non-LF byte from the shared input queue.

## Synopsis

```rust
pub fn read_key_byte(&mut self) -> Result<u8>
```

## Description

Returns untranslated bytes from the caller or enabled local keyboard. An extended key can arrive as NUL followed by its scan code. CR is returned and LF discarded, even when LF arrives alone.

## Errors

A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
while door.read_key_byte()? != b'\r' {}
```

## See also

[`Door::last_key_source`](Door-last_key_source.md),
[`Door::poll_key_byte`](Door-poll_key_byte.md),
[`Door::read_byte_event`](Door-read_byte_event.md),
[`od_get_key`](../api/od_get_key.md),
[Rust errors](index.md#errors)
