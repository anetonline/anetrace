# `Door.ansi` (Python)

Read or change the live ANSI setting.

## Synopsis

```python
door.ansi: bool
door.ansi = value
```

## Description

Assign a Boolean when you know the terminal’s ANSI support. It affects future display
operations. AVATAR and RIP remain independent. Use `autodetect()` to query an unknown
terminal.

## Return value

A Boolean reflecting the current setting.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.ansi:
    door.clear_screen()
```

## See also

[`Door.terminal`](Door-terminal.md),
[`Door.autodetect`](Door-autodetect.md),
[`od_autodetect`](../api/od_autodetect.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
