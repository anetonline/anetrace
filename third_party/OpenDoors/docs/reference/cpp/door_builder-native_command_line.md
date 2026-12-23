# `door_builder::native_command_line` (C++20)

Supply a command tail to the platform launcher parser.

## Synopsis

```cpp
door_builder& native_command_line(std::string_view line);
```

## Description

Pass the arguments without the executable name. A Windows GUI build copies the
`WinMain` command tail. Console builds use `split_command_line` and `native_args`.
Parsing takes place after callback installation and before initialization. The last
native argument source wins. V6 can exit the process for help or missing values. Use
`parse_args` for portable options and exception-based help.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

Embedded NUL reports `errc::invalid_argument`. Tokenization can fail immediately.
Parser errors can surface during startup.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().native_command_line("-L");
```

## See also

[`split_command_line`](split_command_line.md),
[`door_builder::native_args`](door_builder-native_args.md),
[`door_builder::parse_args`](door_builder-parse_args.md),
[`od_parse_cmd_line`](../api/od_parse_cmd_line.md),
[C++ exceptions](index.md#errors)
