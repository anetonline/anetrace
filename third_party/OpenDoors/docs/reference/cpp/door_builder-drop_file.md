# `door_builder::drop_file` (C++20)

Select a native caller record or search directory.

## Synopsis

```cpp
door_builder& drop_file(std::string_view path);
```

## Description

This clears forced local mode. A launcher-supplied `BBSDEV_DRP` still takes
precedence. The path may identify a file or a directory for native discovery. The
maximum is 59 bytes before the terminator. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid. The launcher must also pass any inherited
socket or handle.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

An empty path, embedded NUL or excessive length reports `errc::invalid_argument`
during preparation. Non-ASCII Windows paths report `errc::encoding`. A structurally
valid path can still fail during native startup.

## Example

```cpp
auto cfg = opendoors::door::builder().drop_file("node3/door.sys");
```

## See also

[`door_builder::local`](door_builder-local.md),
[`door_builder::node`](door_builder-node.md),
[`door_builder::parse_args`](door_builder-parse_args.md),
[`door_builder::open`](door_builder-open.md),
[`od_init`](../api/od_init.md),
[C++ exceptions](index.md#errors)
