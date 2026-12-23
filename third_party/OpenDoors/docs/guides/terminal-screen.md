# Terminal and screen model

An OpenDoors session may have two displays: the remote user's terminal and the
local operator's OpenDoors screen. They are related, but they are not assumed to
have the same dimensions.

High-level display functions maintain a virtual representation of the remote
screen. Its size is established from
[`od_control.user_screenwidth`](../reference/control/caller.md) and
[`od_control.user_screen_length`](../reference/control/caller.md), subject to
the legacy local-screen minimum. The local display shows the portion which fits
in its own output area. Content outside that local area remains available to
remote screen operations such as
[`od_gettext()`](../reference/api/od_gettext.md) and the extended save/restore
functions.

Direct calls to the lower-level `ODScrn` interface affect the local display
only. They do not modify the remote screen model. This prevents local status or
operator output from leaking into data later returned or restored by the
high-level screen APIs.

## Larger local text screens

On Windows and Unix, set
[`od_control.user_screenwidth`](../reference/control/caller.md#user_screenwidth)
and [`od_control.user_screen_length`](../reference/control/caller.md#user_screen_length)
before [`od_init()`](../reference/api/od_init.md) to give a standalone door
a larger drawing area. The built-in text presenters support up to 255
columns and 255 rows, with the standard dimensions as the minimum.
The host terminal or window can show less than the full area if its
viewport is smaller.

A Windows console door with an expanded drawing area uses it for application
output and omits the fixed-layout operator status lines. Standard console
sessions offer those status lines. DOS local mode uses the existing 80×25
video mode and status-line layout. Use the extended snapshot API to save and
restore a larger drawing area.

## Display modes

Plain text output works for every connection. Functions which position the
cursor, manipulate rectangular screen areas, draw windows, or scroll arbitrary
regions require ANSI or AVATAR terminal support unless their individual page
states otherwise. A RIP flag alone does not enable these text operations.
The current mode is reported through fields such as
[`od_control.user_ansi`](../reference/control/caller.md),
[`user_avatar`](../reference/control/caller.md), and
[`user_rip`](../reference/control/caller.md).

Coordinates are one-based. Functions which accept a rectangle use inclusive
left, top, right, and bottom edges.

## Raw and interpreted output

[`od_disp_str()`](../reference/api/od_disp_str.md) and
[`od_printf()`](../reference/api/od_printf.md) are the normal choices for text.
[`od_disp_emu()`](../reference/api/od_disp_emu.md) interprets terminal escape
sequences while updating the screen model.
[`od_disp()`](../reference/api/od_disp.md) takes an explicit buffer length and
can suppress local echo. Output sent without local echo is omitted from the
virtual screen.

The legacy [`od_save_screen()`](../reference/api/od_save_screen.md) interface
retains its fixed 80-column save format for source and binary compatibility. New
code which needs the complete remote screen should obtain the required size with
[`od_save_screen_size()`](../reference/api/od_save_screen_size.md) and use
[`od_save_screen_ex()`](../reference/api/od_save_screen_ex.md) and
[`od_restore_screen_ex()`](../reference/api/od_restore_screen_ex.md).

## Socket output

On Unix and Windows, OpenDoors puts inherited raw and Telnet sockets
in nonblocking mode during initialization. This also affects the BBS's
copy of the socket. A BBS that needs blocking I/O must restore it when
it takes over the connection again.

On TCP connections, OpenDoors saves the inherited `TCP_NODELAY` setting,
enables it for the session, and restores the original value on normal
close.

For compound drawing operations such as [`od_puttext()`](../reference/api/od_puttext.md)
and [`od_draw_box()`](../reference/api/od_draw_box.md), the outermost
call collects text, cursor movements and color changes in one buffer.
It sends the accumulated bytes before returning to the door. OpenDoors
allocates the buffer on the first write, starting at 1 KiB and doubling
the capacity as needed. Each flush releases the buffer.

OpenDoors also flushes before invoking an application callback. Each
display call made by the callback finishes its own output before returning
to the callback. The interrupted operation then resumes with an empty
buffer. For example, a callback can print a message and immediately
call [`od_send()`](../reference/api/od_send.md) with a zero timeout.

Interactive routines send prompts before waiting for input. File display
flushes after each line or partial line, so memory use stays independent
of file size. Simulated modem output flushes before each pacing delay.

Display writes are synchronous. A socket write times out after one
second without progress. Each successful partial write restarts that
interval. A timed drain also limits the total wait. A failed display
flush discards the unsent remainder. Display functions do not return a
resume offset.
For a stream that needs an overall timeout and a byte count, use
[`od_send()`](../reference/api/od_send.md).

## Character translation

### Sending bytes

When [`od_control.od_cp437_to_utf8_out`](../reference/control/connection.md#od_cp437_to_utf8_out)
is enabled, display functions convert outgoing CP437 text to UTF-8. This
includes [`od_putch()`](../reference/api/od_putch.md) and
[`od_disp()`](../reference/api/od_disp.md), even with local echo disabled.
For example, the single CP437 byte `0x82` for **é** becomes the two UTF-8
bytes `0xC3 0xA9`. The screen model keeps the original CP437 character.

[`od_send()`](../reference/api/od_send.md) is the only public remote output
function that bypasses this conversion when it is enabled. Use it for
already encoded text or binary data. It reports how many input bytes the
transport accepted and leaves the screen model unchanged.

### Receiving text and bytes

`BBSDEV.DRP` and `DOORDROP.INI` select the input encoding automatically. For other UTF-8
connections, call [`od_set_input_utf8(TRUE)`](../reference/api/od_set_input_utf8.md).
The output option above is independent. Local keyboards retain their
platform's CP437 mapping.

| Read on a UTF-8 connection | Result for é | Result for 😀 |
| --- | --- | --- |
| [`od_get_key()`](../reference/api/od_get_key.md) or normal byte event | `82` | skipped |
| [`GETIN_UNICODE`](../reference/constants/input.md#getin_unicode) events | U+00E9 | U+1F600 |
| [`GETIN_UTF8`](../reference/constants/input.md#getin_utf8) byte events | `C3 A9` | `F0 9F 98 80` |
| [`GETIN_RAW`](../reference/constants/input.md#getin_raw) byte events | `C3 A9` | `F0 9F 98 80` |

Use the same event functions for Unicode and legacy input.

```c
tODInputEvent event;
if(od_get_input(&event, OD_NO_TIMEOUT, GETIN_UNICODE))
{
    if(event.EventType == EVENT_EXTENDED_KEY)
        handle_key((unsigned char)event.chKeyPress);
    else
        handle_character(event.dwCodePoint);
}
```

If a read times out partway through a character, the next decoded read can
complete it. A raw byte read can retrieve the pending bytes instead.
If a raw read consumes a leading byte, the next CP437 read skips orphaned
continuation bytes. To discard pending input entirely, use
[`od_clear_keybuffer()`](../reference/api/od_clear_keybuffer.md).

To read remote bytes
without interpreting escape sequences or control keys, pass
[`GETIN_RAW`](../reference/constants/input.md#getin_raw) to
[`od_get_input()`](../reference/api/od_get_input.md) or
[`od_get_input_until()`](../reference/api/od_get_input_until.md).
The UTF-8 bytes for **é** arrive as two separate character events.

```c
tODInputEvent event;

if (od_get_input(&event, 1000, GETIN_RAW)
    && event.bFromRemote && event.EventType == EVENT_CHARACTER)
{
    process_byte((unsigned char)event.chKeyPress);
}
```

Check the function's return value to distinguish a received NUL from a
timeout. The queue also carries local keys, so check the event source before
passing a byte to a protocol parser. Avoid [`od_get_key()`](../reference/api/od_get_key.md)
for byte streams because it discards line feeds.

### Reading input from the language bindings

Use the regular event method for Unicode. The character is a C++ `char32_t`,
a Python one-character `str`, a Go `rune` or a Rust `char`. Each binding
also offers byte events with the input source and extended keys intact.

| Binding | Unicode event | CP437 with control shortcuts | CP437 with literal Ctrl-letter keys | Wire bytes without key translation |
| --- | --- | --- | --- | --- |
| [C++20](../reference/cpp/door-read_byte_event.md) | `d.read_event()` | `input_mode::cp437` | `input_mode::cp437_raw_controls` | `input_mode::raw` |
| [Python](../reference/python/Door-read_byte_event.md) | `d.read_event()` | `InputMode.CP437` | `InputMode.CP437_RAW_CONTROL` | `InputMode.RAW` |
| [Go](../reference/go/Door-ReadInput.md) | `d.ReadEvent()` | `od.CP437Input` | `od.CP437PreserveControls` | `od.RawInput` |
| [Rust](../reference/rust/Door-read_byte_event.md) | `d.read_event()` | `InputMode::Cp437` | `InputMode::Cp437RawControl` | `InputMode::Raw` |

Pass the mode to `read_byte_event` or Go's `ReadInput`. Both CP437 modes
translate terminal key sequences and skip malformed or unmappable characters.
Both also translate remote DEL (`0x7f`) to an extended Delete key. Use raw
mode to preserve the byte.
A raw read after a timeout returns any buffered UTF-8 prefix first. A key
already translated and held for the next event must be consumed through the
event API before switching to a raw stream.

For standalone CP437 conversion with a replacement byte or omission, see
[C++20](../reference/cpp/encode_cp437.md), [Python](../reference/python/resources.md#encoding),
[Go](../reference/go/EncodeCP437.md) and [Rust](../reference/rust/Encoding-encode_with.md).

### Telnet connections

On Windows and Unix-like systems, `DOOR32.SYS` type 2 passes OpenDoors
a live Telnet connection. OpenDoors requests a single
[RFC 859 STATUS](https://www.rfc-editor.org/rfc/rfc859.html) report from
the client and continues without waiting. It does not renegotiate BINARY.
A valid report replaces both fallback directions for subsequent I/O.
The client's `WILL BINARY` enables receive and `DO BINARY` enables transmit.
An omitted direction uses NVT.

Until a valid report arrives, including when the client declines or ignores
the request, OpenDoors uses the first applicable setting in this order.

1. The last valid [`-TELNETBINARY` option](../reference/api/od_parse_cmd_line.md#recognized-options)
   or successful [`od_set_telnet_binary_fallback()`](../reference/api/od_set_telnet_binary_fallback.md) call, whichever came last.
2. The `OPENDOORS_TELNET_BINARY` environment variable.
3. `NONE` if neither setting has a valid value.

| Value | Client to door | Door to client |
| --- | --- | --- |
| `NONE` | NVT | NVT |
| `RX` | Binary | NVT |
| `TX` | NVT | Binary |
| `BOTH` | Binary | Binary |

For example, use `-TELNETBINARY RX` if the BBS accepted binary input from
the client but never agreed to send binary output. Choose the fallback
carefully for doors that exchange binary records immediately on startup.
A later reply cannot recover bytes already translated.
Use [`od_get_telnet_binary()`](../reference/api/od_get_telnet_binary.md)
to check the current directions and whether the peer has reported them.

NVT input delivers CR immediately and discards one following LF or NUL,
even across reads. Binary input preserves all three bytes individually.
NVT output adds NUL after a lone CR. Binary output leaves CR unchanged.
In both modes OpenDoors doubles IAC on output, decodes doubled IAC on
input and consumes Telnet commands before queuing input, including for
[`GETIN_RAW`](../reference/constants/input.md#getin_raw). Plain sockets such as `BBSDEV.DRP` socket sessions and
`-SOCKET` use none of this Telnet processing.
