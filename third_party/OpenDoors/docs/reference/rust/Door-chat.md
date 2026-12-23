# `Door::chat` (Rust)

Start the built-in line-oriented operator chat.

## Synopsis

```rust
pub fn chat(&mut self) -> Result<()>
```

## Description

Chat clears the caller’s page request and uses the native chat colors, messages and hooks. The operator can press Escape to end chat. Remote Escape does not end it. The call waits for completion, so ensure an operator can respond.

## Errors

Native startup failure can return `Error::Native`. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.local_display_is_tty()? { door.chat()?; }
```

## See also

[`Door::chat_active`](Door-chat_active.md),
[`Door::page_sysop`](Door-page_sysop.md),
[`Door::drain_notifications`](Door-drain_notifications.md),
[`od_chat`](../api/od_chat.md),
[Rust errors](index.md#errors)
