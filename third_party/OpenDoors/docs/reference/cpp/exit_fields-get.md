# `exit_fields::get` (C++20)

Read a control field just before writeback.

## Synopsis

```cpp
template<class Tag>
auto get(Tag) const;
```

## Description

Use the borrowed `exit_fields&` only inside `hooks::before_exit`. Read final values
through this reference while the session is shutting down. Copy values you need for
later use.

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
h.before_exit = [](exit_fields& record) {
    auto visits = record.get(fields::user_numcalls);
    if (visits == 1) record.set(fields::user_comment, "First visit");
};
auto builder = door::builder().callbacks(h);
```

## See also

[Field catalogue](fields.md),
[`exit_fields::set`](exit_fields-set.md),
[`door_builder::callbacks`](door_builder-callbacks.md),
[C++ exceptions](index.md#errors)
