# `Door::set_logging_enabled` (Rust)

Change the native activity log policy.

## Synopsis

```rust
pub fn set_logging_enabled(&mut self, enabled: bool) -> Result<()>
```

## Description

Disabling logging suppresses opening and future entries, including the final record. Shutdown still closes an existing stream. Re-enabling permits writing again. `log()` opens a deferred path on first use.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_logging_enabled(false)?;
```

## See also

[`Door::logging_enabled`](Door-logging_enabled.md),
[`Door::log`](Door-log.md),
[`Door::open_log`](Door-open_log.md),
[`od_log_write`](../api/od_log_write.md),
[Rust errors](index.md#errors)
