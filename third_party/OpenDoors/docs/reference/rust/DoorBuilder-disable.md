# `DoorBuilder::disable` (Rust)

Disable a startup feature.

## Synopsis

```rust
pub fn disable(self, feature: Feature) -> Self
```

Related type · [`Feature`](types.md#feature)

## Description

`Feature` controls `DropFiles`, `CarrierDetection`, `TimeLimit`, `LocalOverride`, `DriverRate`, `LocalInput`, `OperatorKeys`, `DtrScript` and `NamePrompt`. Disabling operator keys also blocks ordinary local keys. Disabling the session time limit leaves the inactivity timer independent. The DTR script only runs for a Win32 serial port opened by V6. Driver rate applies to FOSSIL. Later selections for a feature win. Local mode always skips drop files and silent mode suppresses the name prompt.

## Errors

This builder method is infallible. Initialization validates the settings before claiming the session.

## Example

```rust
let builder = opendoors::Door::builder().disable(opendoors::Feature::LocalInput);
```

## See also

[`DoorBuilder::host_managed_sighup`](DoorBuilder-host_managed_sighup.md),
[`Door::feature_enabled`](Door-feature_enabled.md),
[`Door::set_feature_enabled`](Door-set_feature_enabled.md)
