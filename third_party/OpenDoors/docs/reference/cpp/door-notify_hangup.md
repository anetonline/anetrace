# `door::notify_hangup` (C++20)

Report a Unix standard I/O disconnect from another thread.

## Synopsis

```cpp
static void notify_hangup() noexcept;
```

## Description

On Unix, set `feature::sighup` in [`fields::disable`](fields.md) on the
builder when the application manages `SIGHUP`. Assigning this field replaces
the entire mask. Include `feature::info_file` for local mode and
`feature::name_prompt` for silent mode if those options are in use.
A signal handler or listener thread may call this static method without
taking the application's session lock.

The next standard I/O carrier check observes the disconnect. Repeated reports
are harmless. The report cannot be cleared and does not wake a blocked system
call. This also applies to forced-local sessions using standard I/O with a
nonzero baud rate. Socket carrier checks are unaffected.

## Return value

None.

## Errors

This function cannot throw.

## Example

Install the handler before opening the door. This example assumes `SIGHUP`
is unblocked on a receiving thread.

```cpp
#include <opendoors.hpp>
#include <csignal>

void on_hangup(int) {
    opendoors::door::notify_hangup();
}

void run() {
    using namespace opendoors;
    if (std::signal(SIGHUP, on_hangup) == SIG_ERR)
        return;
    auto d = door::builder().set(fields::disable, disabled_features{feature::sighup}).open();
    // Run the session here.
}
```

## See also

[`door::connection`](door-connection.md),
[`od_notify_hangup()`](../api/od_notify_hangup.md)
