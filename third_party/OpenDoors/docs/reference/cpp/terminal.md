# C++20 display and input

[C++20 guide](../../guides/cpp.md) · [Session and errors](index.md) · [Binary I/O and services](services.md) · [Settings, editors and operator display](capabilities.md)

These are `opendoors::door` methods unless indicated. Commands return
`void` and report failures through [exceptions](index.md#errors).

## Text and files

| Call | Input |
| --- | --- |
| [`print(text)`](door-print.md), [`println(text = {})`](door-println.md) | Literal UTF-8 `std::string_view`. |
| `print(fmt, args...)`, `println(fmt, args...)` | `std::format_string` and at least one formatting argument when `__cpp_lib_format >= 202106L`. |
| [`write_encoded(bytes, to = destination::both)`](door-write_encoded.md) | Counted CP437 `std::string_view` including NUL. Also accepts `destination::remote`. |
| [`write_emulated(bytes, to = destination::both)`](door-write_emulated.md) | Trusted NUL-free emulation stream. Also accepts `destination::local`. |
| [`send_file(path)`](door-send_file.md) | Native path as `std::string_view`. Omit the extension for automatic selection. |
| [`print_markup(text)`](door-print_markup.md), [`parse_color(description)`](door-parse_color.md) | UTF-8 with V6 color markers, or a color description to convert to an attribute. |
| [`repeat(character, count)`](door-repeat.md) | Unicode character to repeat as a CP437 glyph. |
| [`put_byte(byte)`](door-put_byte.md), [`emulate_byte(byte)`](door-emulate_byte.md) | One encoded display byte or emulator input byte. |
| [`send_file_section(path, section)`](door-send_file_section.md), [`list_files(path = {})`](door-list_files.md) | Named file section or FILES.BBS index. |

`print` and `println` borrow UTF-8 text for the call. A single argument
is literal, including braces, backticks and percent signs. Newline bytes
are preserved. Each `println` appends CR LF. With checked standard-library
formatting, `door.println("Hello, {}!", user.name)` is also available.
V6 screen cells are CP437. The binding converts before display and the
native library converts once for UTF-8 terminals. Strict mode rejects
invalid or unrepresentable text before any output. Choose
`.errors(opendoors::encoding_errors::replace)` on the builder for lossy
display. Use `to_utf8` and `from_utf8` for counted file data.

The free functions [`to_utf8(bytes, source, policy)`](to_utf8.md) and
[`from_utf8(text, target, policy)`](from_utf8.md) take a string view, an `encoding` and
an optional `encoding_errors` policy (default `strict`). Both return
`std::string`. Successful display calls cannot confirm remote delivery.

## Screen

Check `terminal().ansi` before drawing. Rows and columns start at zero.
A `rect{left, top, right, bottom}` includes all four edges.

| Call | Effect or result |
| --- | --- |
| [`set_color(foreground, background)`](door-set_color.md) | Two `color` values from `black` through `white`. |
| [`set_attribute(unsigned char)`](door-set_attribute.md) | Set the attribute byte directly. |
| [`clear_screen()`](door-clear_screen.md), [`clear_line()`](door-clear_line.md) | Clear and home, or erase to the end of the line. |
| [`set_cursor(int row, int column)`](door-set_cursor.md), [`cursor()`](door-cursor.md) | Move or read a `position{row, column}`. |
| [`cell(row, column)`](door-cell.md) | Return a `screen_cell` with `char32_t character` and `unsigned char attribute`. |
| [`draw_box(rect)`](door-draw_box.md), [`scroll(rect, distance)`](door-scroll.md) | Boxes fit within 80 by 25. Positive distance scrolls up, negative down. A third argument selects the `scroll_mode`. |
| [`save_screen()`](door-save_screen.md), [`restore_screen(const screen_snapshot&)`](door-restore_screen.md) | Capture a `screen_snapshot` or restore it on the same door at unchanged dimensions. |
| [`screen_snapshot_size()`](door-screen_snapshot_size.md) | Get the extended snapshot size in bytes. |
| [`save_local_screen()`](door-save_local_screen.md), [`restore_local_screen(saved)`](door-restore_local_screen.md) | Capture or restore a legacy 80-column local snapshot. |
| [`read_cells(area)`](door-read_cells.md), [`write_cells(area, cells)`](door-write_cells.md) | Copy a row-major rectangle of glyphs and attributes. |
| [`open_window(area, title, style)`](door-open_window.md), [`window::close()`](window-close.md) | Draw a temporary window and restore the covered cells. |

For indexed graphics on the operator display see [`open_bitmap`](door-open_bitmap.md)
and the [bitmap example](capabilities.md#local-bitmap-display).

## Keyboard

| Call | Result |
| --- | --- |
| [`read_key()`](door-read_key.md) | Blocking `key`, either `char32_t` or `extended_key` (e.g. `up`, `del`, `f1` through `f12`). |
| [`read_event()`](door-read_event.md) | Blocking `event` with `key value` and `origin source` (`local` or `remote`). |
| [`read_event_for(duration)`](door-read_event_for.md), [`poll_event()`](door-poll_event.md) | `std::optional<event>` after a bounded wait or one poll. |
| [`key_pending()`](door-key_pending.md), [`clear_input()`](door-clear_input.md) | Boolean hint, or discard type-ahead and partial input. |
| [`read_line(std::size_t capacity)`](door-read_line.md) | Edited, echoed `std::string` in UTF-8. Capacity is 1–65534 bytes in the terminal encoding. |
| [`answer(choices)`](door-answer.md) | Wait without echo for a printable ASCII choice from a string view. Return the matching `char` as spelled in `choices`. |
| [`read_event_until(deadline)`](door-read_event_until.md) | Optional decoded event with an absolute [session deadline](door-elapsed.md). |
| [`read_byte_event(timeout, mode)`](door-read_byte_event.md), [`read_byte_event_until(deadline, mode)`](door-read_byte_event_until.md) | Optional byte event, including extended-key and source information. |
| [`key_byte(wait)`](door-key_byte.md), [`answer_byte(choices)`](door-answer_byte.md), [`input_bytes(capacity, low, high)`](door-input_bytes.md) | A key, a matched choice or an encoded line. |
| [`edit_field(...)`](door-edit_field.md), [`edit_multiline(...)`](door-edit_multiline.md) | An action and edited field, or the complete edited message in UTF-8. |
| [`popup_menu(...)`](door-popup_menu.md), [`dismiss_popup(level)`](door-dismiss_popup.md) | Select an item or navigate, then release a retained menu. |

`opendoors::duration` is `std::chrono::duration<long double, std::milli>`.
Finite waits round up to milliseconds through 4294967294. An empty
optional means no complete event. NUL is a character. Negative, nonfinite
and oversized waits fail. A poll can still spend time recognizing an
escape sequence. A partial remote UTF-8 character survives a timeout or
local key.

`read_line(30)` edits up to 30 terminal bytes and returns UTF-8.
CR, LF and a CR LF pair each end one line. Raw reads preserve a following LF.
`answer("YN")` accepts either case. Use `poll()` in long calculations
and `sleep(50ms)` for cooperative delays. Use a steady clock and keep
one deadline through all keys in a frame, as in Ski. There is no
background kernel thread.
