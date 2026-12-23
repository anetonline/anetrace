# `Door::legacy` (Rust)

Read V6 compatibility fields.

## Synopsis

```rust
pub fn legacy(&mut self) -> Result<LegacySettings>
```

Related type · [`LegacySettings`](types.md#legacysettings)

## Description

`LegacySettings` preserves registration and copyright flags, key latency and DOS swapping settings. Key latency here has no effect on the current input decoder. An empty swapping path is returned as `None`.

## Errors

Reports a closed session or a non-ASCII Windows narrow path.

## Example

```rust
let settings = door.legacy()?;
```

## See also

[`Door::set_legacy`](Door-set_legacy.md),
[`DoorBuilder::legacy`](DoorBuilder-legacy.md)
