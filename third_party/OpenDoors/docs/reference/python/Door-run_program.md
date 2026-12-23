# `Door.run_program` (Python)

Run a program with literal arguments and return the native exit status.

## Synopsis

```python
door.run_program(
    path: Path, args: Sequence[str] = (), *, env: Mapping[str, str] | None = None,
    arg0: str | None = None
) -> int
```

## Description

Prefer an absolute path. Pass literal arguments without extra quoting. Override
argument zero with `arg0`. Omitting `env` inherits the environment. An explicit
mapping replaces it, including an empty mapping. V6 suspends and restores resources
and clears stale input. Windows narrows the status to signed 16 bits and cannot
distinguish a narrowed minus one from failure.

## Return value

The child status as an integer. A nonzero exit is a valid result.

## Errors

Invalid arguments or unfinished decoded input can prevent launch. A failed launch
raises `OSError` or `NativeError`. V6 suspends communications while waiting.
A socket session can end when the native library tries to resume it, even
if the child ran successfully. In that case expect `SessionEnded` and avoid
further caller I/O. Use [launch_program](Door-launch_program.md) if the
door does not need to wait for the child.

## Example

Run a report in a local session and display its exit status.

```python
import sys

from opendoors import Connection

if door.connection is Connection.LOCAL:
    status = door.run_program(sys.executable, ["-c", "print(42)"])
    door.println(f"Report returned {status}")
```

## See also

[`Door.launch_program`](Door-launch_program.md),
[`Door.spawn_freeze_time`](Door-spawn_freeze_time.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
