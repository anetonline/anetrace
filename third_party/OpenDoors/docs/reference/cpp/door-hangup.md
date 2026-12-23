# `door::hangup` (C++20)

End the session and request disconnection.

## Synopsis

```cpp
void hangup();
void hangup(int status);
```

## Description

Pass an explicit status for the native shutdown and log record. The
no-argument form uses zero. Both forms return control to the application.

Choose this only when the launcher should disconnect the caller. For a normal menu
exit, call `finish()`. The request is passed to the native shutdown path. Actual
disconnection depends on the transport. Repeated cleanup has no effect.

## Return value

Returns `void` on success.

## Errors

A native shutdown error reports `errc::native`.

## Example

```cpp
door.print("Disconnect? [YN] ");
if (door.answer("YN") == 'Y') {
    door.hangup();
    return;
}
```

## See also

[`door::finish`](door-finish.md),
[`door::connection`](door-connection.md),
[`od_exit`](../api/od_exit.md),
[C++ exceptions](index.md#errors)
