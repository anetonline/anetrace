# `Door::set_legacy` (Rust)

Replace V6 compatibility fields.

## Synopsis

```rust
pub fn set_legacy(&mut self, settings: &LegacySettings) -> Result<()>
```

Related type · [`LegacySettings`](types.md#legacysettings)

## Description

The whole record is validated before any field changes. The current Unix and Windows drivers ignore these settings.

## Errors

Reports a closed session or invalid name, time or path as described by `DoorBuilder::legacy`.

## Example

```rust
let mut settings = door.legacy()?;
settings.swap_path = None;
door.set_legacy(&settings)?;
```

## See also

[`Door::legacy`](Door-legacy.md),
[`DoorBuilder::legacy`](DoorBuilder-legacy.md)
