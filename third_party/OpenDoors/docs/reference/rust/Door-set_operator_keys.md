# `Door::set_operator_keys` (Rust)

Replace built-in key assignments.

## Synopsis

```rust
pub fn set_operator_keys(&mut self, keys: OperatorKeys) -> Result<()>
```

Related type · [`OperatorKeys`](types.md#operatorkeys)

## Description

Read the current mappings first to preserve other commands. Use `OperatorKey::DISABLED` to clear a command. Built-in commands take priority over application bindings. The platform and active operator display determine which commands run.

## Errors

An inactive session returns `Error::SessionEnded`.

## Example

```rust
let mut keys = door.operator_keys()?;
keys.chat = opendoors::OperatorKey::new(0x2e, 0);
door.set_operator_keys(keys)?;
```

## See also

[`Door::operator_keys`](Door-operator_keys.md),
[`Door::bind_key`](Door-bind_key.md)
