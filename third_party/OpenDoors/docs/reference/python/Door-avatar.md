# `Door.avatar` (Python)

Read or change the live AVATAR setting.

## Synopsis

```python
door.avatar: bool
door.avatar = value
```

## Description

Assign a Boolean to control future AVATAR output. This flag is independent of ANSI.
The capability probe leaves it alone. Verify the client supports AVATAR before
enabling it.

## Return value

A Boolean reflecting the current setting.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.avatar:
    door.repeat("-", 30)
```

## See also

[`Door.terminal`](Door-terminal.md),
[`Door.autodetect`](Door-autodetect.md),
[`od_autodetect`](../api/od_autodetect.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
