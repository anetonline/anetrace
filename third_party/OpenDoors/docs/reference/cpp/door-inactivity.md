# `door::inactivity` (C++20)

Inspect the active idle policy.

## Synopsis

```cpp
inactivity_policy inactivity() const;
```

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Read again after making changes. Modifying the
returned copy leaves the session unchanged.

## Return value

An `inactivity_policy` with `timeout` and `warning` in `std::chrono::seconds`.

## Errors

An operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`. Time literals use `std::chrono_literals`.

```cpp
auto saved = door.inactivity();
if (saved.timeout > 0s) door.println("Idle timer enabled");
```

## See also

[`door::reset_inactivity`](door-reset_inactivity.md),
[`door::time_remaining`](door-time_remaining.md),
[`door::set_inactivity`](door-set_inactivity.md),
[C++ exceptions](index.md#errors)
