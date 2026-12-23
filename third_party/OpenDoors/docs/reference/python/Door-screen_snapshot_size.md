# `Door.screen_snapshot_size` (Python)

Bytes required for a complete native screen snapshot.

## Synopsis

```python
door.screen_snapshot_size: int
```

## Description

This is the native allocation size for a full session snapshot, including its header.
It depends on the effective dimensions. Python allocates the storage when you call
`save_screen()`.

## Return value

The required number of bytes as an integer.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.screen_snapshot_size < 65536:
    saved = door.save_screen()
```

## See also

[`Door.save_screen`](Door-save_screen.md),
[`Door.restore_screen`](Door-restore_screen.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
