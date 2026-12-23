# `Door::feature_enabled` (Rust)

Read a single feature switch.

## Synopsis

```rust
pub fn feature_enabled(&mut self, feature: Feature) -> Result<bool>
```

Related type · [`Feature`](types.md#feature)

## Description

`Feature` controls `DropFiles`, `CarrierDetection`, `TimeLimit`, `LocalOverride`, `DriverRate`, `LocalInput`, `OperatorKeys`, `DtrScript` and `NamePrompt`. Disabling operator keys also blocks ordinary local keys. Disabling the session time limit leaves the inactivity timer independent. The DTR script only runs for a Win32 serial port opened by V6. Driver rate applies to FOSSIL. A switch can be enabled even if another policy suppresses its effect.

## Errors

An ended session reports `Error::SessionEnded`.

## Example

```rust
let active = door.feature_enabled(opendoors::Feature::TimeLimit)?;
```

## See also

[`Door::set_feature_enabled`](Door-set_feature_enabled.md),
[`DoorBuilder::enable`](DoorBuilder-enable.md)
