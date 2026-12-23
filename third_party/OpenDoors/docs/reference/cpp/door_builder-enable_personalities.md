# `door_builder::enable_personalities` (C++20)

Select a built-in operator layout and enable personality selection.

## Synopsis

```cpp
door_builder& enable_personalities(personality initial = personality::standard);
```

## Description

On Windows console builds, choose `personality::standard` (default), `one_row`,
`pcboard`, `remote_access` or `wildcat`. This installs the selection component for
configuration and command-line processing. A launcher can change the initial choice.
The layout controls operator rows and keys.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

Other builds report `errc::unsupported` when this setting is applied.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().enable_personalities(personality::one_row);
```

## See also

[`door_builder::add_personality`](door_builder-add_personality.md),
[`door::set_personality`](door-set_personality.md),
[`door::set_status_line`](door-set_status_line.md),
[`od_set_personality`](../api/od_set_personality.md),
[C++ exceptions](index.md#errors)
