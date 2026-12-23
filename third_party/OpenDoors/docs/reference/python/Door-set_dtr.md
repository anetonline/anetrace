# `Door.set_dtr` (Python)

Raise or lower the serial DTR line.

## Synopsis

```python
door.set_dtr(high: bool) -> None
```

## Description

On a supported serial line, raising DTR allows another call. **Lowering DTR can
disconnect a modem or close a socket.** A closed socket cannot be reopened this way.

## Return value

Returns `None` on success.

## Errors

Local sessions raise `Unsupported`. Driver failures can raise `NativeError`.
Automatic carrier handling may end the session.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import CommMethod

if door.communications.method is CommMethod.WIN32:
    door.set_dtr(True)
```

## See also

[`Door.carrier_detection`](Door-carrier_detection.md),
[`Door.connection`](Door-connection.md),
[`Door.hangup`](Door-hangup.md),
[`od_set_dtr`](../api/od_set_dtr.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
