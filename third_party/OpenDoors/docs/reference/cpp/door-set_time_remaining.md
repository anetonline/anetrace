# `door::set_time_remaining` (C++20)

Replace the live minute counter.

## Synopsis

```cpp
void set_time_remaining(std::chrono::minutes value);
```

## Description

Use whole minutes from zero through 32766, leaving room for any startup deduction. If
the launcher granted 90 minutes and the door withheld 30, a balance of 5 can be
written back as 35 to an eligible legacy record. DOOR32.SYS and BBSDEV.DRP stay
unchanged. A live zero balance means no time left. A zero startup cap removes the cap.
This replaces the current balance rather than adding a duration. Check the current
value first if enforcing a smaller limit.

## Return value

Returns `void` on success.

## Errors

An invalid balance reports `errc::invalid_argument`. An operation that triggers native
shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`. Time literals use `std::chrono_literals`.

```cpp
door.set_time_remaining(5min);
```

## See also

[`door::time_remaining`](door-time_remaining.md),
[`door::reset_inactivity`](door-reset_inactivity.md),
[`od_exit`](../api/od_exit.md),
[C++ exceptions](index.md#errors)
