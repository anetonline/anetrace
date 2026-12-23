# `Door.sleep` (Python)

Pause while continuing to service the session.

## Synopsis

```python
door.sleep(duration: timedelta) -> None
```

## Description

Pass a nonnegative `timedelta`. Finite waits round up to whole milliseconds. The
maximum is 4,294,967,294 ms. A zero delay still services the kernel. Longer sleeps are
broken into short waits with periodic polling. Pending operator activity and
scheduling can extend elapsed wall time. This operation does not consume a key or
reset the caller’s idle timer.

## Return value

Returns `None` on success.

## Errors

Invalid or excessive delays report `ValueError`. Passing `None` raises `TypeError`. An
operation that triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
from datetime import timedelta

door.println("Get ready")
door.sleep(timedelta(milliseconds=500))
door.println("Go!")
```

## See also

[`Door.poll`](Door-poll.md),
[`Door.read_event`](Door-read_event.md),
[`od_sleep`](../api/od_sleep.md),
[`od_kernel`](../api/od_kernel.md),
[Python exceptions](index.md#ownership-and-errors)
