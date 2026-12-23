# `Door.force_status_update` (Python)

Refresh the Windows operator status immediately.

## Synopsis

```python
door.force_status_update() -> None
```

## Description

Reselect the active display and call the static Windows update helper immediately.
This can invoke a personality handler. Check for callback failures afterwards.

## Return value

Returns `None` on success.

## Errors

Requires static Windows console helpers. Other builds raise `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import PersonalityContext

if PersonalityContext.has_console_helpers():
    door.force_status_update()
    door.check_callbacks()
```

## See also

[`Door.request_status_redraw`](Door-request_status_redraw.md),
[`Door.poll`](Door-poll.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
