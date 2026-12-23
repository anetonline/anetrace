# Python display and input

[Python guide](../../guides/python.md) · [Session and errors](index.md) · [Binary I/O and services](services.md)

These methods belong to `Door`. Commands without a listed result return
`None` and report failures through [exceptions](index.md#ownership-and-errors).

See also [color and window operations](operations.md#text-files-and-windows),
[byte input and editing](operations.md#keyboard-editors-and-menus) and
[local graphics](Door-bitmap.md).

## Text and files

| Call | Effect |
| --- | --- |
| [`print(text)`](Door-print.md), [`println(text="")`](Door-println.md) | Display a literal `str`. Format with f-strings. `println` appends CR LF. Control characters keep their terminal effects. |
| [`write_encoded(data, to=Destination.BOTH)`](Door-write_encoded.md) | Display counted CP437 `bytes`, including NUL. Also accepts `Destination.REMOTE`. |
| [`write_emulated(data, to=Destination.BOTH)`](Door-write_emulated.md) | Interpret a trusted stream of `bytes` without NUL. Also accepts `Destination.LOCAL`. |
| [`send_file(path)`](Door-send_file.md) | Display a file. Omit the extension for native format selection. |

BBSDEV caller names use UTF-8 even on CP437 terminals. The display still
uses CP437 cells. An explicit BBSDEV encoding overrides the default.
Strict output rejects unavailable characters before writing. With
`errors="replace"` outgoing substitutions use question marks and malformed
UTF-8 input uses U+FFFD. Let the library perform wire conversion once.

## Screen

Check `door.terminal.ansi` before drawing. Rows and columns start at zero.
`Rect(left, top, right, bottom)` includes all four edges.

| Member | Effect or result |
| --- | --- |
| [`cursor`](Door-cursor.md), [`set_cursor(row, column)`](Door-set_cursor.md) | Read the `(row, column)` tuple property or move the cursor. |
| [`cell(row, column)`](Door-cell.md) | Return `Cell(character, attribute)` without moving the cursor. |
| [`set_color(foreground, background)`](Door-set_color.md), [`set_attribute(attribute)`](Door-set_attribute.md) | Supply two `Color` values (`BLACK` through `WHITE`) or one attribute byte (0–255). |
| [`clear_screen()`](Door-clear_screen.md), [`clear_line()`](Door-clear_line.md) | Clear and home, or erase to the end of the line. |
| [`draw_box(rect)`](Door-draw_box.md), [`scroll(rect, distance, *, overwrite=False)`](Door-scroll.md) | Boxes fit within 80 by 25. Positive distance scrolls up, negative down. |
| [`save_screen()`](Door-save_screen.md), [`restore_screen(screen)`](Door-restore_screen.md) | Capture a `SavedScreen` or restore it on the same session at unchanged dimensions. |

## Keyboard

| Call | Result |
| --- | --- |
| [`read_key(timeout=None)`](Door-read_key.md) | `Key(kind, char, number)` or `None` on timeout. |
| [`read_event(timeout=None)`](Door-read_event.md) | `InputEvent(source, key)` with `InputSource.LOCAL` or `InputSource.REMOTE`, or `None` on timeout. |
| [`key_pending()`](Door-key_pending.md), [`clear_input()`](Door-clear_input.md) | Boolean hint, or discard queued and partially decoded input. |
| [`read_line(max_bytes)`](Door-read_line.md) | Edited, echoed `str` with a limit of 1–65534 bytes in the connection encoding. |
| [`answer(choices)`](Door-answer.md) | Match printable ASCII without echo, ignoring case. Return one character as spelled in `choices`. |

`KeyKind.CHAR` supplies `char`. `KeyKind.FUNCTION` and `KeyKind.EXTENDED`
supply `number`. Navigation keys have their own kinds such as `KeyKind.UP`.
Use a `timedelta` for a finite timeout. `read_key` and `read_event` wait
indefinitely when the timeout is omitted or `None`. Only a finite timeout can return `None`.
A zero duration polls once. Positive durations round up to milliseconds
through 4294967294. V6 may wait up to 250 ms between escape
bytes on a zero poll. Use a positive remaining budget for each game frame.

Raw reads return a partial UTF-8 character as bytes. Finish the character
before native menus or paging. `clear_input()` discards pending bytes.
CR, LF and CRLF each end one line. A CR returns immediately. The next
decoded read skips a paired LF from the same source. Raw reads still
receive every byte.

Native menus and `page_sysop()` can delay Python signal handling, as can
emulated display pauses and reservation acquisition. Ordinary event waits,
sleep and raw transfers return to Python between bounded waits.
