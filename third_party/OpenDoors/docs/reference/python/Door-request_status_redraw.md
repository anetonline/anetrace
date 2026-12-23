# `Door.request_status_redraw` (Python)

Schedule a full console redraw.

## Synopsis

```python
door.request_status_redraw() -> None
```

## Description

Request a full redraw on the next kernel pass. This reselects the current status
display. Use `force_status_update()` for an immediate incremental update instead.

## Return value

Returns `None` on success.

## Errors

Requires a supported Windows console. Other interfaces raise `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import PersonalityContext

if PersonalityContext.has_console_helpers():
    door.request_status_redraw()
    door.poll()
```

## See also

[`Door.force_status_update`](Door-force_status_update.md),
[`Door.status_redraw_pending`](Door-status_redraw_pending.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
