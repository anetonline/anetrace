# `DoorBuilder::legacy` (Rust)

Set V6 compatibility data.

## Synopsis

```rust
pub fn legacy(mut self, settings: LegacySettings) -> Self
```

Related type · [`LegacySettings`](types.md#legacysettings)

## Description

`LegacySettings` carries the registration name and key, copyright suppression, key latency and DOS swapping preferences. V6 retains these fields on modern systems. They have no effect on licensing, startup text, input timeouts or process launches there. Configuration can replace swap settings.

## Errors

Initialization validates the 35-byte CP437 name, whole milliseconds through `u32::MAX`, and the optional 79-byte path. Windows narrow paths must be ASCII.

## Example

```rust
let builder = Door::builder().legacy(LegacySettings {
    registration_name: "Example".into(),
    ..Default::default()
});
```

## See also

[`Door::legacy`](Door-legacy.md),
[`Door::set_legacy`](Door-set_legacy.md)
