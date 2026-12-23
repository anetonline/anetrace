# `DoorBuilder::default_personality` (Rust)

Choose the initial console callback.

## Synopsis

```rust
pub fn default_personality(mut self, personality: Personality) -> Self
```

Related type · [`Personality`](types.md#personality)

## Description

Select `Standard`, `RemoteAccess`, `PcBoard`, `Wildcat`, `OneRow` or a registered `Named(String)` personality. A configured selection takes precedence. V6 uses its default output area on the fallback path. Select a registered name after startup to apply its custom output rows.

## Errors

An unknown fallback is invalid. Unix returns `Error::Unsupported` during startup.

## Example

```rust
let builder = opendoors::Door::builder().default_personality(opendoors::Personality::OneRow);
```

## See also

[`DoorBuilder::multiple_personalities`](DoorBuilder-multiple_personalities.md),
[`Door::set_personality`](Door-set_personality.md)
