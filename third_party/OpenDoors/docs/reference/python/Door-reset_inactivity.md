# `Door.reset_inactivity` (Python)

Start a new idle interval and rearm the warning.

## Synopsis

```python
door.reset_inactivity() -> None
```

## Description

Use this after meaningful protocol progress. The current time becomes the last
activity time. The configured policy, session minutes, queued keys and current I/O
deadlines are unchanged. Resetting the timer does not enable disabled checks or
reverse a shutdown already in progress.

## Return value

Returns `None` on success.

## Errors

An unavailable native input queue can report `NativeError`. An operation that triggers
native shutdown reports `SessionEnded`.

## Example

During a remote transfer with unsolicited output suppressed, allow one second
for the peer to acknowledge the block. Only an ACK (0x06) counts as progress.

```python
from datetime import timedelta

if door.read_raw(1, timedelta(seconds=1)) == b"\x06":
    door.reset_inactivity()
```

## See also

[`Door.inactivity`](Door-inactivity.md),
[`Door.read_raw`](Door-read_raw.md),
[`Door.poll`](Door-poll.md),
[`od_reset_inactivity`](../api/od_reset_inactivity.md),
[Python exceptions](index.md#ownership-and-errors)
