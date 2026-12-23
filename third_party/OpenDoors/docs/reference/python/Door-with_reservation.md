# `Door.with_reservation` (Python)

Acquire a named reservation for a short shared-file operation.

## Synopsis

```python
door.with_reservation(
    name: str,
    work: Callable[[], T],
    timeout: timedelta = timedelta()
) -> T
```

## Description

Configure `registry` with the same path for every cooperating node. Use 1–31 printable
ASCII bytes for the case-sensitive name. Distinct resources may proceed independently.
V6 allows one outstanding request per session. Local sessions share one identity. See
[multi-node operation](../../guides/multinode.md#named-reservations).

Pass a synchronous zero-argument callable. Calls back into the door raise
`OwnershipError`. A returned generator or coroutine would run after release. Omitting
`timeout` tries once. Pass a nonnegative `timedelta`. Finite waits round up to whole
milliseconds. The maximum is 4,294,967,294 ms. The timeout bounds ticket waiting. It
cannot interrupt a blocking filesystem call and does not bound work after acquisition.
Prompt before requesting the ticket. Flush and close files before release.

## Return value

The value returned by `work()` after successful release.

## Errors

An invalid name reports `ValueError`. An expired wait reports `TimeoutError` and
triggers cancellation. An unconfigured registry, a second ticket or a synchronization
error can prevent acquisition. If work and release both fail, an exception group
preserves the work error first.

## Example

Read a score file with a two-second acquisition budget and a configured registry.

```python
from datetime import timedelta

from pathlib import Path

scores = door.with_reservation(
    "Scores", Path("scores.txt").read_bytes, timedelta(seconds=2)
)
door.println(f"Read {len(scores)} bytes")
```

## See also

[`Door`](Door.md),
[`Door.log`](Door-log.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[Python exceptions](index.md#ownership-and-errors)
