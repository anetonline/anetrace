# `Door::operator_keys` (Rust)

Read the current built-in operator commands.

## Synopsis

```rust
pub fn operator_keys(&mut self) -> Result<OperatorKeys>
```

Related type · [`OperatorKeys`](types.md#operatorkeys)

## Description

The snapshot contains chat, shell, return to BBS, hangup, keyboard toggle, less time, lockout, more time, nine status selectors and sysop next. A personality can replace these bindings when selected. Headless sessions can have all commands disabled.

## Errors

An inactive session returns `Error::SessionEnded`.

## Example

```rust
let chat = door.operator_keys()?.chat;
```

## See also

[`Door::set_operator_keys`](Door-set_operator_keys.md),
[`OperatorKey::new`](OperatorKey-new.md)
