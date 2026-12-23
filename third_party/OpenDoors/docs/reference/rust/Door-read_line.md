# `Door::read_line` (Rust)

Edit and echo a bounded line of caller input.

## Synopsis

```rust
pub fn read_line(&mut self, capacity: usize) -> Result<String>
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

`Ok(String)` without the line ending. Enter on an empty line returns empty text.

## Errors

Invalid capacity reports `Error::InvalidParameter`. In strict mode an unrepresentable
echo can report `Error::Encoding` after earlier characters have been echoed. An
operation that triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.print("Name: ")?;
let name = door.read_line(30)?;
if name.is_empty() { door.println("Guest")?; }
```

## See also

[`Door::answer`](Door-answer.md),
[`Door::read_event`](Door-read_event.md),
[`Door::terminal`](Door-terminal.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
