# `door_builder::inactivity` (C++20)

Set the idle timeout and advance warning used at startup.

## Synopsis

```cpp
door_builder& inactivity(inactivity_policy value);
```

## Description

The warning is time before expiry. Both values must be whole seconds from 0 through
32767 with warning at most timeout. Set both to zero to disable idle checks. Omitting
this setting keeps native defaults. The policy is validated before startup and applied
to the initialized session.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

Opening the door reports `errc::invalid_argument` for an invalid value. Correct the
setting before native startup.

## Example

Time literals use `std::chrono_literals`.

```cpp
auto cfg = opendoors::door::builder().inactivity({5min, 30s});
```

## See also

[`door::inactivity`](door-inactivity.md),
[`door::set_inactivity`](door-set_inactivity.md),
[`door::reset_inactivity`](door-reset_inactivity.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
