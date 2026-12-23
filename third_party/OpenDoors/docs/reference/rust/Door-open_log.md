# `Door::open_log` (Rust)

Start the configured activity log explicitly.

## Synopsis

```rust
pub fn open_log(&mut self) -> Result<()>
```

## Description

The path comes from [`deferred_log_file`](DoorBuilder-deferred_log_file.md) or [`log_file`](DoorBuilder-log_file.md). Without a configured path V6 defaults to `DOOR.LOG`. The first open appends the header and caller record. Opening again leaves the existing stream in place. A disabled policy suppresses opening.

## Errors

Native failures without a diagnostic become `Error::Io` with the configured path. Other failures return the native diagnostic. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.open_log()?;
door.log("Caller enters scoreboard")?;
```

## See also

[`Door::log`](Door-log.md),
[`Door::set_logging_enabled`](Door-set_logging_enabled.md),
[`od_log_open`](../api/od_log_open.md),
[Rust errors](index.md#errors)
