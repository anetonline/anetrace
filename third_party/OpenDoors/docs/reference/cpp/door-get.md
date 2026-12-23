# `door::get` (C++20)

Read a typed copy of one field from the current session.

## Synopsis

```cpp
template<class Tag>
auto get(Tag) const;
```

## Description

Pass a tag from the [field catalogue](fields.md), including a startup or read-only
tag. Consult the native field link for the drop formats that supply it. Read again
after an operation that might have changed the value.

## Return value

The tag determines the type. Text becomes a UTF-8 `std::string`, with an empty
string for a null prompt. Arrays become `std::array` values. The copy remains usable
after shutdown.

## Errors

Strict decoding of malformed UTF-8 reports `errc::encoding`. Using the door after shutdown
reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto address = d.get(fields::user_address);
for (const auto& line : address)
    if (!line.empty()) d.println(line);
```

## See also

[Field catalogue](fields.md),
[`door::set`](door-set.md),
[`door::user`](door-user.md),
[`exit_fields::get`](exit_fields-get.md),
[C++ exceptions](index.md#errors)
