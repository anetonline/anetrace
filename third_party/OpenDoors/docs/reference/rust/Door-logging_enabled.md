# `Door::logging_enabled` (Rust)

Check whether activity log entries are allowed.

## Synopsis

```rust
pub fn logging_enabled(&mut self) -> Result<bool>
```

## Description

An enabled policy permits opening and writing. It can be true before any stream has been opened. Configure a path or call `open_log()` before logging.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if door.logging_enabled()? { door.open_log()?; }
```

## See also

[`Door::open_log`](Door-open_log.md),
[`Door::set_logging_enabled`](Door-set_logging_enabled.md),
[`od_log_open`](../api/od_log_open.md),
[Rust errors](index.md#errors)
