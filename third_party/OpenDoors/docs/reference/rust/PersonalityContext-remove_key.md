# `PersonalityContext::remove_key` (Rust)

Remove a console personality hotkey.

## Synopsis

```rust
pub fn remove_key(&mut self, key: OperatorKey) -> Result<bool>
```

Related types · [`OperatorKey`](types.md#operatorkey) · [`PersonalityContext`](types.md#personalitycontext)

## Description

Returns false for an absent key or a key with a Rust application handler. Slot order can change.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`.

## Example

```rust
let removed = panel.remove_key(opendoors::OperatorKey::new(0x93, 0))?;
```

## See also

[`PersonalityContext::add_key`](PersonalityContext-add_key.md),
[`Door::hotkeys`](Door-hotkeys.md)
