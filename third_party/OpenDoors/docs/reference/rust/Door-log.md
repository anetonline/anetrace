# `Door::log` (Rust)

Append and flush one message to the configured activity log.

## Synopsis

```rust
pub fn log(&mut self, message: &str) -> Result<()>
```

## Description

Set `DoorBuilder::log_file` or [`deferred_log_file`](DoorBuilder-deferred_log_file.md) before startup, or call [`open_log`](Door-open_log.md). A disabled policy skips writes. Supply plain text without line endings or
controls. The binding applies the CP437 conversion policy. The library adds the local
time and a line ending. Keeping the message within 67 characters keeps the entry under
80 columns. An explicit flush completes before the call returns.

## Return value

Returns `Ok(())` on success.

## Errors

An unconfigured log reports `Error::Unsupported`. Controls report
`Error::InvalidParameter`. Strict conversion can report `Error::Encoding`. A native
write or flush failure can report `Error::Native`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.log("Caller opens scoreboard")?;
```

## See also

[`DoorBuilder::log_file`](DoorBuilder-log_file.md),
[`Door::user`](Door-user.md),
[`od_log_open`](../api/od_log_open.md),
[`od_log_write`](../api/od_log_write.md),
[Rust errors](index.md#errors)
