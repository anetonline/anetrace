# `Door.poll_key_byte` (Python)

Return an available non-LF byte. NUL and an empty queue both give None.

## Synopsis

```python
door.poll_key_byte() -> int | None
```

Related types · [`InputMode`](types.md#inputmode)

## Description

Scan the legacy queue once, skipping LF. The native poll uses zero for both an empty
queue and NUL. Use `read_byte_event(InputMode.RAW, timedelta())` to distinguish those
cases.

## Return value

An integer from 1 through 255, or `None` for an empty queue or NUL.

## Errors

Pending decoded input raises `Unsupported`. Finish the character or explicitly clear
input first.

## Example

Inside an active `Door` context, with the session named `door`.

```python
value = door.poll_key_byte()
if value == ord("q"):
    door.println("Quit")
```

## See also

[`Door.read_key_byte`](Door-read_key_byte.md),
[`Door.read_byte_event`](Door-read_byte_event.md),
[`od_get_key`](../api/od_get_key.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
