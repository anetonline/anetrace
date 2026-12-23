# `ChatControl::end` (Rust)

Request the end of an active chat.

## Synopsis

```rust
pub fn end(&self)
```

Related type · [`ChatControl`](types.md#chatcontrol)

## Description

Use from an application-thread callback. V6 completes its chat cleanup when it next checks the flag. Calling this outside a chat or after shutdown is harmless.

## Errors

Infallible.

## Example

```rust
control.end();
```

## See also

[`ChatControl::is_active`](ChatControl-is_active.md),
[`Door::chat_control`](Door-chat_control.md)
