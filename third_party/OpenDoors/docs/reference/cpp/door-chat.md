# `door::chat` (C++20)

Enter native line-oriented chat with the operator.

## Synopsis

```cpp
void chat();
```

## Description

Chat uses the local and remote input streams and displays both participants’ text.
The operator can end chat with Escape. A caller’s Escape does not end it. The
session invokes any installed chat callbacks. Use `page_sysop` to request the
operator’s attention.

## Return value

Returns `void` on success.

## Errors

Finish a partial decoded key or deliberately discard it with
[`clear_input`](door-clear_input.md) first. Pending decoded input reports
`errc::unsupported`. A callback exception can be rethrown to the owner.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.chat();
```

## See also

[`door::page_sysop`](door-page_sysop.md),
[`door_builder::callbacks`](door_builder-callbacks.md),
[`door::drain_notifications`](door-drain_notifications.md),
[`od_chat`](../api/od_chat.md),
[C++ exceptions](index.md#errors)
