# `startup_fields::custom` (C++20)

Mark a manually populated launcher record as a custom format.

## Synopsis

```cpp
void custom();
```

## Description

Call this in `hooks::no_file` after supplying the required fields. It sets
`info_type` to `drop_format::custom`. Your application is responsible for reading
the custom file and persisting any changes. If you only need a local session, set
`force_local` instead.

## Return value

Returns `void` on success.

## Errors

The assignment performs no validation. Leaving startup without usable launcher data
or local mode can cause native startup to terminate the process.

## Example

Use `opendoors` names before opening the door.

```cpp
hooks h;
h.no_file = [](startup_fields& record) {
    // Other connection and session fields have already been supplied.
    record.set(fields::user_name, "Guest");
    record.custom();
};
auto builder = door::builder().callbacks(h);
```

## See also

[`startup_fields::set`](startup_fields-set.md),
[`door_builder::callbacks`](door_builder-callbacks.md),
[`door_builder::local`](door_builder-local.md),
[C++ exceptions](index.md#errors)
