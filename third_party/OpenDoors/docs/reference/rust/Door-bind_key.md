# `Door::bind_key` (Rust)

Handle an additional operator key.

## Synopsis

```rust
pub fn bind_key(&mut self, key: OperatorKey, handler: impl Fn() + 'static) -> Result<()>
```

Related type · [`OperatorKey`](types.md#operatorkey)

## Description

The binding lasts until removal or shutdown. The active personality receives its custom-key event first. A built-in command can consume the key before either handler. Remote keys never trigger this callback. Use a channel to forward work to the owner.

## Errors

An inactive session returns `Error::SessionEnded`. Zero, duplicate additional keys and a full sixteen-entry table give `Error::InvalidParameter`.

## Example

```rust
door.bind_key(opendoors::OperatorKey::new(0x85, 0), || eprintln!("F11"))?;
```

## See also

[`Door::unbind_key`](Door-unbind_key.md),
[`Door::hotkeys`](Door-hotkeys.md),
[`Door::check_callbacks`](Door-check_callbacks.md)
