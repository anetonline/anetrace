# `DoorBuilder::log_file` (Rust)

Open a session activity log at startup.

## Synopsis

```rust
pub fn log_file(self, path: impl Into<PathBuf>) -> Self
```

## Description

Provide a writable path of up to 79 bytes. The library opens the log during startup.
Individual log calls append and flush a line. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

The builder checks the path when preparing the session. Invalid lengths or NULs report
`Error::InvalidParameter`. Non-ASCII Windows paths report `Error::Encoding`. A failed
log open without a toolkit diagnostic becomes `Error::Io` with the requested path.

## Example

```rust
let cfg = Door::builder().log_file("quiz.log");
```

## See also

[`Door::log`](Door-log.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[`od_log_open`](../api/od_log_open.md),
[Rust errors](index.md#errors)
