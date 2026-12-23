# `door::set_eight_bit` (C++20)

Override the current caller’s eight-bit capability.

## Synopsis

```cpp
void set_eight_bit(bool enabled);
```

## Description

Use this after checking the actual link when launcher information is incomplete. The
call changes the capability recorded by OpenDoors. It does not negotiate Telnet
options or change the terminal encoding.

## Return value

Returns `void` on success.

## Errors

A failed native update throws `opendoors::error`. Using the door after shutdown
reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
if (!d.eight_bit())
    d.set_eight_bit(true);
```

## See also

[`door::eight_bit`](door-eight_bit.md),
[`door_builder::eight_bit`](door_builder-eight_bit.md),
[`od_set_user_8bit`](../api/od_set_user_8bit.md),
[C++ exceptions](index.md#errors)
