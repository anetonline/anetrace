# `Door.communications` (Python)

Effective transport, serial settings and diagnostic handle.

## Synopsis

```python
door.communications: Communications
```

Related types · [`Communications`](types.md#communications)

## Description

The transport method, serial options and DTR command reflect the current
configuration. The numeric handle is diagnostic only. It can be stale or absent,
including for stdin. Never close or reuse it. Unknown method codes survive as
integers.

## Return value

The current `Communications` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
comm = door.communications
if comm.uses_socket:
    print("Socket session")
```

## See also

[`Door.line_settings`](Door-line_settings.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
