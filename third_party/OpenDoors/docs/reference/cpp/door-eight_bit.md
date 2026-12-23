# `door::eight_bit` (C++20)

Read the caller’s eight-bit character capability.

## Synopsis

```cpp
bool eight_bit() const;
```

## Description

The initial value is false unless set explicitly or supplied by the launcher. BBSDEV
enables eight-bit mode. This flag is independent of ANSI support, character
conversion and Telnet BINARY negotiation.

## Return value

`true` when the session considers the caller able to receive all eight bits of a
character.

## Errors

Using the door after shutdown reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.repeat(d.eight_bit() ? U'─' : U'-', 40);
```

## See also

[`door::set_eight_bit`](door-set_eight_bit.md),
[`door_builder::eight_bit`](door_builder-eight_bit.md),
[`door::telnet_status`](door-telnet_status.md),
[`od_get_user_8bit`](../api/od_get_user_8bit.md),
[C++ exceptions](index.md#errors)
