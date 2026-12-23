# Python resource and helper methods

[Door operations](operations.md) · [Types](types.md) · [Startup](startup.md)

Enter each resource once with `with`. Work on the session thread and
leave nested contexts in reverse order. The original door remains available.
Only the innermost resource handle can perform resource operations. A
closed or covered handle raises `OwnershipError`. Context exit attempts
cleanup even after an exception and groups cleanup failures with the body error.

## Reservation

[request_reservation](Door-request_reservation.md) queues a ticket.
[reservation](Door-reservation.md) acquires one before executing the body.

| Call | Result |
| --- | --- |
| `ticket.poll() -> bool` | Scan once, returning True if acquired. |
| `ticket.wait(timeout: timedelta | None = None) -> bool` | Wait indefinitely or for a relative interval, including zero for one scan. |
| `ticket.wait_until(deadline: timedelta) -> bool` | Wait until an absolute [elapsed](Door-elapsed.md) time. An expired deadline leaves an unacquired request pending without scanning. |

False preserves queue position. An invalid wait raises a validation error.
A failed registry scan may detach the ticket. Leave the block before
requesting another. Close every protected file before the ticket exits.

```python
from datetime import timedelta

with door.request_reservation("scores") as ticket:
    end = door.elapsed + timedelta(seconds=3)
    if ticket.poll() or ticket.wait_until(end):
        with open("scores.dat", "rb") as scores:
            data = scores.read()
```

## Popup

`popup.choose() -> int | PopupResult` opens the menu on the first call and
resumes the previous selection on subsequent calls. See [popup_menu](Door-popup_menu.md)
for bounds, shortcuts, results and validation. A cancelled or horizontally
dismissed menu starts over on the next call. A selected item stays visible
until the [popup](Door-popup.md) block ends.

```python
from opendoors import PopupMenu

with door.popup(PopupMenu(1, 1, ["^Help", "E^xit"])) as popup:
    if popup.choose() == 0:
        door.popup_menu(PopupMenu(5, 10, ["Press Enter to return"]))
```

## Bitmap

[bitmap](Door-bitmap.md) temporarily switches the local display. The remote
input queue remains available through the original door.

```python
image.present(pixels: bytes, stride: int, palette: Sequence[tuple[int, int, int]]) -> None
image.set_pointer_visible(visible: bool) -> None
image.wait(timeout: timedelta | None = None, *, until: timedelta | None = None) -> BitmapEvent | None
```

Supply one palette index per pixel, left to right from the top. Stride
includes padding and must cover a row. The last row can omit trailing
padding. Supply exactly the requested number of RGB triples, each component
0–255. Invalid dimensions, palette counts or indices fail before display.
Hiding the pointer leaves mouse input enabled.

