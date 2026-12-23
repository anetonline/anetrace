# `Door.read_event_until` (Python)

Read through an absolute session deadline. Expired deadlines consume nothing.

## Synopsis

```python
door.read_event_until(deadline: timedelta) -> InputEvent | None
```

Related types · [`InputEvent`](types.md#inputevent)

## Description

Pass an absolute time computed from `door.elapsed`. The deadline bounds the full
sequence, including delays between escape bytes. A reached deadline leaves queued
input alone. An incomplete UTF-8 character survives for the next read. Fractional
milliseconds round up.

## Return value

An `InputEvent`, or `None` when the deadline is reached.

## Errors

The rounded deadline must fit unsigned 32-bit seconds plus 0–999 milliseconds. Strict
decoding can raise `UnicodeError`. Connection loss can end the session.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from datetime import timedelta

deadline = door.elapsed + timedelta(seconds=5)
while (event := door.read_event_until(deadline)) is not None:
    if event.key.char == "q":
        break
```

## See also

[`Door.elapsed`](Door-elapsed.md),
[`Door.read_byte_event`](Door-read_byte_event.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
