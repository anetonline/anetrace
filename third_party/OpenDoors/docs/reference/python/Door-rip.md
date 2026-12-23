# `Door.rip` (Python)

Read or change the live RIP setting.

## Synopsis

```python
door.rip: bool
door.rip = value
```

## Description

Read or override the RIP capability reported by the launcher. Changing this flag
leaves the stored version, framing and other graphics flags unchanged.

## Return value

A Boolean reflecting the current setting.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.rip:
    print(door.terminal.rip_version)
```

## See also

[`Door.terminal`](Door-terminal.md),
[`Door.autodetect`](Door-autodetect.md),
[`od_autodetect`](../api/od_autodetect.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
