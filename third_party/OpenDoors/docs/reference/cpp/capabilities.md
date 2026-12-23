# C++20 settings, editors and operator display

Include `<opendoors.hpp>`. These examples use `opendoors` names and
`std::chrono_literals`. The variable `d` is the active `door&`.
[Serialize all session operations](index.md#opening-and-closing), including
guard cleanup. Observe the Windows frame callback restrictions below.

## Settings and launch

Use a named field to [read a copy](door-get.md), [change a live value](door-set.md)
or [set a startup default](door_builder-set.md). No part of the returned value borrows native storage.

```cpp
using namespace opendoors;
auto config = door::builder().program("Library", "1.0")
    .set(fields::menu_title_col, 0x1e)
    .set(fields::before_chat, "Operator joining\r\n")
    .set(fields::okaytopage, paging::hours)
    .set(fields::pagestartmin, 480)
    .set(fields::pageendmin, 1200);

config.run([](door& d) {
    auto address = d.get(fields::user_address);
    d.println(address[0]);
    d.set(fields::page_pausing, true);
});
```

The [field catalogue](fields.md)
follows the [control record](../control/index.md) in declaration order.
Keep `user_`, `system_` and `key_` prefixes and drop the initial `od_`.
Use `continue_prompt`, `sysop_next_prompt`, `configuration_path` and
`command_help` for the corresponding prompt and configuration fields.
[`user_loginsec`](../control/caller.md#user_loginsec) holds the caller’s [security level at login](fields.md#example)
from EXITINFO.BBS. [`user_security`](../control/caller.md#user_security) holds the current level.
`account_credit` selects the 32-bit session credit and [`user_net_credit`](../control/caller.md#user_net_credit)
selects network credit.

| Field kind | C++ representation |
| --- | --- |
| Fixed text or borrowed prompt | Owned UTF-8 `std::string`. Embedded NUL and oversized writes fail. The encoded text must leave room for its terminator. |
| Tables such as [`user_address`](../control/caller.md#user_address), [`user_menustack`](../control/caller.md#user_menustack) and `color_names` | `std::array` of strings. Read the array, edit the desired entries and write it back. |
| Binary records, flags, box characters and key tables | Fixed-size `std::array`. Box characters are CP437 bytes. Screen cells expose Unicode characters. |
| Numeric values | Native field width with range checks on assignment. Paging times use minutes after midnight. |
| `info_type`, [`event_status`](../control/caller.md#event_status), `okaytopage`, `com_method`, `com_flow_control` | `drop_format`, `event_state`, `paging`, `communication`, `flow_control`. |
| `disable` | `disabled_features`. Test a flag with [`flags.contains(feature::timeout)`](disabled_features-contains.md). |

To disable an additional feature while preserving the existing mask, use
[`d.set(fields::disable, d.get(fields::disable) | feature::sysop_keys)`](door-set.md).

Builder field assignments follow the ordinary builder defaults. A launcher
or configuration file can replace initial values. Fields marked `live` in
the catalogue apply after initialization, when native prompt defaults have
been installed. Fields marked `startup` can only be assigned before opening.
Read-only fields include diagnostics, current status and lifecycle state.
Use [`set_time_remaining`](door-set_time_remaining.md) and [`set_inactivity`](door-set_inactivity.md) to change live clocks.
Prefer [`builder.inactivity({60s, 5s})`](door_builder-inactivity.md) to set both intervals at once.
Individual `inactivity` and `inactive_warning` fields update that builder
policy in seconds. A new policy defaults to 200 seconds with no warning.
Set a custom `inactivity_warning` prompt after changing the live timeout.
For configurable log and status templates retain the native argument order.
The binding checks conversions for the time, status and log formats.
The [drop format](../../guides/door-information-formats.md) determines
which caller changes persist at shutdown.

| Builder call | Behavior |
| --- | --- |
| [`configuration(path = "door.cfg")`](door_builder-configuration.md) | Enable [configuration file processing](../../guides/configuration.md). |
| [`enable_logging()`](door_builder-enable_logging.md) | Enable the native logging component with its configured or default file. For a specific file use [`log_file(path)`](door_builder-log_file.md). For deferred opening, call [`d.open_log(path)`](door-open_log.md) once instead. |
| [`port(index)`](door_builder-port.md), [`eight_bit(enabled)`](door_builder-eight_bit.md) | Select a zero-based port from 0 through 255 and set a framing default. A drop file can override framing. |
| [`native_args(vector<string>)`](door_builder-native_args.md) | Parse V6 arguments, including the program name, at startup in a console application. |
| [`native_command_line(text)`](door_builder-native_command_line.md) | Parse the platform command tail without a program name. Use this form with WinMain. |
| [`callbacks(hooks)`](door_builder-callbacks.md), [`hotkey(code, function)`](door_builder-hotkey.md) | Register custom behavior and extra operator keys before opening. |

The free function [`split_command_line(text)`](split_command_line.md) returns a vector of owned
strings including the program-name slot. It follows the
[platform tokenization rules](../api/od_split_cmd_line.md). The
[native parser](../api/od_parse_cmd_line.md) can exit the process on help
or missing arguments. Use [parse_args](door_builder-parse_args.md) for the
portable options and exception-based help handling.

## Callbacks

```cpp
hooks h;
h.no_file = [](startup_fields& record) {
    record.set(fields::force_local, true);
};
h.before_exit = [](exit_fields& record) {
    auto visits = record.get(fields::user_numcalls);
    if (visits == 1)
        record.set(fields::user_comment, "First visit");
};
auto builder = door::builder().callbacks(h).notifications();
```

[`door_builder::callbacks`](door_builder-callbacks.md) lists the signatures.
Use [`startup_fields`](startup_fields-set.md) in `no_file` and
[`exit_fields`](exit_fields-set.md) in `before_exit`.

`no_file` can also fill the startup fields of a custom drop format and
call [`record.custom()`](startup_fields-custom.md). The exit callback can read final values and change
writable caller data before writeback. Both records are borrowed for
the callback. Keep captures valid until shutdown. Exceptions are caught at
the C boundary and rethrown on return to the C++ owner.

| Hook | Arguments and use |
| --- | --- |
| `config`, `command` | Two borrowed byte views for the keyword and its options. |
| `command_flag`, `command_help` | Return a boolean for a keyword, or supply a no-argument help action. |
| `before_chat`, `after_chat`, `before_shell`, `after_shell`, `kernel` | No-argument callbacks. Keep kernel work short. |
| `local_input` | Integer operator key code. |
| `time_message` | Borrowed CP437 message. This intercepts the default display. [Notifications](services.md#notifications) can also queue these messages. |
| `configure`, `help` | Windows frame thread. Signal thread-safe application work and return immediately. Never access the door or native state here. |

## Text, cells and windows

```cpp
auto cells = d.read_cells({0, 0, 9, 1});
cells[0] = {U'─', d.parse_color("bright white on blue")};
d.write_cells({0, 2, 9, 3}, cells);
{
    auto box = d.open_window({5, 5, 34, 11}, "Options");
    d.set_cursor(7, 7);
    d.print_markup("`bright yellow`Choose an option");
}
```

* [`read_cells(rect)`](door-read_cells.md) returns a row-major vector of `screen_cell`. Supply
  exactly one cell per position to [`write_cells(rect, span)`](door-write_cells.md). Coordinates
  are zero-based and both rectangle edges are inclusive.
* [`repeat(char32_t, count)`](door-repeat.md) repeats a CP437 glyph. [`put_byte(char)`](door-put_byte.md) writes
  one encoded byte and [`emulate_byte(char)`](door-emulate_byte.md) feeds the terminal emulator.
  [`print_markup(text)`](door-print_markup.md) processes V6 color markers and treats percent signs
  literally. Use [`print`](door-print.md) for literal text.
* [`screen_snapshot_size()`](door-screen_snapshot_size.md) gives the storage size in bytes for
  [save_screen](door-save_screen.md). [`save_local_screen()`](door-save_local_screen.md) and
  [`restore_local_screen(saved)`](door-restore_local_screen.md) use the separate 80-column operator
  snapshot, up to 25 rows.
* [`open_window(rect, title, window_style)`](door-open_window.md) saves the covered cells and
  draws a border. Title and style are optional. Call [`close()`](window-close.md) to observe
  restoration errors. Scope exit also restores the background. Close
  overlapping windows in reverse order before finishing the session.
* [`send_file_section(path, section)`](door-send_file_section.md) selects a section by name without the
  `@#` prefix. [`list_files(path)`](door-list_files.md) accepts a directory or an index file.
  Omit the argument for the current directory's FILES.BBS.

## Input, menus and editors

```cpp
auto result = d.popup_menu({2, 5}, "Action", "^Edit|^Quit", {.cancel = true});
if (auto index = std::get_if<std::size_t>(&result); index && *index == 0) {
    multiline_options edit;
    edit.area = rect{0, 4, 70, 20};
    edit.grow = true;
    edit.on_menu = [&] { return d.answer("YN") == 'Y'; };
    auto message = d.edit_multiline("Draft", edit);
    d.println(message);
}
```

* [`popup_menu`](door-popup_menu.md) positions use `position{row, column}`. The result holds a zero-based
  index or `popup_navigation::cancel`, `left` or `right`. Use
  `popup_options` to enable cancellation, pulldown navigation or retention.
  Reuse a retained menu at its original level (0 through 10), or call
  [`dismiss_popup(level)`](door-dismiss_popup.md) to release it.
* [`edit_field(at, format, initial, field_options)`](door-edit_field.md) uses the
  [V6 field mask](../api/od_edit_str.md#format-string). It returns UTF-8
  `text` and an `edit_action` of `accepted`, `cancelled`, `previous` or
  `next`. Options include password masking, validation, blank filling,
  automatic entry and field navigation.
* [`edit_multiline(initial, options)`](door-edit_multiline.md) returns owned UTF-8 text. The initial
  CP437 capacity includes the terminator and defaults to 4096 bytes.
  Choose `text_format::paragraphs`, `lines`, `ftsc` or `no_wrap`. An optional
  menu callback returns true to finish or false to resume editing.
* [`input_bytes(capacity, low, high)`](door-input_bytes.md) echoes bytes within an inclusive
  range. [`answer_byte(choices)`](door-answer_byte.md) accepts one-byte choices including Enter.
  [`key_byte(wait)`](door-key_byte.md) uses the LF-filtered queue. A nonblocking zero result
  cannot distinguish NUL from an empty queue. [`menu_bytes(path, choices, false)`](door-menu_bytes.md) stops waiting at end of file and returns an optional character.
* [`read_byte_event(timeout, mode)`](door-read_byte_event.md) returns an optional `byte_event` with
  `byte`, `extended` and `source`. Modes are `input_mode::translated`,
  `raw_controls` and `raw` for wire bytes, or `cp437` and `cp437_raw_controls`
  for CP437. Finish or clear partial decoded input before menus, editors or chat.

## Deadlines and services

```cpp
auto deadline = d.elapsed() + 2s;
auto request = d.request_reservation("Scores");
if (request.wait_until(deadline)) {
    // Update the shared file while this scope owns the reservation.
}
```

[`elapsed()`](door-elapsed.md) returns milliseconds since native startup. Pass an absolute
session deadline to [`read_event_until(deadline)`](door-read_event_until.md),
[`read_byte_event_until(deadline, mode)`](door-read_byte_event_until.md) or [`request.wait_until(deadline)`](reservation-wait_until.md).
A [pending request](door-request_reservation.md) keeps its place after a timeout. Poll with
[`wait_for(0ms)`](reservation-wait_for.md), retry with another duration, or call [`wait()`](reservation-wait.md) to block.
[`release()`](reservation-release.md) and scope exit cancel pending requests or release acquired ones.

[`eight_bit()`](door-eight_bit.md) and [`set_eight_bit(enabled)`](door-set_eight_bit.md) query and override framing.
[`set_dtr(raised)`](door-set_dtr.md) controls a supported modem. [`autodetect()`](door-autodetect.md) probes ANSI
and RIP, discards pending input and returns updated terminal information.
[`local_display_is_tty()`](door-local_display_is_tty.md) queries the operator display. [`chat()`](door-chat.md) starts
operator chat. [`set_unsolicited_output(enabled)`](door-set_unsolicited_output.md) returns the previous state
and rejects changes while a suppression guard is active.

[`spawn(path, args, environment, mode)`](door-spawn.md) takes owned argument strings,
including the executable name in the first slot. Omit the environment
to inherit it or pass a vector of `name=value` strings. The default
`child_mode::wait` returns the child exit status. With `asynchronous` a
successful launch returns zero on Windows and Unix. [`run_command(command)`](door-run_command.md) uses the
platform command interpreter. Only pass trusted commands.

## Local bitmap display

```cpp
auto image = d.open_bitmap({320, 200, 2, 4, 3});
std::vector<unsigned char> pixels(320 * 200);
const rgb palette[] = {{0, 0, 0}, {0, 180, 255}};
pixels[100 * 320 + 160] = 1;
image.present(pixels, palette);
if (auto event = image.wait(20ms); event && std::holds_alternative<close_request>(*event))
    image.close();
```

[`open_bitmap`](door-open_bitmap.md) selects a mode. The mode gives width, height, palette size and optional display aspect.
Pass an optional stride in bytes to [`present`](bitmap-present.md) for padded rows. A frame
borrows both spans only for that call. Use [`pointer_visible(bool)`](bitmap-pointer_visible.md) to
control the pointer. [`wait`](bitmap-wait.md) returns an optional variant of `char32_t`,
`extended_key`, `mouse_event` or `close_request`. Mouse coordinates use
logical pixels. [`pressed(mouse_button::left)`](mouse_event-pressed.md) tests a held button.
[Close](bitmap-close.md) on a close request. Scope exit closes the bitmap as well.
An unavailable window backend raises `errc::unsupported`.

## Windows console personalities

Use [`enable_personalities(personality::standard)`](door_builder-enable_personalities.md) or choose `one_row`,
`pcboard`, `remote_access` or `wildcat`. Register a custom name with
[`add_personality(name, top, bottom, handler)`](door_builder-add_personality.md) before opening. The output
rows are zero-based and inclusive. The handler receives a
`personality_action`. Use [`d.set_personality(name)`](door-set_personality.md) and
[`d.set_status_line(status_line::normal)`](door-set_status_line.md) for live selection.

Static Windows console builds also provide `opendoors::console` for
[local personality output](../personality/index.md). It exposes
[`add_key`](console-add_key.md), [`remove_key`](console-remove_key.md), [`refresh`](console-refresh.md), optional [`user_age`](console-user_age.md), [`status_text`](console-status_text.md),
[`set_status_text`](console-set_status_text.md), [`set_cursor`](console-set_cursor.md), [`set_attribute`](console-set_attribute.md), [`print`](console-print.md), [`write_encoded`](console-write_encoded.md),
[`read_cells`](console-read_cells.md) and [`write_cells`](console-write_cells.md).
Serialize these calls with other session operations. You can also use them
in a personality callback. The DLL omits those symbols.
