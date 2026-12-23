# `Door::clear_input` (Rust)

Discard queued input and reset the decoder.

## Synopsis

```rust
pub fn clear_input(&mut self) -> Result<()>
```

## Description

Clears native type-ahead, any partial UTF-8 character, replayed input and the pending
CR LF pairing state. This affects both local and remote keys. Use it only when losing
already received data is acceptable. Raw reads can recover a saved UTF-8
prefix without clearing the queue.

## Return value

Returns `Ok(())` on success.

## Errors

A native queue failure can report `Error::Native`. An operation that triggers native
shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.clear_input()?;
door.print("Press a new key")?;
door.read_key()?;
```

## See also

[`Door::key_pending`](Door-key_pending.md),
[`Door::read_event`](Door-read_event.md),
[`Door::read_raw`](Door-read_raw.md),
[`od_clear_keybuffer`](../api/od_clear_keybuffer.md),
[Rust errors](index.md#errors)
