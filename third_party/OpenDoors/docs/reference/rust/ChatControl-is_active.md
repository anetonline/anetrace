# `ChatControl::is_active` (Rust)

Check the chat loop from a callback.

## Synopsis

```rust
pub fn is_active(&self) -> bool
```

Related type · [`ChatControl`](types.md#chatcontrol)

## Description

Reads the live chat flag on the application thread without reentering OpenDoors. Returns false after shutdown.

## Errors

Infallible.

## Example

```rust
if control.is_active() { control.end(); }
```

## See also

[`ChatControl::end`](ChatControl-end.md),
[`Door::chat_control`](Door-chat_control.md)
