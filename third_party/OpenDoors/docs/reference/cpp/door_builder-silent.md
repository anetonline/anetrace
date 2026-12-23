# `door_builder::silent` (C++20)

Suppress the name prompt and request silent presentation.

## Synopsis

```cpp
door_builder& silent(bool enabled = true);
```

## Description

This affects presentation only. It leaves the choice of caller record and transport
intact. A local program can still read keys and display text. Omit `enabled` for true.
Call with `false` to undo a previous setting.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

This setter cannot fail. It makes no native call.

## Example

```cpp
auto cfg = opendoors::door::builder().silent();
```

## See also

[`door_builder::local`](door_builder-local.md),
[`door_builder::parse_args`](door_builder-parse_args.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
