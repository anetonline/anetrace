# `Door.time_remaining` (Python)

Read or assign the live session balance.

## Synopsis

```python
door.time_remaining: timedelta | TimeRemaining
door.time_remaining = duration  # timedelta
```

## Description

The cooperative kernel updates the native counter. Poll first after lengthy
computation. A counter saturated at 32767 cannot distinguish unlimited time from a
distant deadline. A smaller balance is finite. Negative native values read as zero.

Assign a `timedelta` to set the balance. Use whole minutes from zero through 32766,
leaving room for any startup deduction. If the launcher granted 90 minutes and the
door withheld 30, a balance of 5 can be written back as 35 to an eligible legacy
record. DOOR32.SYS and BBSDEV.DRP stay unchanged. A live zero balance means no time
left. A zero startup cap removes the cap.

## Return value

A `timedelta` or `TimeRemaining.AT_MAXIMUM`.

## Errors

A non-duration raises `TypeError`. An invalid balance reports `ValueError`. An
operation that triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
from datetime import timedelta

from opendoors import TimeRemaining

left = door.time_remaining
if left is not TimeRemaining.AT_MAXIMUM and left < timedelta(minutes=2):
    door.println("Finish this round")
```

## See also

[`Door.poll`](Door-poll.md),
[`Door.inactivity`](Door-inactivity.md),
[`od_kernel`](../api/od_kernel.md),
[Python exceptions](index.md#ownership-and-errors)
