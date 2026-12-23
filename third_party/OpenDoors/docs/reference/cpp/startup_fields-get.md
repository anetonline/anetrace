# `startup_fields::get` (C++20)

Read a control field while handling a missing door information file.

## Synopsis

```cpp
template<class Tag>
auto get(Tag) const;
```

## Description

Use the borrowed `startup_fields&` only inside `hooks::no_file`. The record may be
only partly populated. Use these values as defaults when supplying your own launcher
information.

## Return value

An owned value of the type listed in the [field catalogue](fields.md). Text is
UTF-8.

## Errors

These reads always use strict decoding. Invalid UTF-8 reports `errc::encoding`. An
uncaught callback exception is saved for the owner.

## Example

Use `opendoors` names before opening the door.

```cpp
hooks h;
h.no_file = [](startup_fields& record) {
    if (record.get(fields::node) == 0)
        record.set(fields::node, 1);
    record.set(fields::force_local, true);
};
auto builder = door::builder().callbacks(h);
```

## See also

[Field catalogue](fields.md),
[`startup_fields::set`](startup_fields-set.md),
[`door_builder::callbacks`](door_builder-callbacks.md),
[C++ exceptions](index.md#errors)
