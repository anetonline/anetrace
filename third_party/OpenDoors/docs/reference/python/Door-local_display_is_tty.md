# `Door.local_display_is_tty` (Python)

Whether the local display is attached to a terminal.

## Synopsis

```python
door.local_display_is_tty: bool
```

## Description

Check the local display before deciding to use terminal-specific operator output.
Caller ANSI support and whether a remote transport is connected are independent.

## Return value

A Boolean sampled at the time of the call.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.local_display_is_tty:
    print("Local terminal attached")
```

## See also

[`Door.connection`](Door-connection.md),
[`Door.terminal`](Door-terminal.md),
[`od_local_display_is_tty`](../api/od_local_display_is_tty.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
