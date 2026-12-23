# Go session settings, editors and operator display

Import the package as `od "github.com/RealDeuce/OpenDoors/v6/go/opendoors"`.
The examples use the `*od.Door` supplied by [Config.Run](Config-Run.md).
All screen positions, rectangle edges, item numbers and port numbers use
zero-based indexing. Rectangle edges are inclusive. Check the error before
using a result. The [session ownership rules](index.md#session-ownership)
also apply to callbacks and temporary handles.

## Startup and live settings

[`Config.RunWith`](Config-RunWith.md) ·
[`Setup.Validate`](Setup-Validate.md) ·
[`SplitCommandLine`](SplitCommandLine.md) ·
[`Door.Settings`](Door-Settings.md) ·
[`Door.UpdateSettings`](Door-UpdateSettings.md)

Use `Config.RunWith` to pass optional launcher settings and callbacks.
It validates both `Config` and `Setup` before claiming the session. You
can also call `setup.Validate()` separately to check the options.

```go
cfg := od.Config{Program: "Library"}
setup := od.Setup{
    UseDefaultConfig: true,
    BeforeInit: func(s *od.Settings) error {
        s.Options.Disabled |= od.DisableNamePrompt
        s.Options.Copyright = "Example BBS"
        s.Colors.MenuTitle = 0x1e
        return nil
    },
}
return cfg.RunWith(setup, func(d *od.Door) error {
    return d.Print("Welcome to the library!")
})
```

| Setup field | When to use it |
| --- | --- |
| `ConfigFile`, `UseDefaultConfig` | Read a named native configuration file or try the default `door.cfg`. Use trusted files. |
| `Port *byte`, `EightBit *bool` | Select COM1 with `new(byte(0))` or supply a framing default with `new(true)`. Nil leaves the choice to OpenDoors. |
| `BeforeInit func(*Settings) error` | Edit the initial values after Config, port and framing defaults. An error stops startup. |
| `Arguments []string` | Apply the [native option grammar](../api/od_parse_cmd_line.md) after BeforeInit. Omit the program name. Help and malformed options can terminate the process. |
| `GUICommandLine *string` | Supply the raw WinMain argument string in a Windows GUI executable. Use Arguments in console programs. A subsystem mismatch is fatal in V6. |
| `EnableLog` | Enable native startup logging with the configured or default name. `Config.LogFile` also supports explicit, checked opening. |
| `Hooks`, `HotKeys`, `DefaultPersonality`, `DefaultDraw`, `MultiplePersonalities`, `Personalities` | Install operator services before initialization. |

`SplitCommandLine(text)` returns a copied `[]string` and an error. It omits
the program name. Windows uses Windows quoting rules. Unix splits on
whitespace and treats quotes literally.

Native initialization supplies defaults and reads launcher records. It
replaces many prompts, box characters and paging settings. Use
`d.Settings()` for a detached snapshot after startup. The snapshot includes
private caller records, so avoid logging the whole value. Use
`d.UpdateSettings(func(*od.Settings) error)` to commit changes. The callback
receives a copy. An error or failed validation leaves the original intact.
Calling Door methods inside the callback returns `ErrBusy`.

```go
return d.UpdateSettings(func(s *od.Settings) error {
    s.Prompts.PressKey = "Press Enter to return"
    s.Options.Paging = od.PageDuringHours
    s.Options.PageStartMinute = 8 * 60
    s.Options.PageEndMinute = 22 * 60
    s.Colors.MenuHighlight = 0x1f
    return nil
})
```

| Settings group | Data and rules |
| --- | --- |
| `Caller`, `System`, `Event` | [Caller and BBS records](../control/caller.md), including byte arrays, counters, dates, event schedule, terminal flags and EMSI data. Only fields supported by the active drop-file writer persist at exit. |
| `Connection` | [Port, transport, buffers, node, launcher format and encoding](../control/connection.md). Configure before initialization. The handle is borrowed. |
| `State` | Read-only [runtime state](../control/runtime.md), including attribute, last input, error, chat and time deduction. Run owns returning shutdown. |
| `Options` | [Policy, configuration keywords, log templates, time limits and display](../control/customization.md). Use `DisableFlags`, `PagePolicy`, `Box*` and `Exit*` indices. ForceLocal is a startup setting. Time balances are minutes, inactivity is in seconds and the legacy key latency field is ignored. |
| `Keys`, `Prompts`, `Colors` | Local key bindings, operator messages, month and day names, menu, listing and chat attributes. Use Setup.HotKeys to bind Go actions. |
| `Windows` | Borrowed application icon handle and show command. Set these before startup on Windows. |

See the [field-by-field settings reference](settings.md) for units, encoded
limits, array indices and update restrictions. The Go fields carry an `od` tag naming the corresponding member of
[the C record](../control/index.md). Use `go doc opendoors.CallerSettings`
and the other group types to inspect the mapping. The binding converts
legacy text from CP437 and BBSDEV identity fields from UTF-8. Paths use
native bytes on Unix and ASCII on Windows. Fixed text fields reserve space
for a terminator. Use trusted format templates for time, status and log
messages. Keep their original conversion types and argument order.

## Drawing and windows

[`Door.ReadCells`](Door-ReadCells.md) ·
[`Door.WriteCells`](Door-WriteCells.md) ·
[`Door.ScrollWithoutClear`](Door-ScrollWithoutClear.md) ·
[`Door.ScreenSnapshotSize`](Door-ScreenSnapshotSize.md) ·
[`Door.SaveLocalScreen`](Door-SaveLocalScreen.md) ·
[`Door.RestoreLocalScreen`](Door-RestoreLocalScreen.md) ·
[`Door.WithWindow`](Door-WithWindow.md) ·
[`Door.ParseAttribute`](Door-ParseAttribute.md) ·
[`Door.PrintMarkup`](Door-PrintMarkup.md) ·
[`Door.Repeat`](Door-Repeat.md)

| Door method | Behavior |
| --- | --- |
| `ReadCells(r Rect) ([]Cell, error)` | Copy every cell in row-major order. |
| `WriteCells(r Rect, cells []Cell) error` | Write exactly one rune and attribute per cell, preserving the cursor. |
| `ScrollWithoutClear(r Rect, distance int) error` | Allow ANSI to omit clearing. Redraw all exposed rows immediately. AVATAR may still clear them. |
| `ScreenSnapshotSize() (int, error)` | Report the storage needed by [SaveScreen](Door-SaveScreen.md). |
| `SaveLocalScreen() (*LocalScreen, error)`, `RestoreLocalScreen(*LocalScreen) error` | Capture and restore the legacy 80-column local presentation. Use a session snapshot for a larger remote display. |
| `Repeat(ch rune, count int) error` | Draw repeated CP437 characters with AVATAR compression when available. |
| `ParseAttribute(description string) (byte, error)` | Parse color names, for example `bright yellow on blue`. |
| `PrintMarkup(text string) error` | Interpret configured native color delimiters. Percent signs are literal. Only pass trusted markup. |

`WithWindow` draws a bordered box inside the first 80 by 25 cells and
restores the previous contents on return, error or panic. Nest calls for
overlapping windows. Drawing coordinates remain relative to the active
screen. The window must be at least three cells wide and high.

```go
area := od.Rect{Left: 4, Top: 2, Right: 36, Bottom: 7}
style := od.WindowStyle{Title: "Library", Border: 0x1f, Heading: 0x1e, Interior: 0x17}
return d.WithWindow(area, style, func() error {
    if err := d.SetCursor(4, 7); err != nil {
        return err
    }
    if err := d.Print("Press any key"); err != nil {
        return err
    }
    _, err := d.ReadKey()
    return err
})
```

## Menus, files and editors

[`Door.EditText`](Door-EditText.md) ·
[`EditorMenu.Popup`](EditorMenu-Popup.md) ·
[`Door.EditField`](Door-EditField.md) ·
[`Door.ReadLineRange`](Door-ReadLineRange.md) ·
[`Door.Choose`](Door-Choose.md) ·
[`Door.ReadKeyByte`](Door-ReadKeyByte.md) ·
[`Door.PollByte`](Door-PollByte.md) ·
[`Door.Popup`](Door-Popup.md) ·
[`Door.ClosePopup`](Door-ClosePopup.md) ·
[`Door.HotkeyMenu`](Door-HotkeyMenu.md) ·
[`Door.ShowMenu`](Door-ShowMenu.md) ·
[`Door.SendFileSection`](Door-SendFileSection.md) ·
[`Door.ListFiles`](Door-ListFiles.md)

Complete or clear any partial decoded input before switching to a native
prompt. These editors and hotkeys use CP437 bytes. Use [ReadLine](Door-ReadLine.md)
for decoded Unicode line input.

* `SendFileSection(path, name string) error` displays the section beginning
  with `@#name`. The 253-byte name uses prefix matching. `ListFiles(path string) error`
  displays a FILES.BBS index or directory. An empty path selects the current directory.
* `HotkeyMenu(path, choices string, wait bool) (rune, bool, error)` accepts
  Enter as `"\r"`. `ShowMenu(path, choices)` returns after display without
  waiting. A missing file or no choice returns false with a nil error.
* `Popup(PopupMenu) (int, error)` accepts up to 21 items of 76 cells each.
  Prefix a hotkey with `^`. Check for `PopupCancel`, `PopupLeft` or
  `PopupRight` before indexing. Use `AllowCancel` or `PullDown` to enable
  these results. With `Keep`, a selection retains the menu. Resume with
  just its `Level` (0–10) or call `ClosePopup(level)` to restore the screen.
* `ReadLineRange(capacity int, low, high byte) (string, error)` filters the
  line by byte range. `Choose(choices string) (rune, error)` accepts control
  characters among its choices. `ReadKeyByte()` waits for a byte and
  `PollByte()` adds a boolean for availability. The native queue filters LF
  and cannot distinguish a zero byte from no key during a poll.
* `EditField(Field) (string, EditAction, error)` uses a [field mask](../api/od_edit_str.md)
  of up to 80 positions, for example `"##"`. Set Row, Column, Normal,
  Highlight and Blank for placement and styling. A Value enables existing
  text editing. Combine FieldOptions with `|`. Branch on `EditAccept`,
  `EditCancel`, `EditPrevious` and `EditNext` to navigate a form.
* `EditText(initial string, options TextEditor) (string, error)` supports
  `ParagraphBreaks`, `LineBreaks`, `FTSCMessage` and `NoWordWrap`. The default
  area is 80 by 23. Capacity counts bytes excluding the terminator. Zero
  starts with room for at least 4096 bytes. Grow permits reallocation.

Escape or Ctrl-Z finishes multiline editing by default. For a custom menu,
see the [Save, Continue and Discard example](Door-EditText.md#example) and
use the temporary `EditorMenu` while the editor is suspended. Return true to
finish, false to resume or an error to stop and propagate it.

```go
text, err := d.EditText("", od.TextEditor{
    Grow: true,
    OnMenu: func(m *od.EditorMenu) (bool, error) {
        i, err := m.Popup(od.PopupMenu{Items: []string{"^Save", "^Continue"}})
        return i == 0, err
    },
})
if err != nil {
    return err
}
return d.Printf("Message length in UTF-8 bytes %d", len(text))
```

## Clock, transport and shared files

[`Door.Elapsed`](Door-Elapsed.md) ·
[`Door.ReadEventUntil`](Door-ReadEventUntil.md) ·
[`Door.ReadInput`](Door-ReadInput.md) ·
[`Door.ReadInputUntil`](Door-ReadInputUntil.md) ·
[`Door.RequestReservation`](Door-RequestReservation.md) ·
[`Reservation.Wait`](Reservation-Wait.md) ·
[`Reservation.WaitUntil`](Reservation-WaitUntil.md) ·
[`Reservation.Close`](Reservation-Close.md) ·
[`Door.EightBit`](Door-EightBit.md) ·
[`Door.SetEightBit`](Door-SetEightBit.md) ·
[`Door.DetectTerminal`](Door-DetectTerminal.md) ·
[`Door.SetDTR`](Door-SetDTR.md) ·
[`Door.SetUnsolicitedOutput`](Door-SetUnsolicitedOutput.md) ·
[`Door.Finish`](Door-Finish.md)

`Elapsed() (time.Duration, error)` reads the native session clock. Use one
absolute deadline across multiple operations. `ReadEventUntil(end)` returns
the same results as [ReadEventTimeout](Door-ReadEventTimeout.md). Use
`ReadInput(mode, timeout)` or `ReadInputUntil(mode, end)` for a single
`Input` with Source, Byte and Extended fields, an availability boolean and an
error. Choose `PreserveControls`, `TranslateControls` or `RawInput` for
escape-only translation, control shortcuts or remote bytes. `CP437Input` and
`CP437PreserveControls` filter the input to CP437.

```go
ticket, err := d.RequestReservation("scores")
if err != nil {
    return err
}
defer ticket.Close()
now, err := d.Elapsed()
if err != nil {
    return err
}
ok, err := ticket.WaitUntil(now + time.Second)
if err != nil {
    return err
}
if !ok {
    return od.ErrTimeout
}
// Finish and flush protected writes before releasing the ticket.
return ticket.Close()
```

Configure `Config.Registry` first. `Wait(timeout)` uses a relative duration,
including zero to poll and `WaitForever`. A timeout leaves the ticket queued.
`Close` cancels or releases it. Only one request can be live. Prefer
[WithReservation](Door-WithReservation.md) for a single bounded wait.

* `EightBit()` and `SetEightBit(enabled)` read and override character framing.
  Telnet BINARY directions are separate.
* `DetectTerminal()` returns a refreshed Terminal after probing missing ANSI
  and RIP capabilities. Probing can discard queued input.
* `SetDTR(high)` controls a serial signal. Lowering it on a socket closes
  the connection.
* `SetUnsolicitedOutput(enabled)` returns the previous state and an error.
  Restoring output can dispatch pending warnings or end the session.
* `Finish(level int32, hangup bool)` passes an exit level and disconnect
  choice to native cleanup. Run returns to Go. The application controls its
  process exit code.

## Operator services and child processes

[`Door.LocalDisplayIsTTY`](Door-LocalDisplayIsTTY.md) ·
[`Door.Chat`](Door-Chat.md) ·
[`Door.OpenLog`](Door-OpenLog.md) ·
[`Door.SetPersonality`](Door-SetPersonality.md) ·
[`Door.SetStatusLine`](Door-SetStatusLine.md) ·
[`Door.RunProgram`](Door-RunProgram.md) ·
[`Door.StartProgram`](Door-StartProgram.md) ·
[`Door.RunCommand`](Door-RunCommand.md)

`LocalDisplayIsTTY()` checks the operator presentation. `Chat()` starts
sysop chat. The local operator can end it with Escape. `OpenLog(path)`
starts logging later in a session. An empty path uses the configured name.

See [operator callbacks and personalities](callbacks.md) for signatures,
execution rules and console examples. Use `Setup.Hooks` for synchronous callbacks and `Setup.HotKeys` for up
to 16 operator actions. `HookContext.Settings` and `UpdateSettings` work
inside the callback. A retained context expires on return. Door methods
cannot reenter an active native operation. Windows Help and Configure
callbacks can run on the UI thread and must queue session work for the
owner. A panic inside a hook is propagated after session cleanup.

| Hook | Purpose |
| --- | --- |
| `ConfigLine`, `Argument`, `Flag`, `Usage` | Handle configuration lines, unknown launcher options and help. Flag returns true to consume an option without an argument. |
| `MissingFile` | Supply custom settings or return true for local operation. |
| `Kernel`, `LocalInput`, `TimeMessage` | Observe cooperative servicing, local key codes or time messages. Installing TimeMessage takes over warning display. |
| `BeforeChat`, `AfterChat`, `BeforeShell`, `AfterShell`, `BeforeExit` | Handle operator actions and shutdown. BeforeChat can cancel chat by returning false. |

`SetPersonality(name)` selects a registered console personality.
`SetStatusLine(index)` selects normal (0), alternate (1–7) or hidden (8).
Use Standard, OneRow, PCBoard, RemoteAccess or Wildcat for the built-in
default. To supply a custom fallback instead, set `Setup.DefaultDraw`.
This leaves all seven slots free for named personalities with a Draw callback.
The temporary Console offers Settings and UpdateSettings plus Bounds,
SetCursor, SetAttribute, Printf,
ReadCells, WriteCells, AddKey, RemoveKey, Age, RequestUpdate, StatusText
and SetStatusText. These [local drawing helpers](../personality/index.md)
require the bundled Windows console build. Unsupported operations report
`ErrUnsupported`.

Use trusted executables and arguments. `RunProgram(Program)` returns the
child's 16-bit exit status and a launch error. A nonzero status is a result.
Args excludes the program name. Set Argv0 to override Path in that slot.
Nil Env inherits the environment, an empty slice clears it and a populated
slice replaces it. `StartProgram` requests asynchronous launch and returns
only an error. `RunCommand(line)` accepts platform command text, invoking a
shell on Unix. Never concatenate caller input into a shell command.

## Bitmap display

[`Door.WithBitmap`](Door-WithBitmap.md) ·
[`Bitmap.Present`](Bitmap-Present.md) ·
[`Bitmap.Wait`](Bitmap-Wait.md) ·
[`Bitmap.SetPointerVisible`](Bitmap-SetPointerVisible.md)

Use `WithBitmap(mode, work)` with a window-capable [SDK](../../guides/building.md)
and the `opendoors_system` build tag. The default bundled console build,
silent sessions and unavailable windows return `ErrUnsupported`. The
window returns to text mode when work returns or panics. All copies of
the bitmap expire together. Remote terminal output remains available.

```go
mode := od.BitmapMode{Size: image.Pt(320, 200), Aspect: image.Pt(4, 3), Colors: 2}
return d.WithBitmap(mode, func(b *od.Bitmap) error {
    frame := image.NewPaletted(image.Rect(0, 0, 320, 200),
        color.Palette{color.Black, color.White})
    frame.SetColorIndex(160, 100, 1)
    if err := b.Present(frame); err != nil {
        return err
    }
    _, _, err := b.Wait(time.Second)
    return err
})
```

Leave Aspect zero to use the pixel dimensions. Present accepts a complete
`*image.Paletted` with 1–256 colors, including padded subimages. It consumes
the pixels and RGB palette before returning. `SetPointerVisible(bool)`
controls the pointer. `Wait(timeout)` returns a BitmapEvent, an availability
boolean and an error. Handle keyboard, pointer movement, button, wheel and
close events. Position is in logical pixels, with (-1, -1) outside the image.
