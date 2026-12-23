# `Door.status_redraw_pending` (Python)

Whether the console needs a full redraw.

## Synopsis

```python
door.status_redraw_pending: bool
```

## Description

Sampling leaves the redraw request intact. The next kernel pass can service it.
Hidden displays and disabled status updates can prevent visible changes.

## Return value

A Boolean sampled at the time of the call.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if door.status_redraw_pending:
    door.poll()
```

## See also

[`Door.request_status_redraw`](Door-request_status_redraw.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
