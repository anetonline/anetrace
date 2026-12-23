# `door::set_inactivity` (C++20)

Replace both idle timers for the active caller.

## Synopsis

```cpp
void set_inactivity(inactivity_policy value);
```

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Use the separate reset operation to record current
activity. Pass an empty policy `{}` to disable both.

## Return value

Returns `void` on success.

## Errors

An invalid policy reports `errc::invalid_argument`. An operation that triggers native
shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`. Time literals use `std::chrono_literals`.

```cpp
door.set_inactivity({5min, 30s});
```

## See also

[`door::inactivity`](door-inactivity.md),
[`door::reset_inactivity`](door-reset_inactivity.md),
[`door::drain_notifications`](door-drain_notifications.md),
[C++ exceptions](index.md#errors)
