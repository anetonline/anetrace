# `door_builder::enable_logging` (C++20)

Enable the native logging component during startup.

## Synopsis

```cpp
door_builder& enable_logging();
```

## Description

Use this to let V6 choose its configured or default log. For a known path use
`log_file`. To choose a file after startup, omit both builder options and use
`door::open_log`.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

This setting does no file I/O. Check startup and subsequent log writes for errors.
Once configured, calling `open_log` reports `errc::invalid_argument`.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().configuration().enable_logging();
```

## See also

[`door_builder::log_file`](door_builder-log_file.md),
[`door::open_log`](door-open_log.md),
[`door::log`](door-log.md),
[C++ exceptions](index.md#errors)
