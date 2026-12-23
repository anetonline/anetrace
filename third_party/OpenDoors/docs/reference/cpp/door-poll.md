# `door::poll` (C++20)

Service the cooperative kernel during application work.

## Synopsis

```cpp
void poll();
```

## Description

Call periodically when calculations or other work keep the door away from normal input
and output for about a second. The kernel processes carrier checks, elapsed time, idle
warnings and pending operator commands. It may collect input without returning a key.
For keyboard polling use the event reader.

## Return value

Returns `void` on success.

## Errors

Carrier loss, a time limit or an operator action can end the session during the call.
Stop normal work on `errc::session_ended`. A generic shutdown does not identify the
cause.

## Example

`door` is an active `opendoors::door&`.

```cpp
for (int batch = 0; batch < 10; ++batch) {
    door.poll();
    // Process one bounded batch of records.
}
```

## See also

[`door::sleep`](door-sleep.md),
[`door::read_event_for`](door-read_event_for.md),
[`door::drain_notifications`](door-drain_notifications.md),
[`od_kernel`](../api/od_kernel.md),
[C++ exceptions](index.md#errors)
