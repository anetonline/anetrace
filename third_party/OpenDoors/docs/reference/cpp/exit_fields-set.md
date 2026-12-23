# `exit_fields::set` (C++20)

Set a control field just before writeback.

## Synopsis

```cpp
template<class Tag, class V>
    requires (Tag::permissions == detail::access::both)
void set(Tag tag, const V& value);
```

## Description

Use the borrowed `exit_fields&` only inside `hooks::before_exit`. Only `both` fields
can be changed here. The record uses strict text conversion. The active drop format
determines which fields reach disk. Use `finish` or `run` to check the subsequent
shutdown.

## Return value

Returns `void` on success.

## Errors

Invalid lengths, embedded NULs, out-of-range numbers and incorrect message
conversions report `errc::invalid_argument`. Strict encoding failures report
`errc::encoding`.

## Example

Use `opendoors` names before opening the door.

```cpp
hooks h;
h.before_exit = [](exit_fields& record) {
    record.set(fields::user_comment, "Completed orientation");
};
auto builder = door::builder().callbacks(h);
```

## See also

[Field catalogue](fields.md),
[`exit_fields::get`](exit_fields-get.md),
[`door_builder::callbacks`](door_builder-callbacks.md),
[`door::finish`](door-finish.md),
[C++ exceptions](index.md#errors)
