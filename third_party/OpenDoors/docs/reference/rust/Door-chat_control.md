# `Door::chat_control` (Rust)

Obtain a chat stop handle.

## Synopsis

```rust
pub fn chat_control(&self) -> ChatControl
```

Related type · [`ChatControl`](types.md#chatcontrol)

## Description

The cloneable `ChatControl` stays on the application thread. Place a clone in shared owner-thread state for use in a kernel or key callback. It remains safe to drop or query after shutdown.

## Errors

Infallible.

## Example

```rust
let control = door.chat_control();
```

## See also

[`Door::chat`](Door-chat.md),
[`Door::chat_active`](Door-chat_active.md),
[`ChatControl::end`](ChatControl-end.md)
