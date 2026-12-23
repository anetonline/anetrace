# `Door.inactivity` (Python)

Inspect or replace the active idle policy.

## Synopsis

```python
door.inactivity: Inactivity
door.inactivity = policy  # Inactivity
```

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Assign an `Inactivity` value to change the settings.
Use `reset_inactivity()` to start a fresh interval.

## Return value

A frozen `Inactivity(timeout, warning)` with `timedelta` fields.

## Errors

Assigning another type raises `TypeError`. An invalid policy reports `ValueError`. An
operation that triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
from datetime import timedelta

from opendoors import Inactivity

door.inactivity = Inactivity(timedelta(minutes=5), timedelta(seconds=30))
```

## See also

[`Door.reset_inactivity`](Door-reset_inactivity.md),
[`Door.time_remaining`](Door-time_remaining.md),
[Python exceptions](index.md#ownership-and-errors)
