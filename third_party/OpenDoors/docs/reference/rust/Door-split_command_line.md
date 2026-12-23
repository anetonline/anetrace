# `Door::split_command_line` (Rust)

Split a native command tail during the session.

## Synopsis

```rust
pub fn split_command_line(&mut self, command: impl AsRef<[u8]>) -> Result<Vec<Vec<u8>>>
```

## Description

The first entry holds the process program name on Windows when available and is empty on Unix. Windows uses the system narrow code page and Windows quote and backslash rules. Unix separates on C whitespace and keeps quotes and backslashes literally. V6 returns at most 4096 entries including the first. The binding copies each byte string and frees the native vector. There is no shell expansion.

## Errors

Embedded NUL is invalid. Allocation failure returns a native diagnostic. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let args = door.split_command_line(b"-node 4")?;
assert_eq!(args[2], b"4");
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::run_command`](Door-run_command.md),
[`od_split_cmd_line`](../api/od_split_cmd_line.md),
[Rust errors](index.md#errors)
