# `Door.telnet_binary` (Python)

Sample the effective Telnet BINARY directions.

## Synopsis

```python
door.telnet_binary: TelnetStatus | None
```

## Description

This query reads current transport state without sending a negotiation or waiting for
the peer. Receive and transmit are relative to the door. `TelnetStatus.mode` is
`TelnetBinary.NONE`, `RECEIVE`, `TRANSMIT` or `BOTH`. The reported flag records
whether a valid peer STATUS reply has arrived. Before then, the inherited fallback
applies.

Input can process a report that changes either direction. Check again after reads. A
later report cannot repair previously translated NVT bytes. IAC escaping stays active
in BINARY mode.

## Return value

A `TelnetStatus` with `mode` and `reported`, or `None` off Telnet.

## Errors

An absent status is expected on a plain socket or a local session. A failed query can
report `NativeError`. An operation that triggers native shutdown reports
`SessionEnded`.

## Example

`door` is inside its `with` block.

```python
from opendoors import TelnetBinary

status = door.telnet_binary
if status is not None and status.mode is not TelnetBinary.BOTH:
    raise RuntimeError("Bidirectional BINARY required")
```

## See also

[`Door.read_raw`](Door-read_raw.md),
[`Door.write_raw`](Door-write_raw.md),
[`Door.from_args`](Door-from_args.md),
[`od_get_telnet_binary`](../api/od_get_telnet_binary.md),
[Python exceptions](index.md#ownership-and-errors)
