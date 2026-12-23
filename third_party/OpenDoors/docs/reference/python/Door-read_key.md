# `Door.read_key` (Python)

Read a decoded key without its source.

## Synopsis

```python
door.read_key(timeout: timedelta | None = None) -> Key | None
```

## Description

This consumes one key and discards the local or remote origin. Ordinary controls
remain characters. The native translator recognizes terminal sequences and remote
NUL-prefixed scan codes. Use raw input to preserve protocol bytes. Omit `timeout` or
use `None` to wait indefinitely. Pass a nonnegative `timedelta`. Finite waits round up
to whole milliseconds. The maximum is 4,294,967,294 ms. A zero timeout checks the
queue without an initial wait. V6 can still wait up to 250 ms between bytes of an
escape sequence during a poll. Use a positive remaining time for a bounded animation
frame.

Inspect `Key.kind`. `KeyKind.CHAR` supplies `char`. `FUNCTION` and `EXTENDED` supply
`number` for a function key or unknown scan. Named special keys include `SHIFT_TAB`,
`HOME`, `END`, `UP`, `DOWN`, `LEFT`, `RIGHT`, `PAGE_UP`, `PAGE_DOWN`, `INSERT` and
`DELETE`.

## Return value

A `Key`. Only a finite timeout can return `None`.

## Errors

Malformed remote UTF-8 reports `UnicodeError` in strict mode. Replacement mode yields
U+FFFD. Carrier loss may report `Disconnected` or `SessionEnded` if the kernel has
already shut down. Invalid durations raise `TypeError` or `ValueError`.

## Example

`door` is inside its `with` block.

```python
from opendoors import KeyKind

key = door.read_key()
if key.kind is KeyKind.CHAR and key.char == "q":
    door.println("Quit")
```

## See also

[`Door.read_event`](Door-read_event.md),
[`Door.answer`](Door-answer.md),
[`Door.read_raw`](Door-read_raw.md),
[`od_get_input`](../api/od_get_input.md),
[Python exceptions](index.md#ownership-and-errors)
