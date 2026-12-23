# `Door.key_pending` (Python)

Check for input without consuming the next key.

## Synopsis

```python
door.key_pending() -> bool
```

## Description

Use this as a hint to interrupt a long calculation. A queued byte can be the start of
a multibyte character, and a replayed sample can be waiting in the decoder. A true
result does not guarantee that a blocking read can finish immediately. Use the event
poll when the next step requires a complete key.

If a timed read consumes only the first byte of a UTF-8 character, the decoder
keeps that byte. With no queued input or replayed sample, `key_pending()`
returns `False`. A later decoded read can finish the character when the
remaining bytes arrive.

## Return value

A `bool` indicating pending input.

## Errors

Use the thread and process that entered the context. Reentry, a closed owner or a
different thread raises `OwnershipError`. An operation that triggers native shutdown
reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
from datetime import timedelta

if door.key_pending():
    event = door.read_event(timedelta())
    if event is not None:
        door.println("Input received")
```

## See also

[`Door.read_event`](Door-read_event.md),
[`Door.clear_input`](Door-clear_input.md),
[`od_key_pending`](../api/od_key_pending.md),
[Python exceptions](index.md#ownership-and-errors)
