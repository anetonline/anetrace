# `Door.reservation` (Python)

Acquire a named ticket before entering the protected block.

## Synopsis

```python
door.reservation(name: str, timeout: timedelta | None = None) -> AbstractContextManager[None]
```

## Description

Use a common registry and identical case-sensitive name on cooperating nodes. Entry
waits for acquisition. Omit the timeout to wait indefinitely or pass zero for one
scan. Keep the block short. Nest file contexts inside it to close them before
release.

## Return value

A context manager yielding `None` after acquiring the reservation.

## Errors

A finite wait can raise `TimeoutError` before entering the block. Entry and release
can report registry failures. A body error and release error are grouped.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from datetime import timedelta

with door.reservation("scores", timedelta(seconds=2)):
    with open("scores.dat", "ab") as scores:
        scores.write(b"1\n")
```

## See also

[`Door.log`](Door-log.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
