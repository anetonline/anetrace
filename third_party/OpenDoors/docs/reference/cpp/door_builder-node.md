# `door_builder::node` (C++20)

Supply the default BBS node number.

## Synopsis

```cpp
door_builder& node(int value);
```

## Description

Use 1 through 65535. Leave the option unset for native discovery. Launcher data may
override the default. Read the system snapshot after startup for the actual node
before selecting per-node files.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

Opening the door reports `errc::invalid_argument` for an invalid value. Correct the
setting before native startup.

## Example

```cpp
auto cfg = opendoors::door::builder().node(3);
```

## See also

[`door::system`](door-system.md),
[`door_builder::registry`](door_builder-registry.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
