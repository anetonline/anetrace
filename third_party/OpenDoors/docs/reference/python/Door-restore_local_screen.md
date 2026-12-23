# `Door.restore_local_screen` (Python)

Restore a legacy local snapshot.

## Synopsis

```python
door.restore_local_screen(screen: LocalScreen) -> None
```

Related types · [`LocalScreen`](types.md#localscreen)

## Description

**The caller can see restored local content.** Only restore private operator
information in local sessions. V6 retains bottom rows if fewer rows fit, adjusting
the cursor. Plain text reconstruction omits colors. The snapshot can be reused.

## Return value

Returns `None` on success.

## Errors

The window must span columns 0–79 and at most 25 rows. A display failure can leave a
partially restored screen.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Connection

if door.connection is Connection.LOCAL:
    screen = door.save_local_screen()
    door.clear_screen()
    door.restore_local_screen(screen)
```

## See also

[`Door.save_local_screen`](Door-save_local_screen.md),
[`Door.restore_screen`](Door-restore_screen.md),
[`od_restore_screen`](../api/od_restore_screen.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
