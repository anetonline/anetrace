# `Door.logging_enabled` (Python)

Policy for future log entries.

## Synopsis

```python
door.logging_enabled: bool
door.logging_enabled = value
```

## Description

Assign a Boolean to suppress or resume entries. Disabling leaves an existing stream
open. An enabled policy does not imply that a log file has been opened. Call
`open_log()` to open one explicitly.

## Return value

A Boolean reflecting the current setting.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.logging_enabled:
    door.open_log()
    door.log("Game started")
```

## See also

[`Door.open_log`](Door-open_log.md),
[`od_log_open`](../api/od_log_open.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
