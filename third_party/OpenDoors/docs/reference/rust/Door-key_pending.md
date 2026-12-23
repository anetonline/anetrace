# `Door::key_pending` (Rust)

Check for input without consuming the next key.

## Synopsis

```rust
pub fn key_pending(&mut self) -> Result<bool>
```

## Description

Use this as a hint to interrupt a long calculation. A queued byte can be the start of
a multibyte character, and a replayed sample can be waiting in the decoder. A true
result does not guarantee that a blocking read can finish immediately. Use the event
poll when the next step requires a complete key.

## Return value

`Ok(true)` for pending input, otherwise `Ok(false)`.

## Errors

Borrow the active door on the opening thread. It cannot cross threads. An operation
that triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.key_pending()? && door.poll_event()?.is_some() {
    door.println("Input received")?;
}
```

## See also

[`Door::read_event_timeout`](Door-read_event_timeout.md),
[`Door::clear_input`](Door-clear_input.md),
[`od_key_pending`](../api/od_key_pending.md),
[Rust errors](index.md#errors)
