# Session lifecycle

OpenDoors separates settings which must be supplied before startup from state
which is discovered while the door is running. A typical program performs the
following operations:

1. Set program identity and any initialization options in
   [`od_control`](../reference/control/index.md).
2. Parse the standard command line with
   [`od_parse_cmd_line()`](../reference/api/od_parse_cmd_line.md).
3. Call [`od_init()`](../reference/api/od_init.md).
4. Perform input and output through the OpenDoors API.
5. Call [`od_kernel()`](../reference/api/od_kernel.md) during long periods in
   which no other API function is called.
6. Test [`od_carrier()`](../reference/api/od_carrier.md) when the application
   needs explicit connection-state handling.
7. Finish with [`od_exit()`](../reference/api/od_exit.md).

Most API calls initialize OpenDoors automatically. That convenience is useful
for small programs, but it also means that changing initialization settings
after an arbitrary API call may be too late. Set them first and initialize
explicitly.

Only one application thread may use the ordinary C API at a time. If several threads
share a session, use the same lock for every call and every access to
[`od_control`](../reference/control/index.md) or other public globals. Hold
the lock through the entire call, including any waits, and until you finish
using any pointer the call returns.

Another thread may take over between calls. See the
[Windows guide](windows.md#threads-and-serialized-api-access) for locking
and callback rules, including restrictions on the GUI frame thread.

On Unix, OpenDoors normally blocks `SIGHUP` at startup and checks for a
pending signal to detect a standard I/O disconnect. [Shutdown](../reference/api/od_exit.md)
undoes a block introduced by the session on the thread running shutdown.
A lock alone cannot control which thread receives a signal.

**Threaded Unix applications** should set
[`DIS_SIGHUP`](../reference/constants/session.md#dis_sighup) before any call
that can initialize OpenDoors and arrange signal delivery themselves.
[`od_notify_hangup()`](../reference/api/od_notify_hangup.md) is the exception
to the locking rule. A signal handler or listener thread can call it directly
even during a blocking OpenDoors call. The next standard I/O carrier check
observes the disconnect.

[`od_kernel()`](../reference/api/od_kernel.md) services time limits, connection
status, local function keys, and other housekeeping. Blocking OpenDoors input
and timed-wait functions invoke it as needed. A program which spends a long
time computing or has nothing to wait for should call it periodically, using
[`od_sleep()`](../reference/api/od_sleep.md) between calls when it should also
yield processor time.

[`od_exit()`](../reference/api/od_exit.md) performs the library shutdown work,
including connection and door information handling. Do not substitute the C
library's `exit()` where an orderly OpenDoors shutdown is required.

Each loaded OpenDoors instance supports one session. When
[`od_exit()`](../reference/api/od_exit.md) has completed, including when
[`od_noexit`](../reference/control/customization.md#od_noexit) lets the host
process continue, the library cannot be initialized again. The host may
still directly inspect
[`od_control`](../reference/control/index.md). Use
[`od_window_remove()`](../reference/api/od_window_remove.md) to release any
remaining window handles without restoring the screen. Perform all other
work without calling OpenDoors.
