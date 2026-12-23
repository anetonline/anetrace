# `door::log` (C++20)

Append and flush one message to the configured activity log.

## Synopsis

```cpp
void log(std::string_view message);
```

## Description

Choose `door_builder::log_file` or [`door_builder::enable_logging`](door_builder-enable_logging.md) before
startup, or call [`open_log(path)`](door-open_log.md)
during a session. Supply plain text without line endings or
controls. The binding applies the CP437 conversion policy. The library adds the local
time and a line ending. Keeping the message within 67 characters keeps the entry under
80 columns. An explicit flush completes before the call returns.

## Return value

Returns `void` on success.

## Errors

An unconfigured log reports `errc::unsupported`. Controls report
`errc::invalid_argument`. Strict conversion can report `errc::encoding`. A native
write or flush failure can report `errc::native`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.log("Caller opens scoreboard");
```

## See also

[`door_builder::log_file`](door_builder-log_file.md),
[`door::user`](door-user.md),
[`od_log_open`](../api/od_log_open.md),
[`od_log_write`](../api/od_log_write.md),
[C++ exceptions](index.md#errors)
