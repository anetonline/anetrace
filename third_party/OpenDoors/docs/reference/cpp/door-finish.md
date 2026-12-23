# `door::finish` (C++20)

End the session and return the connected caller to the BBS.

## Synopsis

```cpp
void finish();
void finish(int status);
```

## Description

Pass an explicit status for the native shutdown and log record. The
no-argument form uses zero. Both forms return control to the application.

Use checked shutdown to observe errors writing back eligible legacy caller records.
DOOR32.SYS and BBSDEV.DRP remain unchanged. Native shutdown is permanent even when it
reports an error. Close guards first to check for cleanup errors. Repeated
shutdown is harmless. The destructor suppresses errors.

## Return value

Returns `void` on success.

## Errors

A native shutdown diagnostic becomes `errc::native`.

## Example

Use an owning variable so shutdown errors can propagate.

```cpp
auto d = opendoors::door::builder().local().silent().open();
d.println("Goodbye");
d.finish();
```

## See also

[`door::hangup`](door-hangup.md),
[`door_builder::run`](door_builder-run.md),
[`od_exit`](../api/od_exit.md),
[C++ exceptions](index.md#errors)
