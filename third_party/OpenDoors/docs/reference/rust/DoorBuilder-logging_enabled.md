# `DoorBuilder::logging_enabled` (Rust)

Control log suppression from startup.

## Synopsis

```rust
pub fn logging_enabled(self, enabled: bool) -> Self
```

## Description

Disabled logging skips file creation and suppresses entries. Select a path separately. After re-enabling, an explicit open or write can open the file.

## Errors

This builder method is infallible. Initialization validates the settings before claiming the session.

## Example

```rust
let builder = opendoors::Door::builder().log_file("door.log").logging_enabled(false);
```

## See also

[`Door::logging_enabled`](Door-logging_enabled.md),
[`Door::set_logging_enabled`](Door-set_logging_enabled.md),
[`Door::log`](Door-log.md)
