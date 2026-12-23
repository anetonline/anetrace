# `door_builder::log_file` (C++20)

Open a session activity log at startup.

## Synopsis

```cpp
door_builder& log_file(std::string_view path);
```

## Description

Provide a writable path of up to 79 bytes. The library opens the log during startup.
Individual log calls append and flush a line. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

The setter checks the path immediately. Invalid lengths or NULs report
`errc::invalid_argument`. Non-ASCII Windows paths report `errc::encoding`. A failed
log open can throw `errc::native`.

## Example

```cpp
auto cfg = opendoors::door::builder().log_file("quiz.log");
```

## See also

[`door::log`](door-log.md),
[`door_builder::open`](door_builder-open.md),
[`od_log_open`](../api/od_log_open.md),
[C++ exceptions](index.md#errors)
