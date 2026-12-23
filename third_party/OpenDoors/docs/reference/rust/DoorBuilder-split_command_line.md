# `DoorBuilder::split_command_line` (Rust)

Split command bytes before initializing OpenDoors.

## Synopsis

```rust
pub fn split_command_line(command: impl AsRef<[u8]>) -> Result<Vec<Vec<u8>>>
```

## Description

The first entry holds the process program name on Windows when available and is empty on Unix. Windows uses the system narrow code page and Windows quote and backslash rules. Unix separates on C whitespace and keeps quotes and backslashes literally. V6 returns at most 4096 entries including the first. The binding copies each byte string and frees the native vector. There is no shell expansion. A temporary claim serializes this helper with initialization. The claim is released even on failure.

## Errors

Embedded NUL is invalid. An existing or concurrent session claim returns `Error::AlreadyInitialized`. Use the door method once a session is active.

## Example

```rust
let args = DoorBuilder::split_command_line(b"-node 4")?;
assert_eq!(args[1], b"-node");
```

## See also

[`Door::split_command_line`](Door-split_command_line.md),
[`DoorBuilder::args`](DoorBuilder-args.md)
