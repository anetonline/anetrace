# `Door.read_key_byte` (Python)

Wait for a legacy keyboard byte, skipping LF.

## Synopsis

```python
door.read_key_byte() -> int
```

## Description

The legacy queue combines caller and enabled operator input. An extended key can
arrive as NUL and then a scan code. CR passes through and LF is discarded even on its
own. Read `last_key_source` before consuming another byte.

## Return value

An integer from 0 through 255.

## Errors

Complete or clear any partially decoded character before switching to byte reads. A
pending character raises `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
value = door.read_key_byte()
print(door.last_key_source, value)
```

## See also

[`Door.last_key_source`](Door-last_key_source.md),
[`Door.poll_key_byte`](Door-poll_key_byte.md),
[`Door.read_byte_event`](Door-read_byte_event.md),
[`od_get_key`](../api/od_get_key.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
