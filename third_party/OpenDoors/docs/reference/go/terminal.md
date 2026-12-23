# Go display and input

[Go guide](../../guides/go.md) · [Session and errors](index.md) · [Binary I/O and services](services.md)

Methods on `*Door` return an `error` unless another result is shown.

See also [Session settings, editors and operator display](capabilities.md).

For interactive editing start with [EditText](Door-EditText.md) for messages,
[EditField](Door-EditField.md) for forms or [ReadLineRange](Door-ReadLineRange.md)
for a byte range. See [Popup](Door-Popup.md) for selection menus.

## Text and files

| Call | Behavior |
| --- | --- |
| [`Print(a ...any)`](Door-Print.md), [`Println(a ...any)`](Door-Println.md), [`Printf(format string, a ...any)`](Door-Printf.md) | Format like `fmt.Sprint`, `fmt.Sprintln` or `fmt.Sprintf`. |
| [`TextWriter() *TextWriter`](Door-TextWriter.md) | Create a streaming `io.Writer` for UTF-8 input. |
| [`WriteEncoded(p []byte, to Destination)`](Door-WriteEncoded.md) | Counted CP437 including NUL. Use `OutputBoth` or `OutputRemote`. |
| [`WriteEmulated(p []byte, to Destination)`](Door-WriteEmulated.md) | Trusted native codes without NUL. Use `OutputBoth` or `OutputLocal`. |
| [`SendFile(path string)`](Door-SendFile.md) | Display a trusted file. Omit the extension for native selection. |

Backticks and percent signs in the result are literal. A bare LF becomes
CR LF. CR LF and standalone CR retain their meaning. Use one `TextWriter`
for a stream split across writes. It counts accepted UTF-8 bytes, keeps
incomplete sequences and remembers a trailing CR. Call `Flush` before
changing streams. It also flushes native standard output on the Unix
stdio transport. In strict mode a partial final character returns
`ErrEncoding`. A rejected write accepts zero new bytes.

The display model has CP437 cells. Strict conversion rejects text outside
that repertoire before output. `EncodingErrors: opendoors.Replace` uses
`?` for unavailable glyphs and U+FFFD for malformed UTF-8 input. V6 can
convert display bytes to UTF-8 for the connection. Control characters
still affect the terminal. Successful display calls indicate acceptance
without confirming delivery.

[`(*TextWriter).Write(p []byte) (int, error)`](TextWriter-Write.md) and [`Flush() error`](TextWriter-Flush.md) operate on
the same stream. For strict file conversion outside a session, use
[`Encoding.Encode(text string) ([]byte, error)`](Encoding-Encode.md) and
[`Encoding.Decode(data []byte) (string, error)`](Encoding-Decode.md) with `CP437` or `UTF8`.

## Screen

Check `Terminal.ANSI` before drawing. Rows and columns are zero-based.
`Rect{Left, Top, Right, Bottom}` has inclusive edges.

| Call | Effect or result |
| --- | --- |
| [`ClearScreen()`](Door-ClearScreen.md), [`ClearLine()`](Door-ClearLine.md) | Clear and home, or erase to the end of the line. |
| [`SetColor(fg, bg Color)`](Door-SetColor.md), [`SetAttribute(attr byte)`](Door-SetAttribute.md) | Select colors from `Black` through `White` or supply the attribute byte directly. |
| [`SetCursor(row, col int)`](Door-SetCursor.md), [`Cursor() (row, col int, err error)`](Door-Cursor.md) | Move or read the cursor. |
| [`Cell(row, col int) (Cell, error)`](Door-Cell.md) | Read `Rune` and `Attribute` without moving the cursor. |
| [`DrawBox(r Rect)`](Door-DrawBox.md), [`Scroll(r Rect, distance int)`](Door-Scroll.md) | Boxes fit within 80 by 25. Positive distance scrolls up, negative down. |
| [`SaveScreen() (*Screen, error)`](Door-SaveScreen.md), [`RestoreScreen(screen *Screen)`](Door-RestoreScreen.md) | Capture or restore a snapshot on the same session at unchanged dimensions. |

## Keyboard

| Call | Result |
| --- | --- |
| [`ReadKey() (Key, error)`](Door-ReadKey.md) | Block for a key. |
| [`ReadEvent() (Event, error)`](Door-ReadEvent.md) | Block for a `Key` and `Source` of type `InputSource` (`LocalInput` or `RemoteInput`). |
| [`ReadEventTimeout(timeout time.Duration) (Event, bool, error)`](Door-ReadEventTimeout.md), [`PollEvent() (Event, bool, error)`](Door-PollEvent.md) | Bounded wait or one poll. The boolean indicates a complete event. |
| [`KeyPending() (bool, error)`](Door-KeyPending.md), [`ClearInput()`](Door-ClearInput.md) | Check for pending input or discard queued and partial data. |
| [`ReadLine(capacity int) (string, error)`](Door-ReadLine.md) | Echo and edit a line with a capacity of 1–65534 encoded bytes. |
| [`Answer(choices string) (rune, error)`](Door-Answer.md) | Match printable ASCII without echo, ignoring case. Return the spelling in `choices`. |

Inspect `Key.Code` (a `KeyCode`). `KeyRune` carries a `Rune`, including
control characters. Navigation and function keys have named codes such
as `KeyUp` and `KeyF1` through `KeyF12`. `KeyExtended` preserves the
unknown `Scan` byte.

`ReadLine` limits input to the requested number of bytes in the connection
encoding. CR, LF and CRLF each end one line. CR returns immediately, and
the next decoded read skips a paired LF from the same source. A raw read
receives that LF unchanged. Echo uses CP437 even on UTF-8 connections.
In strict mode an unrepresentable character ends the read with
`ErrEncoding`. Replacement mode echoes `?` and keeps the original character
in the returned string.

Finite waits for input, sleep, raw I/O and reservations round up to whole
milliseconds and accept up to 4,294,967,294 milliseconds (about 49.7 days).
`ReadEventTimeout` returns false and a nil error on expiry. Partial UTF-8
survives a timeout. Zero polls, although V6 escape translation can wait
up to 250 ms between bytes. `ClearInput` discards partial text as well
as type-ahead. Use `Poll` during computation or `Sleep` to wait while
servicing the kernel. Ski recalculates the time left before each input
wait so steering cannot postpone a frame indefinitely.
