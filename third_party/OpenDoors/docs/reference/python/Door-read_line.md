# `Door.read_line` (Python)

Edit and echo a bounded line of caller input.

## Synopsis

```python
door.read_line(max_bytes: int) -> str
```

## Description

The capacity is 1 through 65534 bytes in the active connection encoding, excluding the
terminator. A character that would exceed the remaining space is ignored. Backspace
and Delete remove the last character and free its full byte width. The editor keeps
waiting for Enter even at capacity.

CR, LF and CR LF each terminate one line. CR returns immediately. The next decoded
read skips a paired LF from that source. A raw read still sees it. Echo uses CP437
cells even on UTF-8 sessions. Replacement mode can echo `?` while retaining the
original character in the returned string.

## Return value

A Python `str` without the line ending. Enter on an empty line returns empty text.

## Errors

Invalid capacity reports `ValueError`. In strict mode an unrepresentable echo can
report `UnicodeError` after earlier characters have been echoed. An operation that
triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
door.print("Name: ")
name = door.read_line(30)
if not name:
    door.println("Guest")
```

## See also

[`Door.answer`](Door-answer.md),
[`Door.read_event`](Door-read_event.md),
[`Door.terminal`](Door-terminal.md),
[`od_get_input`](../api/od_get_input.md),
[Python exceptions](index.md#ownership-and-errors)
