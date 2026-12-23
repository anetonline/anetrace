# `Door.suppress_unsolicited_output` (Python)

Defer unsolicited output during a protocol exchange.

## Synopsis

```python
door.suppress_unsolicited_output() -> AbstractContextManager[None]
```

## Description

Keep suppression in effect from the first protocol byte through the final reply,
including retries. Warnings, chat and shell requests are deferred. Explicit writes,
callbacks, carrier detection, idle checks and session limits remain active. Restoring
output can dispatch pending work and end the session.

Use a fresh context manager per scope. Enter and leave nested scopes in reverse order
on the owning thread. As a decorator it creates a new scope on each invocation. Do not
close the door while a scope is active.

## Return value

A context manager whose `__enter__` returns `None`. The door itself remains the I/O
object.

## Errors

Reentry or out-of-order exit raises `OwnershipError`. A foreign thread or exit inside
a reservation cannot consume the owner’s scope. A simultaneous body and cleanup
failure produces an exception group in that order.

## Example

Send one acknowledgment on a remote protocol connection. A failed write ends this
exchange.

```python
from datetime import timedelta

with door.suppress_unsolicited_output():
    door.write_raw(b"\x06", timedelta(seconds=1))
```

## See also

[`Door.write_raw`](Door-write_raw.md),
[`Door.read_raw`](Door-read_raw.md),
[`Door.reset_inactivity`](Door-reset_inactivity.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Python exceptions](index.md#ownership-and-errors)
