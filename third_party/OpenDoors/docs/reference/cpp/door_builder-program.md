# `door_builder::program` (C++20)

Set the name and version shown by the door.

## Synopsis

```cpp
door_builder& program(std::string_view name, std::string_view version);
```

## Description

Pass a nonempty name and a version string. The version may be empty. Both values are
copied and converted from UTF-8 to CP437 when preparing the session. Each field has
room for 39 encoded bytes plus its terminator. Changing the encoding error policy
before startup also affects these fields.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

An empty name, embedded NUL or oversized field gives `errc::invalid_argument`. Strict
conversion gives `errc::encoding` for unrepresentable text. Validation leaves the
process unclaimed.

## Example

```cpp
auto cfg = opendoors::door::builder().program("Quiz", "2.1");
```

## See also

[`door_builder::errors`](door_builder-errors.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
