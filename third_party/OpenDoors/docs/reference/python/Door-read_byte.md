# `Door.read_byte` (Python)

Read one remote data byte, returning None on timeout.

## Synopsis

```python
door.read_byte(timeout: timedelta | None = None) -> int | None
```

## Description

Read one remote data byte after transport framing. No keyboard translation or text
decoding runs. Omit the timeout to wait, or use a zero duration to poll. For
interactive keystrokes from either source, use `read_byte_event`.

## Return value

An integer from 0 through 255, including NUL, or `None` on timeout.

## Errors

The raw input rules apply. Local keys and replayed events can raise
`Unsupported`. A lost connection can end the session.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from datetime import timedelta

value = door.read_byte(timedelta(seconds=1))
if value is not None:
    print(f"{value:02x}")
```

## See also

[`Door.read_raw`](Door-read_raw.md),
[`Door.clear_input`](Door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
