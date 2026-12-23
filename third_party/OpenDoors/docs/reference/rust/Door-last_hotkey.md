# `Door::last_hotkey` (Rust)

Read the most recent additional operator key.

## Synopsis

```rust
pub fn last_hotkey(&mut self) -> Result<Option<OperatorKey>>
```

Related type · [`OperatorKey`](types.md#operatorkey)

## Description

Returns `None` before dispatch or after a personality clears the key. This query leaves the value intact.

## Errors

An inactive session returns `Error::SessionEnded`.

## Example

```rust
let last = door.last_hotkey()?;
```

## See also

[`Door::hotkeys`](Door-hotkeys.md),
[`Door::bind_key`](Door-bind_key.md)
