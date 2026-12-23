# Rust display and input

[Rust guide](../../guides/rust.md) · [Session and errors](index.md) · [Binary I/O and services](services.md) · [Raw C bindings](sys.md)

These `Door` methods take `&mut self` and return `Result<()>` unless
another result is shown. See [errors](index.md#errors) for failure cases.

## Console personalities

The Windows classic console supports [built-in and custom personalities](Door-set_personality.md)
with either SDK link mode and the bundled library. Choose a
[default](DoorBuilder-default_personality.md), enable
[configuration selection](DoorBuilder-multiple_personalities.md) and
[register a callback](DoorBuilder-add_personality.md) before startup.
The callback receives a borrowed `PersonalityContext`. Drawing affects
only the operator's display.

| Operation | Availability |
| --- | --- |
| [Select](Door-set_status_line.md) or [read](Door-status_line.md) a display, [queue](Door-request_status_redraw.md) or [check](Door-status_redraw_pending.md) a redraw | Classic Windows console |
| [Force an incremental update](Door-force_status_update.md) | Static console helpers |
| [Add](PersonalityContext-add_key.md) or [remove](PersonalityContext-remove_key.md) a personality key, read [age](PersonalityContext-user_age.md), [read](PersonalityContext-status_text.md) or [set](PersonalityContext-set_status_text.md) scratch text | Static console callbacks |
| [Cursor](PersonalityContext-set_cursor.md), [attribute](PersonalityContext-set_attribute.md), [formatted text](PersonalityContext-print.md), [bytes](PersonalityContext-write_bytes.md), [read](PersonalityContext-read_cells.md) and [write](PersonalityContext-write_cells.md) cells | Static display and update callbacks |

[Check helper availability](PersonalityContext-has_console_helpers.md) before
using the extra static operations. Unix, expanded consoles and Windows GUI
sessions lack classic personality switching.

## Text and files

| Call | Behavior |
| --- | --- |
| [`print(text: impl Display)`](Door-print.md), [`println(text: impl Display)`](Door-println.md) | Format literal text for both screens. `println` adds CR LF. |
| [`print_colored(text)`](Door-print_colored.md), [`write_colored(bytes)`](Door-write_colored.md) | Interpret inline color changes in trusted formatted text or CP437 bytes. |
| [`color_markup()`](Door-color_markup.md), [`set_color_markup(markup)`](Door-set_color_markup.md) | Read and change the optional delimiter and binary prefix in `ColorMarkup`. |
| [`color_name(word)`](Door-color_name.md), [`parse_color(description)`](Door-parse_color.md) | Look up a `ColorWord` or parse a description to an attribute byte. |
| [`send_file_section(path, section)`](Door-send_file_section.md), [`list_files(path)`](Door-list_files.md) | Display a section or FILES.BBS index. |
| [`file_display()`](Door-file_display.md), [`set_file_display(display)`](Door-set_file_display.md) | Read and change `FileDisplay` settings and `ListingColors`. |
| [`repeat(character: char, count: u8)`](Door-repeat.md) | Repeat one display character using AVATAR compression when available. |
| [`write_encoded(bytes: &[u8], to: Destination)`](Door-write_encoded.md) | Counted CP437 including NUL. Use `Both` or `Remote`. |
| [`write_emulated(bytes: &[u8], to: Destination)`](Door-write_emulated.md) | Trusted ANSI, AVATAR or BBS codes without NUL. Use `Both` or `Local`. Local output leaves a remote virtual screen alone. |
| [`send_file(path: impl AsRef<Path>)`](Door-send_file.md) | Omit the extension for RIP, AVATAR, ANSI or plain file selection. |

`print` accepts any Rust display value, including `format_args!`.
Percent signs and backticks are literal. The display
model uses CP437 cells. Strict mode rejects an unrepresentable string before
display. Replacement mode emits `?` for unavailable glyphs and U+FFFD for
malformed UTF-8 input. V6 converts outgoing CP437 to UTF-8 once when enabled.
The launcher can override the requested encoding. Control characters retain
their terminal effects. Use trusted display files and emulation streams.

Display success cannot confirm remote delivery. For strict file
conversion, [`Encoding::encode(self, text: &str)`](Encoding-encode.md) returns `Result<Vec<u8>>`
and [`Encoding::decode(self, bytes: &[u8])`](Encoding-decode.md) returns `Result<String>`.

## Screen

| Call | Effect or result |
| --- | --- |
| [`set_color(foreground: Color, background: Color)`](Door-set_color.md), [`set_attribute(attribute: u8)`](Door-set_attribute.md) | Choose colors from `Black` through `White` or set the attribute byte. |
| [`attribute()`](Door-attribute.md) | Read the current logical attribute as `Result<Option<u8>>`. |
| [`cursor() -> Result<(u16, u16)>`](Door-cursor.md), [`set_cursor(row: u16, column: u16)`](Door-set_cursor.md) | Read or move the cursor. |
| [`cell(row: u16, column: u16) -> Result<Cell>`](Door-cell.md) | Read `character: char` and `attribute: u8`. |
| [`read_cells(rect: Rect) -> Result<Vec<Cell>>`](Door-read_cells.md), [`write_cells(rect: Rect, cells: &[Cell])`](Door-write_cells.md) | Copy a rectangle of characters and attributes in row-major order. |
| [`clear_screen()`](Door-clear_screen.md), [`clear_line()`](Door-clear_line.md) | Clear and home, or erase to the end of the line. |
| [`draw_box(rect: Rect)`](Door-draw_box.md), [`scroll(rect: Rect, distance: i16)`](Door-scroll.md) | Draw a border or scroll up by a positive distance, down by a negative one. |
| [`with_window(rect, title, style, work)`](Door-with_window.md) | Draw a temporary bordered window and restore the previous cells after the closure. |
| [`scroll_with(rect: Rect, distance: i32, mode: ScrollMode)`](Door-scroll_with.md) | Choose `Clear` or `Overwrite` for exposed rows. |
| [`screen_snapshot_size() -> Result<usize>`](Door-screen_snapshot_size.md) | Check how many bytes a session snapshot needs. |
| [`save_local_screen() -> Result<LocalScreen>`](Door-save_local_screen.md), [`restore_local_screen(screen: &LocalScreen)`](Door-restore_local_screen.md) | Capture the legacy 80-column operator window. Restoration also displays it to a connected caller. |
| [`save_screen() -> Result<SavedScreen>`](Door-save_screen.md), [`restore_screen(screen: &SavedScreen)`](Door-restore_screen.md) | Capture a snapshot or restore it. |

Use [`Rect::new(left, top, right, bottom)`](Rect-new.md) with inclusive `u16` edges.
Cursor methods take zero-based row and column. The active window may be smaller
than the BBS-reported dimensions. V6 boxes must fit within 80 by 25.
Keep snapshots in their original session. A `SavedScreen` requires matching
dimensions. A `LocalScreen` can restore into a shorter 80-column window. Check terminal capabilities before drawing. Ski includes
a plain-text path.

## Popup menus and colors

Describe labels and hotkeys with [`PopupMenu::new`](PopupMenu-new.md).
Use [`popup_menu`](Door-popup_menu.md) for one selection or
[`with_popup`](Door-with_popup.md) to [choose repeatedly](Popup-choose.md)
and [open submenus](Popup-door.md). The scope restores the original screen.
Set [startup colors](DoorBuilder-display_style.md), then
[read](Door-display_style.md) or [replace](Door-set_display_style.md)
the attributes and frame glyphs during the session.

## Local bitmap display

Create a [mode](BitmapMode-new.md) and optionally set an
[aspect ratio](BitmapMode-aspect.md). [Open the bitmap](Door-open_bitmap.md)
on the session thread. [Present](Bitmap-present.md) a complete indexed frame,
[control the pointer](Bitmap-set_pointer_visible.md) and
[wait for operator events](Bitmap-wait.md). While the operator sees pixels,
[borrow the door](Bitmap-door.md) to communicate with the caller.
[Close](Bitmap-close.md) or drop the guard to restore the text surface.

## Keyboard

| Call | Result |
| --- | --- |
| [`read_key()`](Door-read_key.md), [`read_event()`](Door-read_event.md) | Block for `Result<Key>` or `Result<InputEvent>`. |
| [`read_event_timeout(timeout: Duration)`](Door-read_event_timeout.md), [`poll_event()`](Door-poll_event.md) | `Result<Option<InputEvent>>` after a bounded wait or one poll. |
| [`read_event_until(deadline: Duration)`](Door-read_event_until.md) | `Result<Option<InputEvent>>` by an absolute [session deadline](Door-elapsed.md). |
| [`read_byte_event(mode: InputMode, wait: InputWait)`](Door-read_byte_event.md) | `Result<Option<ByteEvent>>` with source and `ByteKey`. Select CP437 or wire bytes with optional control translation, or raw bytes. |
| [`read_key_byte()`](Door-read_key_byte.md), [`poll_key_byte()`](Door-poll_key_byte.md) | `Result<u8>` or `Result<Option<u8>>` from the shared queue, skipping LF. |
| [`answer_byte(choices: &[u8])`](Door-answer_byte.md), [`last_key_source()`](Door-last_key_source.md) | `Result<u8>` for a legacy prompt or `Result<InputSource>` for the legacy source flag. |
| [`key_pending()`](Door-key_pending.md), [`clear_input()`](Door-clear_input.md) | `Result<bool>` indicating pending input, or `Result<()>` after discarding it. |
| [`read_line(capacity: usize)`](Door-read_line.md) | `Result<String>` containing edited text. |
| [`read_line_bytes(capacity, range)`](Door-read_line_bytes.md) | Filter and echo an inclusive range of bytes. |
| [`edit_field(format, initial, options)`](Door-edit_field.md) | Return edited bytes and an `EditAction` for validation, cancellation or field navigation. |
| [`edit_multiline(initial, options)`](Door-edit_multiline.md), [`edit_multiline_with(initial, options, menu)`](Door-edit_multiline_with.md) | Edit a fixed or growable document with an optional synchronous menu. |
| [`answer(choices: &str)`](Door-answer.md) | `Result<char>` for a case-insensitive printable ASCII choice without echo. |

`InputEvent` carries `source` (`InputSource::Local` or `Remote`) and `key`.
Match `Key::Char(char)`, navigation variants such as `Key::Up`,
`Key::Function(u8)` or `Key::Extended(u8)` for an unknown scan code.

`read_event` returns both a key and its source. `read_key` discards the
source. V6 translates terminal sequences and remote NUL-prefixed scan
codes while preserving ordinary control keys. Local keyboard bytes use
CP437. Remote UTF-8 prefixes survive timeouts and local keyboard events.
Raw reads recover partial UTF-8 bytes. Native menus and paging reject a partial character. `clear_input` drops type-ahead and the
Rust decoder state.

`read_event_timeout` returns `Ok(None)` when the wait expires or the queue
is empty. A positive duration uses one absolute session deadline across
input and key translation. Fractional milliseconds round up. The largest
finite wait is 4294967294 ms. A zero wait selects `poll_event`. V6 may
still wait up to 250 ms between escape-sequence bytes during a poll.
For frame loops use a positive timeout and recalculate time to the same
frame boundary after each event. `read_line` supports backspace and
1 through 65534 encoded bytes, excluding the terminator. CR, LF and CRLF
each end one line. CR returns immediately. The next decoded read skips a
paired LF from that source, even across a timeout. Raw reads retain it.
Echo uses the CP437 display policy, so strict mode can reject an otherwise
valid UTF-8 character. Replacement mode echoes `?` and retains the original
character in the result.