Wait indefinitely, poll with zero, set a relative timeout or supply a
session deadline. A timeout gives `None`. Inspect [BitmapEvent](types.md#bitmapevent)
for a key, motion, button snapshot, wheel delta or close request. Leave the
block on close. An unavailable backend raises `Unsupported`.

```python
from datetime import timedelta

with door.bitmap(2, 2, 2) as image:
    image.set_pointer_visible(False)
    image.present(bytes([0, 1, 1, 0]), 2, [(0, 0, 0), (255, 255, 255)])
    event = image.wait(timedelta(seconds=2))
    if event and event.kind == "wheel":
        print(event.wheel)
```

## ChatControl

Capture [door.chat_control](Door-chat_control.md) before starting chat.
`control.is_active() -> bool` checks the native chat flag.
`control.end() -> None` asks the current loop to stop. Both work in an
owner-thread callback. After shutdown the flag is false and stopping is
harmless. Foreign-thread access raises `OwnershipError`.

```python
from opendoors import OperatorKey

control = door.chat_control
door.bind_key(OperatorKey(147), control.end)
```

## PersonalityContext

`PersonalityContext.has_console_helpers() -> bool` checks for static Windows
console support. The remaining calls require a live
[personality handler](startup.md#operator-callbacks).
Unavailable helpers raise `Unsupported`. A retained panel loses access when
the callback returns.

| Member | Effect |
| --- | --- |
| `panel.add_key(key: OperatorKey) -> None` | Register a hotkey for personality events. Duplicates or exhausted slots fail. |
| `panel.remove_key(key: OperatorKey) -> bool` | Release a personality key. Application bindings remain protected. |
| `panel.user_age` | Native age as an integer or `None` without a usable birth date. |
| `panel.status_text` | Read or assign shared text of up to 79 CP437 bytes. |
| `panel.set_cursor(row: int, column: int) -> None` | Move the local cursor within the zero-based 80 by 25 viewport. |
| `panel.set_attribute(attribute: int) -> None` | Choose an IBM attribute byte. |
| `panel.print(text: str) -> None` | Write strict CP437 text. |
| `panel.write_bytes(data: bytes) -> None` | Write local CP437 bytes with native control processing. |
| `panel.read_cells(rect: Rect) -> list[Cell]` | Copy an inclusive rectangle in row-major order. |
| `panel.write_cells(rect: Rect, cells: Sequence[Cell]) -> None` | Replace the rectangle with exactly one cell per position. |

Screen calls work only during DISPLAY and UPDATE. Keep coordinates in bounds.
Encoding errors, invalid rectangles and cell count mismatches can surface
through [check_callbacks](Door-check_callbacks.md).

```python
from opendoors import PersonalityEvent

def panel_handler(event, value, panel):
    if event in (PersonalityEvent.DISPLAY, PersonalityEvent.UPDATE):
        panel.set_cursor(23, 0)
        panel.set_attribute(0x1f)
        panel.print("Local status")
```

## Encoding

`encoding.encode_text(text: str, *, replacement: bytes | None = None) -> bytes` and
`encoding.decode_bytes(data: bytes) -> str` use strict OpenDoors CP437 or
UTF-8 conversion independently of a session’s replacement policy.
Invalid UTF-8 or an unrepresentable character raises `UnicodeError`.
For CP437, use `replacement=b"*"` to substitute a single byte or
`replacement=b""` to omit unmappable characters. Embedded NUL bytes
are preserved. The default `None` keeps strict conversion.
For normal Python codecs, the enum also works as the encoding argument.

```python
from opendoors import Encoding

raw = Encoding.CP437.encode_text("Café")
assert Encoding.CP437.decode_bytes(raw) == "Café"
assert raw == "Café".encode(Encoding.CP437)
assert Encoding.CP437.encode_text("A🔑B", replacement=b"*") == b"A*B"
assert Encoding.CP437.encode_text("A🔑B", replacement=b"") == b"AB"
```

## Secret

`Secret(value)` hides the enclosed value in ordinary string and debug
representations. `secret.expose()` returns the underlying bytes or integer.
This provides display redaction only. Keep snapshots and serialized data private.

```python
has_password = bool(door.user.password.expose())
```

## Prompt

`Prompt.day(index)` takes 0–6, starting on Sunday.
`Prompt.month(index)` takes 1–12, starting in January. Both return
selector pairs and reject invalid indices. `Prompt.log(message)` selects
a [LogMessage](types.md#logmessage). Log and screen selectors are distinct
even where their names coincide. Follow the
[template rules](services.md#messages-and-templates).

```python
from opendoors import LogMessage, Prompt

door.set_prompt(Prompt.day(0), "Sunday")
door.set_prompt(Prompt.log(LogMessage.EXIT_CODE), "Exit {code}")
```

## Configuration vocabulary

`ConfigKeyword.default_name()` and `CustomLine.default_name()` return the
original native spelling as a string. Call them on individual enum members.
Use [config_keyword](Door-config_keyword.md) and [custom_line](Door-custom_line.md)
to see active overrides.

```python
from opendoors import ConfigKeyword, CustomLine

assert ConfigKeyword.SYSTEM_NAME.default_name() == "SystemName"
assert CustomLine.USER_NAME.default_name() == "UserName"
```

## split_command_line

Call `opendoors.split_command_line(command: bytes) -> list[bytes]` before
initialization. Once startup is claimed use
[door.split_command_line](Door-split_command_line.md)
with the same byte syntax and limits. The module function then raises
`OwnershipError`. An embedded NUL raises `ValueError`.

```python
from opendoors import split_command_line

args = split_command_line(b"-n 2")[1:]
```
