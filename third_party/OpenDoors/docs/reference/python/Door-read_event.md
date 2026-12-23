# `Door.read_event` (Python)

Read a complete key together with its origin.

## Synopsis

```python
door.read_event(timeout: timedelta | None = None) -> InputEvent | None
```

## Description

`InputEvent.key` holds the key. `InputEvent.source` is `InputSource.LOCAL` or
`InputSource.REMOTE`. Local keyboard bytes use CP437. Remote character decoding
follows the connection encoding. A partial remote UTF-8 sequence survives a timeout or
an intervening local event. Resume decoded reads to finish it. Clearing input discards
it. Omit `timeout` or use `None` to wait indefinitely. Pass a nonnegative `timedelta`.
Finite waits round up to whole milliseconds. The maximum is 4,294,967,294 ms. A zero
timeout checks the queue without an initial wait. V6 can still wait up to 250 ms
between bytes of an escape sequence during a poll. Use a positive remaining time for a
bounded animation frame.

## Return value

An `InputEvent` or `None` on expiry. The blocking form always returns an event on
success.

## Errors

Malformed remote UTF-8 reports `UnicodeError` in strict mode. Replacement mode yields
U+FFFD. Carrier loss may report `Disconnected` or `SessionEnded` if the kernel has
already shut down. Invalid durations raise `TypeError` or `ValueError`.

## Example

`door` is inside its `with` block.

```python
from datetime import timedelta

from opendoors import InputSource

event = door.read_event(timedelta(milliseconds=100))
if event is not None and event.source is InputSource.LOCAL:
    door.println("Local key")
```

## See also

[`Door.read_key`](Door-read_key.md),
[`Door.clear_input`](Door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Python exceptions](index.md#ownership-and-errors)
