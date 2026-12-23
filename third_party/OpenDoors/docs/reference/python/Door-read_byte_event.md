# `Door.read_byte_event` (Python)

Read a wire or CP437 byte or an extended key with source information.

## Synopsis

```python
door.read_byte_event(
    mode: InputMode = InputMode.NORMAL, timeout: timedelta | None = None, *,
    until: timedelta | None = None
) -> ByteEvent | None
```

Related types · [`ByteEvent`](types.md#byteevent) · [`InputMode`](types.md#inputmode)

## Description

NORMAL translates escape sequences and control shortcuts. RAW_CONTROL keeps control
bytes. RAW preserves each remote byte, including Escape and NUL. Local extended keys
can still arrive. CR and LF stay separate. A relative timeout bounds the first wait.
Translation can add 250 ms between bytes. Use `until=door.elapsed + duration` to
bound the entire sequence. These modes deliver any saved UTF-8 prefix first.

Use `InputMode.CP437` to translate controls or `InputMode.CP437_RAW_CONTROL`
to keep control bytes. Both modes skip malformed and unmappable characters
and share one timeout across all bytes. A poll can stop after 64 samples.
Use [`read_event()`](Door-read_event.md) for Unicode characters.

## Return value

A `ByteEvent` whose key is an unsigned byte or extended `Key`, or `None` on timeout.
This leaves `last_key_source` unchanged.

## Errors

Choose either a timeout or a deadline. A replayed event can block wire byte
reads with `Unsupported` until a decoded read consumes it or input is cleared.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from datetime import timedelta
from opendoors import InputMode

event = door.read_byte_event(InputMode.RAW, timedelta())
if event is not None and event.key == 0:
    print("NUL from", event.source)
```

## See also

[`Door.read_key_byte`](Door-read_key_byte.md),
[`Door.read_raw`](Door-read_raw.md),
[`Door.read_event`](Door-read_event.md),
[`od_get_input`](../api/od_get_input.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
