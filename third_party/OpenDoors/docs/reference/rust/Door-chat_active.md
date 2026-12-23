# `Door::chat_active` (Rust)

Query whether native chat is active.

## Synopsis

```rust
pub fn chat_active(&mut self) -> Result<bool>
```

## Description

This flag reports a live chat. A synchronous `chat()` call normally returns with the flag cleared. Use notifications to observe start and end events after a call.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let active = door.chat_active()?;
```

## See also

[`Door::chat`](Door-chat.md),
[`Door::drain_notifications`](Door-drain_notifications.md),
[`od_chat`](../api/od_chat.md),
[Rust errors](index.md#errors)
