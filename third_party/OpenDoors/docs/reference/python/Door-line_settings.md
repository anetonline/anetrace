# `Door.line_settings` (Python)

Current line rate, port and carrier detection policy.

## Synopsis

```python
door.line_settings: LineSettings
```

Related types · [`LineSettings`](types.md#linesettings)

## Description

Ports are zero-based. A negative native marker appears as `None`. The line rate can
be zero locally or one for a socket or stdio. Peer speed defaults to the line rate.
Use `carrier_detection` to change automatic loss handling.

## Return value

The current `LineSettings` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
line = door.line_settings
print(line.port, line.baud, line.connect_speed)
```

## See also

[`Door.connection`](Door-connection.md),
[`Door.carrier_detection`](Door-carrier_detection.md),
[`od_set_port`](../api/od_set_port.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
