# `DoorBuilder::win_main_args` (Rust)

Use the native Windows GUI argument parser.

## Synopsis

```rust
pub fn win_main_args(mut self, tail: impl AsRef<[u8]>) -> Self
```

## Description

Pass the narrow WinMain command tail without the executable name. OpenDoors applies the Windows quoting and backslash rules and processes the [V6 options](../api/od_parse_cmd_line.md).

## Errors

Unix returns `Unsupported`. NUL fails validation. V6 exits on a console subsystem mismatch, help or missing required values.

## Example

```rust
let builder = Door::builder().win_main_args(r#"-USERNAME "Jane Smith" -L"#);
```

## See also

[`DoorBuilder::native_args`](DoorBuilder-native_args.md),
[`DoorBuilder::split_command_line`](DoorBuilder-split_command_line.md)
