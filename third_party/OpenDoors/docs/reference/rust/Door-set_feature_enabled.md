# `Door::set_feature_enabled` (Rust)

Change one runtime feature without disturbing other switches.

## Synopsis

```rust
pub fn set_feature_enabled(&mut self, feature: Feature, enabled: bool) -> Result<()>
```

Related type · [`Feature`](types.md#feature)

## Description

Runtime switches cover carrier detection, session expiry, ordinary local input, operator keys and the Win32 shutdown script.

## Errors

Drop-file processing, local override, driver-rate setup and name prompting are startup-only and return `Error::InvalidParameter` here. An ended session reports `Error::SessionEnded`.

## Example

```rust
door.set_feature_enabled(opendoors::Feature::LocalInput, false)?;
```

## See also

[`Door::feature_enabled`](Door-feature_enabled.md),
[`DoorBuilder::disable`](DoorBuilder-disable.md)
