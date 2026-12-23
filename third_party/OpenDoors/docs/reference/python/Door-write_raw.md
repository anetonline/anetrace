# `Door.write_raw` (Python)

Send a counted block to the remote transport with progress reporting.

## Synopsis

```python
door.write_raw(data: bytes, timeout: timedelta | None = None) -> int
```

## Description

Use caller-encoded bytes. NUL is valid. There is no display conversion, emulation or
local echo. Telnet always doubles IAC. Outside transmit BINARY, a lone CR becomes CR
NUL. Keep CR LF in one block. Pass a `bytes` object. An empty block returns zero.

Omit `timeout` or pass `None` to wait indefinitely. Zero requests a single attempt.
Finite waits round up to whole milliseconds. The maximum is 4,294,967,294 ms. The
timeout covers retries for this block. A timeout may leave part of a Telnet escape on
the wire. Retry the exact unaccepted suffix before sending any new data. Count
original input bytes, including an escaped byte only after its full representation has
been accepted. Stop on other errors.

## Return value

The accepted source byte count on success. Only the receiving application can confirm
delivery.

## Errors

A transfer failure raises `SendError` with `accepted`, `unsent` and a chained
`__cause__` such as `TimeoutError` or `Unsupported`. Type and timeout validation can
raise `TypeError` or `ValueError` before sending.

## Example

Inside the output suppression scope, allow one bounded retry. A second failure ends
the transfer.

```python
from datetime import timedelta

from opendoors import SendError

try:
    door.write_raw(b"\x01\x02", timedelta(milliseconds=100))
except SendError as exc:
    if not isinstance(exc.__cause__, TimeoutError):
        raise
    door.write_raw(exc.unsent, timedelta(seconds=1))
```

## See also

[`Door.read_raw`](Door-read_raw.md),
[`Door.suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`Door.telnet_binary`](Door-telnet_binary.md),
[`od_send`](../api/od_send.md),
[Python exceptions](index.md#ownership-and-errors)
