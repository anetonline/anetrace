# `Door.save_local_screen` (Python)

Capture the legacy local window, up to 80 by 25.

## Synopsis

```python
door.save_local_screen() -> LocalScreen
```

Related types · [`LocalScreen`](types.md#localscreen)

## Description

Capture local rows, cursor and attribute. The operator display can omit caller text
or contain private text. Choose `save_screen()` to capture the caller’s complete
display.

## Return value

The current `LocalScreen` value.

## Errors

The window must span columns 0–79 with at most 25 rows. Incompatible windows raise
`ValueError`. Capture failures can raise `NativeError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Connection

if door.connection is Connection.LOCAL:
    saved = door.save_local_screen()
    door.restore_local_screen(saved)
```

## See also

[`Door.save_screen`](Door-save_screen.md),
[`Door.restore_local_screen`](Door-restore_local_screen.md),
[`od_save_screen`](../api/od_save_screen.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
