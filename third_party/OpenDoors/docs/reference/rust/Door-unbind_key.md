# `Door::unbind_key` (Rust)

Release an application key and its handler.

## Synopsis

```rust
pub fn unbind_key(&mut self, key: OperatorKey) -> Result<bool>
```

Related type · [`OperatorKey`](types.md#operatorkey)

## Description

Returns `false` for absent keys and keys owned by a personality. Removing a key can reorder the table.

## Errors

An inactive session returns `Error::SessionEnded`.

## Example

```rust
let removed = door.unbind_key(opendoors::OperatorKey::new(0x85, 0))?;
```

## See also

[`Door::bind_key`](Door-bind_key.md),
[`Door::hotkeys`](Door-hotkeys.md)
