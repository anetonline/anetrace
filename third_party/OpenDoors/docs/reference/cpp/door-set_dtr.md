# `door::set_dtr` (C++20)

Raise or lower Data Terminal Ready on the remote connection.

## Synopsis

```cpp
void set_dtr(bool raised);
```

## Description

Pass `true` to raise DTR. Lowering it can disconnect a modem and closes a socket.
Carrier loss can end the session. Use `hangup` for normal disconnection and
shutdown. See the native reference before attempting to keep the session alive
across calls.

## Return value

Returns `void` on success.

## Errors

Local mode has no remote device. Socket connections cannot raise DTR. Door32 and
standard I/O lack this operation. Driver and unsupported-operation failures throw
`opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
// On a serial modem connection, assert DTR.
d.set_dtr(true);
```

## See also

[`door::connection`](door-connection.md),
[`door::hangup`](door-hangup.md),
[`od_set_dtr`](../api/od_set_dtr.md),
[C++ exceptions](index.md#errors)
