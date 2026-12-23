# `Door` (Python)

Configure a single-use session context manager.

## Synopsis

```python
Door(
    *,
    name: str = 'Door',
    version: str = '',
    local: bool = False,
    silent: bool = False,
    drop: str | os.PathLike[str] | None = None,
    node: int | None = None,
    max_time: timedelta = timedelta(),
    errors: Literal["strict", "replace"] = 'strict',
    encoding: Encoding | None = None,
    telnet_binary: TelnetBinary | None = None,
    log_file: str | os.PathLike[str] | None = None,
    registry: str | os.PathLike[str] | None = None,
    notifications: bool = False,
    **options
) -> Door
```

## Description

All arguments are keyword-only. Both constructors also accept [advanced startup options](startup.md). See [configuration
fields](index.md#door-configuration) for path limits, encoding policies and service
switches. Supply actual booleans for `local`, `silent` and `notifications`.
`local=True` conflicts with an explicit `drop`. Pass a whole-minute `max_time` through
24 hours. Zero removes the cap. `node` is a default from 1 to 65535. Use native path
bytes on Unix and ASCII paths on Windows. Embedded NULs are invalid.

Construction does not initialize the native library. Enter the context once on the
application thread. Use one session per process. Validation precedes the native
initialization claim. After that claim, even failed startup uses the only attempt.
Some fatal V6 startup errors exit the process directly. Never share the instance
across a fork, copy it, pickle it or open a second session in a subinterpreter.

## Return value

A `Door`. Entering the context returns that same object. Leaving calls `close()` even
if the body raised.

## Errors

Bad types and invalid combinations raise `TypeError` or `ValueError`. Path and text
conversion can fail at entry. A reused context raises `OwnershipError`. A failed entry
leaves that context used. If body and shutdown both fail, the exception group places
the body exception first.

## Example

```python
from datetime import timedelta

from opendoors import Door

with Door(name="Quiz", version="1", local=True, silent=True,
          max_time=timedelta(minutes=20)) as door:
    door.println(f"Welcome, {door.user.name}!")
```

## See also

[`Door.from_args`](Door-from_args.md),
[`Door.close`](Door-close.md),
[`Door.hangup`](Door-hangup.md),
[`od_init`](../api/od_init.md),
[`od_exit`](../api/od_exit.md),
[Python exceptions](index.md#ownership-and-errors)
