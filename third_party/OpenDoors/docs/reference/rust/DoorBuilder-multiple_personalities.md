# `DoorBuilder::multiple_personalities` (Rust)

Enable startup selection by configuration.

## Synopsis

```rust
pub fn multiple_personalities(mut self, enabled: bool) -> Self
```

## Description

The Windows console can look up a configured personality by name and fall back to the default. This switch is independent of explicitly changing personalities after startup.

## Errors

Enabling this option on Unix fails at initialization with `Error::Unsupported`.

## Example

```rust
let builder = opendoors::Door::builder().multiple_personalities(true);
```

## See also

[`DoorBuilder::default_personality`](DoorBuilder-default_personality.md),
[`DoorBuilder::add_personality`](DoorBuilder-add_personality.md)
