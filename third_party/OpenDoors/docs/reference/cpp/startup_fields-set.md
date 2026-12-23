# `startup_fields::set` (C++20)

Set a control field while handling a missing door information file.

## Synopsis

```cpp
template<class Tag, class V>
    requires (Tag::permissions == detail::access::both || Tag::permissions == detail::access::startup)
void set(Tag tag, const V& value);
```

## Description

Use the borrowed `startup_fields&` only inside `hooks::no_file`. Choose a `startup`
or `both` field. Text uses strict CP437 conversion. Select local mode with
`force_local`, or supply a complete custom record and call `custom`.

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
h.no_file = [](startup_fields& record) {
    record.set(fields::force_local, true);
};
auto builder = door::builder().callbacks(h);
```

## See also

[Field catalogue](fields.md),
[`startup_fields::get`](startup_fields-get.md),
[`door_builder::callbacks`](door_builder-callbacks.md),
[`startup_fields::custom`](startup_fields-custom.md),
[C++ exceptions](index.md#errors)
