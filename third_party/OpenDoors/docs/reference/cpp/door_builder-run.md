# `door_builder::run` (C++20)

Run one application with checked shutdown.

## Synopsis

```cpp
template<class F>
auto run(F&& work) const;
```

## Description

Use one session per process. Validation precedes the native initialization claim.
After that claim, even failed startup uses the only attempt. Some fatal V6 startup
errors exit the process directly. The callable receives an `opendoors::door&` and runs
synchronously. `run` calls `finish` on return and on exception. Do not return pointers
or views into the session.

## Return value

The callable result by value after successful cleanup, or `void` for a void callable.

## Errors

An opening exception prevents the call. A single exception propagates. If application
and shutdown both throw, `cleanup_error` holds both exception pointers.

## Example

```cpp
auto cfg = opendoors::door::builder().program("Quiz", "1");
auto name = cfg.run([](opendoors::door& d) {
    d.println("Welcome");
    return d.user().name;
});
```

## See also

[`door_builder::open`](door_builder-open.md),
[`door::finish`](door-finish.md),
[`cleanup_error::application`](cleanup_error-application.md),
[`od_exit`](../api/od_exit.md),
[C++ exceptions](index.md#errors)
