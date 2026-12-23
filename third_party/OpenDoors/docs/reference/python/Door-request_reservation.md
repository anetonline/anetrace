# `Door.request_reservation` (Python)

Queue a ticket on entry. Wait for acquisition before opening shared files.

## Synopsis

```python
door.request_reservation(name: str) -> AbstractContextManager[Reservation]
```

Related types · [`Reservation`](types.md#reservation)

## Description

Entering queues a case-sensitive name in the common registry. Call `poll()`,
`wait(timeout)` or `wait_until(deadline)` on the ticket. A false result retains queue
position. Open shared files only after acquisition. Close them before exit releases
or cancels the ticket. The door remains usable between waits.

## Return value

A context manager yielding a `Reservation`. Entry alone does not grant file access.

## Errors

Names take 1–31 printable ASCII bytes. A second ticket raises `OwnershipError`.
Registry failures can detach the request. A detached or expired handle cannot be
reused.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from datetime import timedelta

with door.request_reservation("scores") as ticket:
    if ticket.wait(timedelta(seconds=2)):
        with open("scores.dat", "ab") as scores:
            scores.write(b"1\n")
```

## See also

[`Door.with_reservation`](Door-with_reservation.md),
[`Door.elapsed`](Door-elapsed.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
