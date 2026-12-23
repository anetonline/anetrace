# `PersonalityContext::add_key` (Rust)

Request a personality hotkey.

## Synopsis

```rust
pub fn add_key(&mut self, key: OperatorKey) -> Result<()>
```

Related types · [`OperatorKey`](types.md#operatorkey) · [`PersonalityContext`](types.md#personalitycontext)

## Description

The callback receives a `PersonalityEvent::Hotkey` when native command processing dispatches this local keystroke. Remove the key on deinitialization.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Zero, duplicate and excess keys are invalid.

## Example

```rust
panel.add_key(opendoors::OperatorKey::new(0x93, 0))?;
```

## See also

[`PersonalityContext::remove_key`](PersonalityContext-remove_key.md),
[`Door::bind_key`](Door-bind_key.md)
