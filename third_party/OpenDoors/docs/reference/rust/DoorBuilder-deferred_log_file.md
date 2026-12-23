# `DoorBuilder::deferred_log_file` (Rust)

Select an activity log to open later.

## Synopsis

```rust
pub fn deferred_log_file(self, path: impl Into<PathBuf>) -> Self
```

## Description

Supply a native path of at most 79 bytes. Startup checks the path representation. File creation waits for `open_log()` or the first `log()` call. Earlier events are omitted. The last log path setter wins.

## Return value

The updated builder. This consumes the previous value.

## Errors

The setter cannot fail. The setting takes effect during [initialization](DoorBuilder-init.md).

## Example

```rust
let config = Door::builder().deferred_log_file("door.log");
```

## See also

[`DoorBuilder::log_file`](DoorBuilder-log_file.md),
[`Door::open_log`](Door-open_log.md),
[`Door::log`](Door-log.md)
