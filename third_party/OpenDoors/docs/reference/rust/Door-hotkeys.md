# `Door::hotkeys` (Rust)

List active additional operator keys.

## Synopsis

```rust
pub fn hotkeys(&mut self) -> Result<Vec<OperatorKey>>
```

Related type · [`OperatorKey`](types.md#operatorkey)

## Description

The returned vector includes application and personality keys in dispatch order. Its length is the count in use out of sixteen slots.

## Errors

An inactive session returns `Error::SessionEnded`.

## Example

```rust
let available = 16 - door.hotkeys()?.len();
```

## See also

[`Door::bind_key`](Door-bind_key.md),
[`Door::last_hotkey`](Door-last_hotkey.md)
