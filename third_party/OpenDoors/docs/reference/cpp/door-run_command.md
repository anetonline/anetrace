# `door::run_command` (C++20)

Execute a trusted command line through the platform command processor.

## Synopsis

```cpp
void run_command(std::string_view command);
```

## Description

Use a complete command line including any shell quoting. Never interpolate caller
input. When individual arguments or the child’s exit status matter, use `spawn`.

## Return value

Returns `void` after the command completes. A normal nonzero child exit status does
not indicate a launch failure.

## Errors

An empty command or embedded NUL reports `errc::invalid_argument`. A reported launch
failure throws `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.run_command("echo Scores updated");
```

## See also

[`door::spawn`](door-spawn.md),
[`od_spawn`](../api/od_spawn.md),
[C++ exceptions](index.md#errors)
