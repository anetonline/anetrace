# `DoorBuilder::native_args` (Rust)

Use the native OpenDoors argument parser.

## Synopsis

```rust
pub fn native_args(mut self, args: impl IntoIterator<Item = impl AsRef<OsStr>>) -> Self
```

## Description

Pass arguments after the executable name. Parsing runs at `init`, after builder defaults and before configuration and drop files. The full [V6 option list](../api/od_parse_cmd_line.md#recognized-options) applies, including slash prefixes, multiword names, graphics handling, time limits and serial options. `-CONFIG` supplies a path. Enable [`config_file`](DoorBuilder-config_file.md) to read it. Match `-SOCKET` or `-HANDLE` to the connection supplied by `socket` or `serial_handle`.

## Errors

Accepts native Unix and ASCII Windows arguments. Invalid NUL, invalid Telnet fallback and unowned handles return errors. V6 exits on help, missing required values and Windows subsystem mismatches. Use `args` for non-exiting portable parsing.

## Example

```rust
let builder = Door::builder().native_args(std::env::args_os().skip(1));
```

## See also

[`DoorBuilder::args`](DoorBuilder-args.md),
[`DoorBuilder::native_byte_args`](DoorBuilder-native_byte_args.md),
[`DoorBuilder::win_main_args`](DoorBuilder-win_main_args.md),
[`DoorBuilder::on_native_flag`](DoorBuilder-on_native_flag.md),
[`DoorBuilder::config_file`](DoorBuilder-config_file.md),
[`DoorBuilder::socket`](DoorBuilder-socket.md),
[`DoorBuilder::serial_handle`](DoorBuilder-serial_handle.md)
