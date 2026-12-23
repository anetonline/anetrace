# `door::open_log` (C++20)

Open an activity log after the door has started.

## Synopsis

```cpp
void open_log(std::string_view path);
```

## Description

Use this once when the file name depends on live session information. The name can
contain up to 79 bytes. Omit `log_file` and `enable_logging` on the builder. A
successful call enables subsequent `log` calls.

## Return value

Returns `void` on success.

## Errors

An empty path or embedded NUL reports `errc::invalid_argument`. Windows requires an
ASCII path. An oversized name or a log already configured through the binding
reports `errc::invalid_argument`. A native open failure throws `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.open_log("scores.log");
d.log("Score table opened");
```

## See also

[`door::log`](door-log.md),
[`door_builder::log_file`](door_builder-log_file.md),
[`door_builder::enable_logging`](door_builder-enable_logging.md),
[`od_log_open`](../api/od_log_open.md),
[C++ exceptions](index.md#errors)
