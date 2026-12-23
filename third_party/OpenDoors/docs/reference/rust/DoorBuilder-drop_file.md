# `DoorBuilder::drop_file` (Rust)

Select a native caller record or search directory.

## Synopsis

```rust
pub fn drop_file(self, path: impl Into<PathBuf>) -> Self
```

## Description

This clears forced local mode. A launcher-supplied `BBSDEV_DRP` still takes
precedence. The path may identify a file or a directory for native discovery. The
maximum is 59 bytes before the terminator. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid. The launcher must also pass any inherited
socket or handle.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

An empty path, embedded NUL or excessive length reports `Error::InvalidParameter`
during preparation. Non-ASCII Windows paths report `Error::Encoding`. A structurally
valid path can still fail during native startup.

## Example

```rust
let cfg = Door::builder().drop_file("node3/door.sys");
```

## See also

[`DoorBuilder::local`](DoorBuilder-local.md),
[`DoorBuilder::node`](DoorBuilder-node.md),
[`DoorBuilder::parse_args`](DoorBuilder-parse_args.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[`od_init`](../api/od_init.md),
[Rust errors](index.md#errors)
