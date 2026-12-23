# `door::set` (C++20)

Replace a writable field during a session.

## Synopsis

```cpp
template<class Tag, class V>
    requires (Tag::permissions == detail::access::both || Tag::permissions == detail::access::live)
void set(Tag tag, const V& value);
```

## Description

Choose a `both` or `live` tag. For an array, read a copy and supply the full
replacement. Validation covers every element before any field changes. The session
keeps its own storage for prompts. Writes change the in-memory record. Only fields
supported by the active drop format can be written back at exit.

For a running clock use `set_time_remaining` or `set_inactivity`.

## Return value

Returns `void` on success.

## Errors

Invalid lengths, embedded NULs, out-of-range numbers and incorrect message
conversions report `errc::invalid_argument`. Strict encoding failures report
`errc::encoding`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto names = d.get(fields::day);
names[0] = "Sun";
d.set(fields::day, names);
```

## See also

[Field catalogue](fields.md),
[`door::get`](door-get.md),
[`door_builder::set`](door_builder-set.md),
[`door::set_inactivity`](door-set_inactivity.md),
[`door::set_time_remaining`](door-set_time_remaining.md),
[C++ exceptions](index.md#errors)
