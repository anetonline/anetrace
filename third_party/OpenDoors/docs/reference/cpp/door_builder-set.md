# `door_builder::set` (C++20)

Set a typed default for one control field.

## Synopsis

```cpp
template<class Tag, class V> requires (Tag::permissions != detail::access::read)
door_builder& set(Tag tag, const V& value);
```

## Description

Choose a writable tag from the [catalogue](fields.md). The builder checks and copies
the entire value immediately, using CP437 and the error policy in effect at this
call. Use the declared enum type for an enum field. Later changes to an argument
have no effect.

Startup and `both` fields are installed before initialization. Configuration and
launcher data can override them. Live fields are applied after native defaults. The
two inactivity fields update a single policy in seconds, validated when opening.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

Invalid lengths, embedded NULs, out-of-range numbers and incorrect message
conversions report `errc::invalid_argument`. Strict encoding failures report
`errc::encoding`.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder()
    .set(fields::okaytopage, paging::hours)
    .set(fields::pagestartmin, 480)
    .set(fields::pageendmin, 1200);
```

## See also

[Field catalogue](fields.md),
[`door::get`](door-get.md),
[`door::set`](door-set.md),
[`door_builder::inactivity`](door_builder-inactivity.md),
[C++ exceptions](index.md#errors)
