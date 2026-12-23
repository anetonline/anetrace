# `Door.notify_hangup` (Python)

Report a Unix standard I/O disconnect from another thread.

## Synopsis

```python
Door.notify_hangup() -> None
```

## Description

Pass `host_managed_sighup=True` to [`Door`](Door.md) before opening the
session. This static method can run on a Python listener thread while the
owner is in a native call. Python signal handlers run on the main interpreter
thread and can be delayed until that thread resumes executing Python.

The next standard I/O carrier check observes the disconnect. Repeated reports
are harmless. The report cannot be cleared and does not wake a blocked system
call. This also applies to forced-local sessions using standard I/O with a
nonzero baud rate. Socket carrier checks are unaffected.

## Return value

`None`.

## Errors

`Unsupported` on platforms without Unix signal support.

## Example

Block `SIGHUP` with `signal.pthread_sigmask` before starting any threads.
Keep it blocked on all threads. A listener thread can then use this function
to wait for one hangup.

```python
import signal
from opendoors import Door

def listen_for_hangup() -> None:
    signal.sigwait({signal.SIGHUP})
    Door.notify_hangup()
```

## See also

[`Door.connection`](Door-connection.md),
[`od_notify_hangup()`](../api/od_notify_hangup.md)
