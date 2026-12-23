# `door_builder::registry` (C++20)

Select the shared registry for named reservations.

## Synopsis

```cpp
door_builder& registry(std::string_view path);
```

## Description

Give every cooperating process the same path on a filesystem with coherent byte-range
locks. The registry identifies each remote node separately. All local sessions use one
identity. A duplicate active identity can prevent startup. Use native path bytes on
Unix and ASCII paths on Windows. Embedded NULs are invalid.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

The setter checks the path immediately. Invalid lengths or NULs report
`errc::invalid_argument`. Non-ASCII Windows paths report `errc::encoding`. Native
registration errors can consume the initialization attempt.

## Example

```cpp
auto cfg = opendoors::door::builder().registry("QUIZ.SYN");
```

## See also

[`door::reserve`](door-reserve.md),
[`door_builder::open`](door_builder-open.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[C++ exceptions](index.md#errors)
