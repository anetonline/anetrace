# `Door.poll` (Python)

Service the cooperative kernel during application work.

## Synopsis

```python
door.poll() -> None
```

## Description

Call periodically when calculations or other work keep the door away from normal input
and output for about a second. The kernel processes carrier checks, elapsed time, idle
warnings and pending operator commands. It may collect input without returning a key.
For keyboard polling use the event reader. Use the thread and process that entered the
context. Reentry, a closed owner or a different thread raises `OwnershipError`.

## Return value

Returns `None` on success.

## Errors

Carrier loss, a time limit or an operator action can end the session during the call.
Stop normal work on `SessionEnded`. A generic shutdown does not identify the cause.

## Example

`door` is inside its `with` block.

```python
for batch in range(10):
    door.poll()
    # Process one bounded batch of records.
```

## See also

[`Door.sleep`](Door-sleep.md),
[`Door.read_event`](Door-read_event.md),
[`Door.drain_notifications`](Door-drain_notifications.md),
[`od_kernel`](../api/od_kernel.md),
[Python exceptions](index.md#ownership-and-errors)
