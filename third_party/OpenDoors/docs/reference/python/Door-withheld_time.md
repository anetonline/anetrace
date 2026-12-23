# `Door.withheld_time` (Python)

Time kept back by the maximum session limit.

## Synopsis

```python
door.withheld_time: timedelta
```

## Description

A session cap can keep minutes out of the caller’s active balance. V6 restores them
before the shutdown hook and any drop-file rewrite. Use `time_remaining` to decide
how much play time is available now.

## Return value

A `datetime.timedelta`.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.withheld_time:
    door.println("Time has been reserved for the BBS.")
```

## See also

[`Door.time_remaining`](Door-time_remaining.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
