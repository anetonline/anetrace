# `split_command_line` (C++20)

Split a native argument tail into owned strings.

## Synopsis

```cpp
std::vector<std::string> split_command_line(std::string_view line);
```

## Description

Supply the text following the program name. V6 supplies element zero using the
platform rules. The function only tokenizes the line. It does not apply options or
open a session. It uses native lifecycle and error state. Serialize it with
all other OpenDoors calls, including startup and shutdown.

## Return value

A `std::vector<std::string>` including the program-name slot. The binding releases
the native argument array before returning.

## Errors

Embedded NUL reports `errc::invalid_argument`. A native splitting failure throws
`opendoors::error`.

## Example

Use `opendoors` names.

```cpp
auto args = split_command_line("-L");
auto builder = door::builder().native_args(args);
```

## See also

[`door_builder::native_args`](door_builder-native_args.md),
[`door_builder::native_command_line`](door_builder-native_command_line.md),
[`od_split_cmd_line`](../api/od_split_cmd_line.md),
[C++ exceptions](index.md#errors)
