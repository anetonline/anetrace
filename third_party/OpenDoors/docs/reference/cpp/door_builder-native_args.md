# `door_builder::native_args` (C++20)

Supply an argument vector to the V6 console parser.

## Synopsis

```cpp
door_builder& native_args(std::vector<std::string> args);
```

## Description

Include the program name at index zero. The builder owns the strings. Parsing takes
place after callback installation and before initialization. The last native
argument source wins. V6 can exit the process for help or missing values. Use
`parse_args` for portable options and exception-based help.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

An empty vector, more than `INT_MAX` arguments or embedded NUL reports
`errc::invalid_argument`. Windows GUI builds report `errc::unsupported`. Native
parsing errors can surface when opening.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().native_args({"scores", "-L"});
```

## See also

[`door_builder::native_command_line`](door_builder-native_command_line.md),
[`door_builder::parse_args`](door_builder-parse_args.md),
[`od_parse_cmd_line`](../api/od_parse_cmd_line.md),
[`od_parse_cmd_line_cons`](../api/od_parse_cmd_line_cons.md),
[C++ exceptions](index.md#errors)
