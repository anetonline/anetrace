# `door::spawn` (C++20)

Start an executable with separate argument and environment strings.

## Synopsis

```cpp
int spawn(std::string_view path, const std::vector<std::string>& args,
          std::optional<std::vector<std::string>> environment = {},
          child_mode mode = child_mode::wait);
```

## Description

Include the program name at `args[0]`. Omit `environment` to inherit it or supply a
vector of `name=value` entries. An explicitly empty vector requests an empty
environment. See the native reference for platform quoting and executable search
rules.

The default `child_mode::wait` waits for completion. Choose
`child_mode::asynchronous` to return after launch.

## Return value

In wait mode the child status as returned through the native signed 16-bit result.
Windows and Unix return zero for a successful asynchronous launch. No process handle
or identifier is returned.

## Errors

An empty path or embedded NUL reports `errc::invalid_argument`. Windows requires an
ASCII path. The argument vector must have 1 through `INT_MAX` entries. Embedded NULs
and missing or empty environment names report `errc::invalid_argument`. A native
result of -1 throws `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
int status = d.spawn("scoretool", {"scoretool", "--rebuild"});
if (status != 0) d.println("Rebuild failed.");
```

## See also

[`door::run_command`](door-run_command.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[C++ exceptions](index.md#errors)
