# `Door.last_key_source` (Python)

Source of the most recent legacy byte queue read.

## Synopsis

```python
door.last_key_source: InputSource
```

Related types · [`InputSource`](types.md#inputsource)

## Description

Initially REMOTE even before any key has been read. Sample immediately after a
successful legacy byte read. Decoded and byte event methods supply their own source
and leave this field alone.

## Return value

The current `InputSource` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import InputSource

value = door.read_key_byte()
if door.last_key_source is InputSource.LOCAL:
    print("Operator byte", value)
```

## See also

[`Door.read_key_byte`](Door-read_key_byte.md),
[`Door.answer_byte`](Door-answer_byte.md),
[`od_get_key`](../api/od_get_key.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
