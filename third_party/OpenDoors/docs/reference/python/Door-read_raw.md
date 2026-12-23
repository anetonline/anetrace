# `Door.read_raw` (Python)

Receive remote bytes before key and character translation.

## Synopsis

```python
door.read_raw(size: int, timeout: timedelta | None = None) -> bytes
```

## Description

Supply a nonnegative integer `size` up to `sys.maxsize`. Each call allocates space for
at most 65,536 bytes. Wait for the first byte, then drain immediately available input
up to capacity. A short read does not mark end of stream. Zero capacity returns
immediately. Omit `timeout` or pass `None` to wait indefinitely. Zero requests a
single attempt. Finite waits round up to whole milliseconds. The maximum is
4,294,967,294 ms.

Telnet commands are consumed and IAC escaping is undone. NVT can translate CR
sequences. A local operator key is held for a decoded read. A raw read returns any saved
UTF-8 prefix first. A replayed event or operator key blocks the stream with
`Unsupported` until a decoded read consumes it or the input is cleared.

## Return value

A `bytes` object, possibly shorter than requested. A zero request returns `b""`.

## Errors

Expiry before progress reports `TimeoutError`. A nonempty read on a local session
reports `Unsupported`. An operator key before progress reports `Unsupported`. Invalid
timeouts report `ValueError`.

## Example

Inside a suppressed remote exchange, collect a two-byte header. This example allows
one second per call. For a single frame budget recompute the remaining time before
every read.

```python
from datetime import timedelta

header = bytearray()
while len(header) < 2:
    header.extend(door.read_raw(2 - len(header), timedelta(seconds=1)))
```

## See also

[`Door.write_raw`](Door-write_raw.md),
[`Door.suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`Door.telnet_binary`](Door-telnet_binary.md),
[`Door.read_event`](Door-read_event.md),
[`Door.clear_input`](Door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Python exceptions](index.md#ownership-and-errors)
