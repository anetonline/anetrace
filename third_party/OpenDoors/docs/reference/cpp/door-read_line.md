# `door::read_line` (C++20)

Edit and echo a bounded line of caller input.

## Synopsis

```cpp
std::string read_line(std::size_t capacity);
```

## Description

The capacity is 1 through 65534 bytes in the active connection encoding, excluding the
terminator. A character that would exceed the remaining space is ignored. Backspace
and Delete remove the last character and free its full byte width. The editor keeps
waiting for Enter even at capacity.

CR, LF and CR LF each terminate one line. CR returns immediately. The next decoded
read from the same source skips a paired LF, even if the other user presses Enter
in between. A raw read still sees the LF. Echo uses CP437
cells even on UTF-8 sessions. Replacement mode can echo `?` while retaining the
original character in the returned string.

## Return value

A UTF-8 `std::string` without the line ending. Enter on an empty line returns empty
text.

## Errors

Invalid capacity reports `errc::invalid_argument`. In strict mode an unrepresentable
echo can report `errc::encoding` after earlier characters have been echoed. An
operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.print("Name: ");
auto name = door.read_line(30);
if (name.empty()) door.println("Guest");
```

## See also

[`door::answer`](door-answer.md),
[`door::read_event`](door-read_event.md),
[`door::terminal`](door-terminal.md),
[`od_get_input`](../api/od_get_input.md),
[C++ exceptions](index.md#errors)
