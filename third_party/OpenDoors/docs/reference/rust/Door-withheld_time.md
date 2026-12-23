# `Door::withheld_time` (Rust)

Report the time withheld by the startup cap.

## Synopsis

```rust
pub fn withheld_time(&mut self) -> Result<Duration>
```

## Description

V6 restores these minutes before the shutdown hook and drop-file update. The active balance excludes them. This is a read-only report.

## Errors

An ended session reports `Error::SessionEnded`.

## Example

```rust
let held = door.withheld_time()?;
```

## See also

[`DoorBuilder::max_time`](DoorBuilder-max_time.md),
[`Door::time_remaining`](Door-time_remaining.md)
