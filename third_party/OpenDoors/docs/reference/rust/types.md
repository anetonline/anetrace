# Rust types, fields and options

<!-- Generated from rust/opendoors/src by rust/tools/manual.py. -->

[Rust guide](../../guides/rust.md) · [Session methods](index.md) · [Display and input](terminal.md) · [Binary I/O and services](services.md)

These names are exported by `opendoors`. Field types follow the field name. For a variant such as `Wheel.horizontal`, match the enclosing enum and destructure the named field. Durations use `std::time::Duration`.

## AsyncDoor

Executor-independent asynchronous access to a single [`Door`](#door).  Enable the `async` feature. Construct the session and any non-Send hooks inside [`AsyncDoor::open`](AsyncDoor-open.md). The worker polls the kernel while the application awaits other work. Dropping the handle requests background cleanup. Await [`AsyncDoor::finish`](AsyncDoor-finish.md) to observe shutdown errors.

Methods · [`call`](AsyncDoor-call.md) · [`clear_input`](AsyncDoor-clear_input.md) · [`clear_screen`](AsyncDoor-clear_screen.md) · [`connection`](AsyncDoor-connection.md) · [`drain_notifications`](AsyncDoor-drain_notifications.md) · [`elapsed`](AsyncDoor-elapsed.md) · [`finish`](AsyncDoor-finish.md) · [`hangup`](AsyncDoor-hangup.md) · [`inactivity`](AsyncDoor-inactivity.md) · [`open`](AsyncDoor-open.md) · [`poll`](AsyncDoor-poll.md) · [`poll_event`](AsyncDoor-poll_event.md) · [`print`](AsyncDoor-print.md) · [`println`](AsyncDoor-println.md) · [`read_event`](AsyncDoor-read_event.md) · [`read_event_timeout`](AsyncDoor-read_event_timeout.md) · [`read_event_until`](AsyncDoor-read_event_until.md) · [`read_key`](AsyncDoor-read_key.md) · [`read_line`](AsyncDoor-read_line.md) · [`reset_inactivity`](AsyncDoor-reset_inactivity.md) · [`shutdown`](AsyncDoor-shutdown.md) · [`sleep`](AsyncDoor-sleep.md) · [`system`](AsyncDoor-system.md) · [`terminal`](AsyncDoor-terminal.md) · [`time_remaining`](AsyncDoor-time_remaining.md) · [`user`](AsyncDoor-user.md)

## Bitmap

Exclusive operator display. Dropping restores the text display and pointer.

Methods · [`close`](Bitmap-close.md) · [`door`](Bitmap-door.md) · [`present`](Bitmap-present.md) · [`set_pointer_visible`](Bitmap-set_pointer_visible.md) · [`wait`](Bitmap-wait.md)

## BitmapEvent

Input from the operator window. Remote input remains on the door queue.

Related types · [`ByteKey`](#bytekey) · [`MouseAction`](#mouseaction) · [`MouseButtons`](#mousebuttons)

| Member | Meaning |
| --- | --- |
| `Key(ByteKey)` | A key from the local graphics window, before text decoding. |
| `Mouse` | A pointer change with the current coordinates and button state. |
| `Mouse.action: MouseAction` | Change that triggered this event. |
| `Mouse.position: Option<(u32, u32)>` | Zero-based logical pixel coordinates, absent outside the image. |
| `Mouse.buttons: MouseButtons` | All buttons held at the time of the event. |
| `Close` | Drop the bitmap before returning to text or opening another. |

## BitmapMode

Indexed local graphics. One byte per pixel, up to 256 colors.

Methods · [`aspect`](BitmapMode-aspect.md) · [`new`](BitmapMode-new.md)

| Member | Meaning |
| --- | --- |
| `width: u32` | Logical image width in pixels. |
| `height: u32` | Logical image height in pixels. |
| `colors: u16` | Number of palette entries addressable by the pixel buffer. |
| `aspect_ratio: Option<(u32, u32)>` | None fits the logical image without changing its proportions. |

## Border

CP437 frame glyphs. A zero bottom or right inherits the top or left the next time OpenDoors paints a frame.

| Member | Meaning |
| --- | --- |
| `upper_left: u8` | CP437 byte for the top left corner. |
| `top: u8` | Byte repeated along the top edge. |
| `upper_right: u8` | CP437 byte for the top right corner. |
| `left: u8` | Byte repeated down the left edge. |
| `lower_left: u8` | CP437 byte for the bottom left corner. |
| `lower_right: u8` | CP437 byte for the bottom right corner. |
| `bottom: u8` | Bottom edge byte. Zero reuses the top edge. |
| `right: u8` | Right edge byte. Zero reuses the left edge. |

## ByteEvent

A wire byte, CP437 byte or translated extended key.

Related types · [`ByteKey`](#bytekey) · [`InputSource`](#inputsource)

| Member | Meaning |
| --- | --- |
| `source: InputSource` | Where the byte or key was entered. |
| `key: ByteKey` | Input after the requested key translation. |

## ByteKey

A wire or CP437 byte, or a translated extended key.

Related types · [`Key`](#key)

| Member | Meaning |
| --- | --- |
| `Byte(u8)` | One input byte, including zero in raw mode. |
| `Extended(Key)` | A named key or [`Key::Extended`](#key). Never contains [`Key::Char`](#key). |

## Cell

A cell in the active session screen.

| Member | Meaning |
| --- | --- |
| `character: char` | One glyph representable in a CP437 screen cell. |
| `attribute: u8` | IBM byte combining foreground, background and intensity or blink. |

## ChatControl

Cloneable, owner-thread access to the chat stop flag. May be used inside a synchronous application callback without reentering V6.

Methods · [`end`](ChatControl-end.md) · [`is_active`](ChatControl-is_active.md)

## ChatDecision

Decision returned by the before-chat callback.

| Member | Meaning |
| --- | --- |
| `Enter` | Enter the native chat loop. |
| `Cancel` | Skip the input loop. The after-chat callback still runs. |

## Color

IBM PC palette. A bright background can blink on legacy terminals.

| Member | Meaning |
| --- | --- |
| `Black` | IBM palette index 0, black. |
| `Blue` | IBM palette index 1, blue. |
| `Green` | IBM palette index 2, green. |
| `Cyan` | IBM palette index 3, cyan. |
| `Red` | IBM palette index 4, red. |
| `Magenta` | IBM palette index 5, magenta. |
| `Brown` | IBM palette index 6, brown. |
| `Grey` | IBM palette index 7, light grey. |
| `DarkGrey` | IBM palette index 8, dark grey. |
| `LightBlue` | IBM palette index 9, bright blue. |
| `LightGreen` | IBM palette index 10, bright green. |
| `LightCyan` | IBM palette index 11, bright cyan. |
| `LightRed` | IBM palette index 12, bright red. |
| `LightMagenta` | IBM palette index 13, bright magenta. |
| `Yellow` | IBM palette index 14, yellow. |
| `White` | IBM palette index 15, bright white. |

## ColorMarkup

Markers used only by color-aware formatted output. Each marker must encode as one nonzero CP437 byte. A missing marker disables that form.

| Member | Meaning |
| --- | --- |
| `delimiter: Option<char>` | Surround a color description. Takes priority if both markers match. |
| `attribute_prefix: Option<char>` | Introduce a single attribute byte. |
| `ColorMarkup::DISABLED` | Treat both marker forms as ordinary text. |

## ColorWord

Keywords in native color descriptions, including synonyms and modifiers.

| Member | Meaning |
| --- | --- |
| `Black` | Keyword for black. |
| `Blue` | Keyword for blue. |
| `Green` | Keyword for green. |
| `Cyan` | Keyword for cyan. |
| `Red` | Keyword for red. |
| `Magenta` | Keyword for magenta. |
| `Yellow` | Keyword for yellow. |
| `White` | Keyword for white. |
| `Brown` | Keyword for brown. |
| `Grey` | Keyword for grey. |
| `Bright` | Modifier for high-intensity foreground text. |
| `Flashing` | Modifier for blinking text on compatible terminals. |

## CommMethod

Transport selected by the native session.

| Member | Meaning |
| --- | --- |
| `Local` | Local operation with no remote driver. |
| `Fossil` | Legacy FOSSIL communications driver. |
| `Internal` | Legacy direct UART driver. |
| `Win32` | Windows serial device. |
| `Door32` | Door32 communications driver. |
| `Socket` | Connected network socket. |
| `Stdio` | Standard input and output or an inherited Unix stream. |
| `Other(u8)` | Unrecognized native communications method number. |

## Communications

Snapshot of transport selection and native settings. This struct is non-exhaustive.

Related types · [`CommMethod`](#commmethod) · [`SerialOptions`](#serialoptions)

| Member | Meaning |
| --- | --- |
| `method: CommMethod` | Driver currently selected by OpenDoors. |
| `serial: SerialOptions` | Configured serial defaults, even when using another transport. |
| `uses_socket: bool` | Whether the launch requested socket handling. |
| `handle: Option<usize>` | Nonzero launcher or builder identifier for diagnostics only. It can outlive the connection. Zero, including a launch on stdin, yields None. |
| `disable_dtr_command: String` | Modem command configured for dropping DTR at hangup. |

## ConfigFile

Optional V6 configuration component. Disabled until [`DoorBuilder::config_file`](DoorBuilder-config_file.md).

| Member | Meaning |
| --- | --- |
| `Default (default)` | Try door.cfg in the working directory. Missing is allowed. |
| `Required(PathBuf)` | Try the supplied path, then its basename. V6 exits if both fail. |

## ConfigKeyword

A built-in configuration keyword.

Methods · [`default_name`](ConfigKeyword-default_name.md)

| Member | Meaning |
| --- | --- |
| `Node` | Set the node number. Default spelling is `Node`. |
| `BbsDir` | Set the drop-file search path. Default spelling is `BBSDir`. |
| `DoorDir` | Change the working directory for the door. Default spelling is `DoorDir`. |
| `LogFileName` | Select the activity log path. Default spelling is `LogFileName`. |
| `DisableLogging` | Disable native activity logging. Default spelling is `DisableLogging`. |
| `SundayPagingHours` | Set the Sunday paging interval. Default spelling is `SundayPagingHours`. |
| `MondayPagingHours` | Set the Monday paging interval. Default spelling is `MondayPagingHours`. |
| `TuesdayPagingHours` | Set the Tuesday paging interval. Default spelling is `TuesdayPagingHours`. |
| `WednesdayPagingHours` | Set the Wednesday paging interval. Default spelling is `WednesdayPagingHours`. |
| `ThursdayPagingHours` | Set the Thursday paging interval. Default spelling is `ThursdayPagingHours`. |
| `FridayPagingHours` | Set the Friday paging interval. Default spelling is `FridayPagingHours`. |
| `SaturdayPagingHours` | Set the Saturday paging interval. Default spelling is `SaturdayPagingHours`. |
| `MaximumDoorTime` | Cap the door time in minutes. Default spelling is `MaximumDoorTime`. |
| `SysopName` | Override the operator name. Default spelling is `SysopName`. |
| `SystemName` | Override the BBS name. Default spelling is `SystemName`. |
| `SwappingDisable` | Disable legacy process swapping. Default spelling is `SwappingDisable`. |
| `SwappingDir` | Set the legacy swap directory. Default spelling is `SwappingDir`. |
| `SwappingNoEms` | Exclude expanded memory from legacy swapping. Default spelling is `SwappingNoEMS`. |
| `LockedBps` | Override the line rate in bits per second. Default spelling is `LockedBPS`. |
| `SerialPort` | Override the serial port number. Default spelling is `SerialPort`. |
| `CustomFileName` | Select a custom drop file to read. Default spelling is `CustomFileName`. |
| `CustomFileLine` | Map the next record line using [`CustomLine`](#customline). Default spelling is `CustomFileLine`. |
| `InactivityTimeout` | Set the idle timeout in seconds. Default spelling is `InactivityTimeout`. |
| `PageDuration` | Set the paging duration in seconds. Default spelling is `PageDuration`. |
| `ChatUserColor` | Choose the caller chat attribute. Default spelling is `ChatUserColour`. |
| `ChatSysopColor` | Choose the operator chat attribute. Default spelling is `ChatSysopColour`. |
| `FileListTitleColor` | Set the listing heading attribute. Default spelling is `FileListTitleColour`. |
| `FileListNameColor` | Set the filename attribute. Default spelling is `FileListNameColour`. |
| `FileListSizeColor` | Set the file size attribute. Default spelling is `FileListSizeColour`. |
| `FileListDescriptionColor` | Set the file description attribute. Default spelling is `FileListDescriptionColour`. |
| `FileListOfflineColor` | Set the offline file attribute. Default spelling is `FileListOfflineColour`. |
| `Personality` | Select an operator display personality. Default spelling is `Personality`. |
| `NoFossil` | Disable legacy FOSSIL driver detection. Default spelling is `NoFossil`. |
| `PortAddress` | Set the UART base address in hexadecimal. Default spelling is `PortAddress`. |
| `PortIrq` | Set the UART interrupt request number. Default spelling is `PortIRQ`. |
| `ReceiveBuffer` | Set the input buffer size in bytes. Default spelling is `ReceiveBuffer`. |
| `TransmitBuffer` | Set the output buffer size in bytes. Default spelling is `TransmitBuffer`. |
| `PagePromptColor` | Set the listing continuation prompt attribute. Default spelling is `PagePromptColour`. |
| `LocalMode` | Force a local session. Default spelling is `LocalMode`. |
| `PopupMenuTitleColor` | Set the popup title attribute. Default spelling is `PopupMenuTitleColour`. |
| `PopupMenuBorderColor` | Set the popup frame attribute. Default spelling is `PopupMenuBorderColour`. |
| `PopupMenuTextColor` | Set the popup item attribute. Default spelling is `PopupMenuTextColour`. |
| `PopupMenuKeyColor` | Set the popup shortcut attribute. Default spelling is `PopupMenuKeyColour`. |
| `PopupMenuHighlightColor` | Set the selected item attribute. Default spelling is `PopupMenuHighlightColour`. |
| `PopupMenuHighKeyColor` | Set the selected shortcut attribute. Default spelling is `PopupMenuHighKeyColour`. |
| `NoFifo` | Disable legacy UART FIFO buffering. Default spelling is `NoFIFO`. |
| `FifoTriggerSize` | Choose the receive FIFO threshold. Default spelling is `FIFOTriggerSize`. |
| `DisableDtr` | Replace the modem command used to drop DTR. Default spelling is `DisableDTR`. |
| `NoDtrDisable` | Disable the modem DTR script. Default spelling is `NoDTRDisable`. |
| `ConfigKeyword::ALL` | All 49 entries in native order. |

## Connection

Connection state observed when the door checks for a caller. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `Local` | The session uses local input and output. |
| `Connected` | A remote caller is present. |
| `Disconnected` | The remote carrier has been lost. |

## CustomLine

A CustomFileLine field in a custom drop file.

Methods · [`default_name`](CustomLine-default_name.md)

| Member | Meaning |
| --- | --- |
| `Ignore` | Skip one input line. Default spelling is `Ignore`. |
| `ComPort` | Read a one-based serial port number. Default spelling is `ComPort`. |
| `FossilPort` | Read a zero-based FOSSIL port number. Default spelling is `FossilPort`. |
| `ModemBps` | Read the connection rate in bits per second. Default spelling is `ModemBPS`. |
| `LocalMode` | Apply the native local-mode flag for this platform. Default spelling is `LocalMode`. |
| `UserName` | Read the complete caller name. Default spelling is `UserName`. |
| `UserFirstName` | Start the caller name with the given name. Default spelling is `UserFirstName`. |
| `UserLastName` | Append a surname to the caller name. Default spelling is `UserLastName`. |
| `Alias` | Read the caller alias. Default spelling is `Alias`. |
| `HoursLeft` | Add remaining hours to the session balance. Default spelling is `HoursLeft`. |
| `MinutesLeft` | Add remaining minutes to the session balance. Default spelling is `MinutesLeft`. |
| `SecondsLeft` | Add remaining seconds, truncated to whole minutes. Default spelling is `SecondsLeft`. |
| `Ansi` | Read the ANSI capability flag. Default spelling is `ANSI`. |
| `Avatar` | Read the AVATAR capability flag. Default spelling is `AVATAR`. |
| `PagePausing` | Read the pause-at-page-boundaries preference. Default spelling is `PagePausing`. |
| `ScreenLength` | Read the terminal height in rows. Default spelling is `ScreenLength`. |
| `ScreenClearing` | Read the screen-clearing preference. Default spelling is `ScreenClearing`. |
| `Security` | Read the caller access level. Default spelling is `Security`. |
| `City` | Read the caller location. Default spelling is `City`. |
| `Node` | Read the BBS node number. Default spelling is `Node`. |
| `SysopName` | Read the full operator name. Default spelling is `SysopName`. |
| `SysopFirstName` | Start the operator name with the given name. Default spelling is `SysopFirstName`. |
| `SysopLastName` | Append a surname to the operator name. Default spelling is `SysopLastName`. |
| `SystemName` | Read the BBS name. Default spelling is `SystemName`. |
| `Rip` | Read the RIP capability flag. Default spelling is `RIP`. |
| `CustomLine::ALL` | All 25 entries in native order. |

## CustomLogin

Startup data from an application-defined drop file. Rates and ports can be configured on [`DoorBuilder`](#doorbuilder). Zero baud means local operation.

Related types · [`Graphics`](#graphics)

| Member | Meaning |
| --- | --- |
| `name: String` | Caller name supplied to the session. |
| `location: String` | Caller location for the status display. |
| `security: u16` | BBS access level for this caller. |
| `minutes: u16` | Initial session time in whole minutes. |
| `graphics: Graphics` | Graphics capabilities reported for the terminal. |
| `baud: u32` | Connection speed in bits per second. Zero requests local mode. |

## Destination

Which displays receive output. Each operation lists supported destinations.

| Member | Meaning |
| --- | --- |
| `Local` | Send output to the operator display only. |
| `Remote` | Send output to the remote caller only. |
| `Both` | Send output to both local and remote displays. |

## DisplayStyle

IBM attributes for built-in chat, prompts, local messages and menus.

Related types · [`Border`](#border)

| Member | Meaning |
| --- | --- |
| `border: Border` | Frame characters used when drawing a window. |
| `chat_operator: u8` | Attribute for text entered by the operator in chat. |
| `chat_caller: u8` | Attribute for text entered by the caller in chat. |
| `page_prompt: u8` | Attribute for the operator paging prompt. |
| `local_window: u8` | Attribute for local message windows. |
| `menu_title: u8` | Attribute for popup titles. |
| `menu_border: u8` | Attribute for popup frames. |
| `menu_text: u8` | Attribute for unselected menu labels. |
| `menu_hotkey: u8` | Attribute for shortcuts on unselected items. |
| `menu_selected: u8` | Attribute for the highlighted menu label. |
| `menu_selected_hotkey: u8` | Attribute for the highlighted item's shortcut. |

## Door

Exclusive ownership of the process's single OpenDoors session.  A door stays on one application thread. Shutdown consumes it. Dropping an active door attempts cleanup without reporting errors.

## DoorBuilder

Settings accumulated before the one native initialization attempt.

## DropFileFormat

Effective source of the session record. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `DorInfo` | DORINFO definition file, including node-specific names. |
| `ExitInfo` | Standard EXITINFO.BBS extended record. |
| `RemoteAccess1` | RemoteAccess 1.x EXITINFO.BBS layout. |
| `RemoteAccess2` | RemoteAccess 2.x EXITINFO.BBS layout. |
| `QuickBbs275` | QuickBBS 2.75 EXITINFO.BBS layout. |
| `Chain` | CHAIN.TXT caller record. |
| `Spitfire` | Spitfire SFDOORS.DAT record. |
| `CallInfo` | CALLINFO.BBS caller record. |
| `Gap` | GAP layout of DOOR.SYS. |
| `DoorWay` | DoorWay layout of DOOR.SYS. |
| `Wildcat` | Wildcat layout of DOOR.SYS. |
| `TriBbs` | TRIBBS.SYS caller record. |
| `Door32` | DOOR32.SYS, which can supply an existing connection. |
| `BbsDev` | BBSDev launcher record. |
| `DoorDrop` | DOORDROP.INI launcher record. |
| `Custom` | Fields supplied by a custom reader or configuration mapping. |
| `None` | No native door information file was selected. |
| `Other(u8)` | Unrecognized native format code, preserved for inspection. |

## DropFileInfo

Observed drop-file properties. The library selects writeback from these values, so a live session cannot change them.

Related types · [`DropFileFormat`](#dropfileformat)

| Member | Meaning |
| --- | --- |
| `format: DropFileFormat` | Format selected by the native reader. |
| `extended: bool` | The BBS provided an EXITINFO.BBS record. |
| `remote_access: bool` | The extended record uses the RemoteAccess 1.x or 2.x layout. |

## EditAction

How a formatted field finished editing.

| Member | Meaning |
| --- | --- |
| `Accepted` | The caller accepted the current field contents. |
| `Cancelled` | The native editor restored the starting contents. |
| `Previous` | Move to the previous field in field mode. |
| `Next` | Move to the next field in field mode. |

## EditedField

One edited byte field. Decode with [`Encoding::decode`](Encoding-decode.md) if appropriate.

Related types · [`EditAction`](#editaction)

| Member | Meaning |
| --- | --- |
| `action: EditAction` | How the caller left the field. |
| `bytes: Vec<u8>` | Resulting field contents without the native terminator. |

## EditedText

Contents and final usable byte capacity of a multiline edit.

| Member | Meaning |
| --- | --- |
| `bytes: Vec<u8>` | Final text without the native terminator. |
| `capacity: usize` | Usable bytes after any buffer growth, excluding the terminator. |

## EditorInput

Character policy for [`Door::edit_field_with_input`](Door-edit_field_with_input.md) and [`Door::edit_multiline_with_input`](Door-edit_multiline_with_input.md).

| Member | Meaning |
| --- | --- |
| `Normal (default)` | Preserve the native editor's original character rules. |
| `Cp437` | Allow CP437 Latin letters in text classes and all high bytes in printable positions. |
| `Unrestricted` | Accept bytes 0x20 through 0xff unchanged in editable positions. Keep literals and commands. |

## Encoding

Encoding used on the remote connection. V6 screen cells use CP437. Allow for additional encodings when matching the connection type. Include a wildcard arm when matching.

Methods · [`decode`](Encoding-decode.md) · [`encode`](Encoding-encode.md) · [`encode_with`](Encoding-encode_with.md)

| Member | Meaning |
| --- | --- |
| `Cp437` | IBM PC code page 437, one byte per character. |
| `Utf8` | UTF-8 text on the connection, with CP437 cells in the native screen. |

## EncodingErrors

Policy for text that cannot be represented by the selected codec.

| Member | Meaning |
| --- | --- |
| `Strict (default)` | Return [`Error::Encoding`](#error) on a failed conversion. |
| `Replace` | Use '?' for outgoing CP437 and U+FFFD for malformed UTF-8 input. |

## Error

Failures that the wrapper or native toolkit can positively identify. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `HelpRequested` | The portable argument parser encountered a help flag. Display [`USAGE`](#usage). |
| `AlreadyInitialized` | The process has already attempted to initialize OpenDoors. |
| `CallbackPanicked` | A Rust callback panicked and the binding caught it at the native boundary. |
| `SessionEnded` | OpenDoors has ended the session. Stop using session operations. |
| `Disconnected` | The remote connection was lost. |
| `TimeExpired` | Reserved for backends that can identify the cause of shutdown. V6 reports [`Error::SessionEnded`](#error) even when the clock expires. |
| `NoAnsi` | The operation requires screen capabilities the terminal lacks. |
| `SectionNotFound` | The selected display file contained no matching section. |
| `Timeout` | The operation exceeded its wait limit. |
| `Initialization` | Native initialization failed before a usable session was established. |
| `InvalidParameter(&'static str)` | The named input failed validation. |
| `Encoding` | Input is malformed or a character cannot be represented with the selected codec. |
| `Unsupported(&'static str)` | The named operation is unavailable on this platform, build or transport. |
| `Native` | An operation failed with a native diagnostic. |
| `Native.operation: &'static str` | Name of the operation that failed. |
| `Native.code: i32` | Native diagnostic number reported by the library. |
| `Io(io::Error)` | An underlying I/O operation failed. Inspect the wrapped error for details. |
| `Cleanup` | The application and the following release or shutdown both failed. |
| `Cleanup.application: Box<Error>` | Original failure from the application or operation. |
| `Cleanup.cleanup: Box<Error>` | Additional error while releasing a resource or ending the session. |

## EventStatus

BBS event state. Preserve unknown values on round trips.

| Member | Meaning |
| --- | --- |
| `Deleted` | The BBS marked this event as deleted. |
| `Enabled` | The event is scheduled to run. |
| `Disabled` | The event is defined but inactive. |
| `Other(u8)` | An unrecognized status byte retained from the record. |

## ExitLevels

Exit codes used by V6 for library-initiated shutdown.

| Member | Meaning |
| --- | --- |
| `critical: u8` | Fatal library error during initialization or operation. |
| `carrier_lost: u8` | Unexpected loss of the remote carrier. |
| `hangup: u8` | Operator-requested disconnection. |
| `time_expired: u8` | Exhausted session time balance. |
| `inactivity: u8` | Inactivity timeout. |
| `return_to_bbs: u8` | Operator request to return control to the host. |
| `normal: u8` | Ordinary completion. |

## ExitPolicy

Process exit behavior and native status codes for automatic shutdown.

Related types · [`ExitLevels`](#exitlevels)

| Member | Meaning |
| --- | --- |
| `levels: Option<ExitLevels>` | None uses the V6 defaults with fatal startup status 1. |
| `terminate_on_automatic_exit: bool` | Allow V6 to terminate the process on automatic shutdown. Rust destructors do not run in this case. Explicit cleanup still returns. |

## Feature

Independent OpenDoors feature switches. The startup-only switches are immutable after initialization.

| Member | Meaning |
| --- | --- |
| `DropFiles` | Discover and load a drop file at startup. |
| `CarrierDetection` | Monitor the remote carrier and respond to disconnects. |
| `TimeLimit` | End the session when the BBS time balance expires. |
| `LocalOverride` | Let a zero rate reported at startup select local mode. |
| `DriverRate` | Set a FOSSIL driver rate during startup. |
| `LocalInput` | Accept ordinary local keys into the caller queue. |
| `OperatorKeys` | Allow operator commands. Disabling these also blocks ordinary local keys. |
| `DtrScript` | Run the Win32 modem shutdown script for an owned serial port. |
| `NamePrompt` | Ask for the caller name at startup when needed. |

## FieldOptions

Options for [`Door::edit_field`](Door-edit_field.md). Coordinates are zero-based. Use `..FieldOptions::default()` for ordinary editing.

| Member | Meaning |
| --- | --- |
| `row: u16` | Zero-based row of the field. |
| `column: u16` | Zero-based column of the first character. |
| `normal: u8` | IBM text attribute for the inactive field. |
| `highlight: u8` | IBM text attribute while editing. |
| `blank: char` | CP437 fill character or password mask. |
| `no_redraw: bool` | Skip ordinary initial and final redraws. |
| `field_mode: bool` | Allow navigation to previous and next fields. |
| `strict: bool` | Keep class positions aligned by restricting insertion and deletion. |
| `password: bool` | Display the mask in place of entered characters. |
| `allow_cancel: bool` | Permit Escape to cancel and restore the initial value. |
| `require_full: bool` | Accept only a complete field. |
| `auto_enter: bool` | Try to accept immediately when full. |
| `auto_delete: bool` | Replace the initial value on the first ordinary key. |
| `keep_blank: bool` | Retain fill characters on screen after editing. |
| `fixed_literals: bool` | Keep quoted literals visible and fixed in position. |
| `leave_blank: bool` | Return empty when only leading literals were entered. |
| `show_size: bool` | Omit the extra displayed cursor cell. |

## FifoTrigger

UART receive interrupt threshold, in bytes.

| Member | Meaning |
| --- | --- |
| `Default (default)` | Let the UART driver select its interrupt threshold. |
| `One` | Trigger when one byte is available. |
| `Four` | Trigger at four buffered bytes. |
| `Eight` | Trigger at eight buffered bytes. |
| `Fourteen` | Trigger at fourteen buffered bytes. |
| `Other(u8)` | Unrecognized setting reported by a launcher. Rejected on input. |

## FileDisplay

File display and terminal emulation policy. Start with [`Door::file_display`](Door-file_display.md) to preserve the caller's page preference and configured colors. This struct is non-exhaustive.

Related types · [`ListingColors`](#listingcolors)

| Member | Meaning |
| --- | --- |
| `page_pausing: bool` | Prompt for continuation at page boundaries. |
| `allow_pause: bool` | Let the caller pause and resume file output. |
| `allow_stop: bool` | Let the caller interrupt the display before the end. |
| `remote_access_codes: bool` | Interpret RemoteAccess and QuickBBS substitutions in trusted output. |
| `simulate_modem: bool` | Pace emulated output to simulate the modem rate. |
| `colors: ListingColors` | IBM text attributes used for FILES.BBS listings. |

## FlowControl

Hardware flow control for a numbered serial port.

| Member | Meaning |
| --- | --- |
| `Default (default)` | Let the serial driver select its flow control. |
| `RtsCts` | Use hardware request-to-send and clear-to-send signals. |
| `None` | Disable hardware flow control. |

## FrameHook

GUI callback invoked by the Windows frame thread.

```rust
pub type FrameHook = Box<dyn Fn() + Send + Sync + 'static>;
```

## Graphics

Defaults for a session without a launcher-supplied graphics mode.

| Member | Meaning |
| --- | --- |
| `ansi: bool` | Enable ANSI escape sequences. |
| `avatar: bool` | Enable AVATAR control sequences. |
| `rip: bool` | Enable Remote Imaging Protocol graphics. |

## HEADER_VERSION

Major, minor and patch of the OpenDoors header used by this binding. This compile-time value does not query the library loaded at runtime.

`const HEADER_VERSION: (u8, u8, u8)`

## Hook

An application callback retained until session cleanup.

```rust
pub type Hook<T = ()> = Box<dyn Fn() -> T + 'static>;
```

## Hooks

Select synchronous callbacks. Unset fields preserve the native defaults. Keep handlers short and send work to the application via a channel. Help and configuration run on the Windows frame thread. A callback must never reenter OpenDoors. See [`Door::check_callbacks`](Door-check_callbacks.md) for panic handling.

Related types · [`ChatDecision`](#chatdecision) · [`FrameHook`](#framehook) · [`Hook`](#hook) · [`MissingFile`](#missingfile) · [`OperatorKey`](#operatorkey) · [`TimeMessageHook`](#timemessagehook)

| Member | Meaning |
| --- | --- |
| `before_exit: Option<Hook>` | Run as native shutdown begins. |
| `before_chat: Option<Hook<ChatDecision>>` | Decide whether to enter the chat loop. |
| `after_chat: Option<Hook>` | Run after chat, including a cancelled entry. |
| `before_shell: Option<Hook>` | Run before entering the operator shell. |
| `after_shell: Option<Hook>` | Run when control returns from the shell. |
| `kernel: Option<Hook>` | Run during kernel processing. Avoid blocking the session. |
| `help: Option<FrameHook>` | Handle the Windows frame's Help menu command. |
| `configure: Option<FrameHook>` | Handle the Windows frame's configuration command. |
| `missing_file: Option<Hook<MissingFile>>` | Choose how to proceed when startup cannot find a drop file. |
| `local_input: Option<Box<dyn Fn(OperatorKey)>>` | Observe unconsumed operator input before ordinary queue delivery. |
| `time_message: Option<TimeMessageHook>` | Replace normal display of time and inactivity messages. The argument is borrowed for this callback and includes native formatting. |

## Inactivity

Whole-second inactivity limit and advance warning. A zero warning is silent.

Methods · [`new`](Inactivity-new.md)

| Member | Meaning |
| --- | --- |
| `timeout: Duration` | Idle interval before disconnection. Zero disables enforcement. |
| `warning: Duration` | Lead time before timeout. Zero suppresses the warning. |
| `Inactivity::DISABLED` | Turn off both enforcement and advance warnings. |

## InputEvent

A decoded keystroke together with its origin. This struct is non-exhaustive.

Related types · [`InputSource`](#inputsource) · [`Key`](#key)

| Member | Meaning |
| --- | --- |
| `source: InputSource` | Where the key was entered. |
| `key: Key` | Decoded character or keyboard command. |

## InputMode

Character encoding and key translation for a single byte event.

| Member | Meaning |
| --- | --- |
| `Normal` | Translate terminal sequences and control shortcuts such as Ctrl-E. |
| `RawControl` | Translate terminal sequences but preserve control bytes. |
| `Raw` | Preserve individual remote bytes, including NUL and Escape. |
| `Cp437` | Translate keys and return only characters representable in CP437. |
| `Cp437RawControl` | Like Cp437, but preserve control bytes such as Ctrl-E. |

## InputSource

Origin of an input event. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `Local` | Operator keyboard or local console. |
| `Remote` | Input received from the caller. |

## InputWait

Choose how long to wait for [`Door::read_byte_event`](Door-read_byte_event.md).

| Member | Meaning |
| --- | --- |
| `Poll` | Check the queue immediately. |
| `Forever` | Wait indefinitely for input. |
| `Timeout(Duration)` | Bound the initial wait. Sequence translation can take additional time. |
| `Until(Duration)` | Bound the whole operation using the clock from [`Door::elapsed`](Door-elapsed.md). |

## Key

A decoded character or a translated keyboard command. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `Char(char)` | One decoded character, including ordinary control characters. |
| `Up` | Up arrow. |
| `Down` | Down arrow. |
| `Left` | Left arrow. |
| `Right` | Right arrow. |
| `Home` | Home key. |
| `End` | End key. |
| `PageUp` | Page Up key. |
| `PageDown` | Page Down key. |
| `Insert` | Insert key. |
| `Delete` | Delete key. |
| `ShiftTab` | Reverse tab from Shift+Tab. |
| `Function(u8)` | Function key numbered 1 to 12. |
| `Extended(u8)` | An extended key without a portable name. |

## LaunchSettings

Effective launch settings after argument, configuration and drop-file processing. This struct is non-exhaustive.

| Member | Meaning |
| --- | --- |
| `drop_file: Option<PathBuf>` | Search path supplied to V6. A discovered file need not appear here. |
| `log_file: PathBuf` | Configured log name even when logging is disabled. |
| `max_time: Option<Duration>` | A zero cap is reported as None. |
| `force_local: bool` | Whether startup explicitly requested local operation. |
| `silent: bool` | Whether startup requested silent presentation. |

## LegacySettings

Compatibility storage. V6 ignores registration, copyright suppression and key latency. Swap settings affect only DOS process launches.

| Member | Meaning |
| --- | --- |
| `registration_name: String` | Legacy registration holder name. |
| `registration_key: u32` | Numeric legacy registration key. |
| `no_copyright: bool` | Stored request to suppress the copyright notice. |
| `max_key_latency: Duration` | Whole milliseconds up to u32::MAX. |
| `swapping_disabled: bool` | Legacy request to keep the door resident during a child process. |
| `no_ems: bool` | Exclude expanded memory from legacy swapping. |
| `swap_path: Option<PathBuf>` | Directory for a legacy swap file, if configured. |

## LineSettings

Effective line configuration. A port number alone does not imply serial I/O. Use [`Door::connection`](Door-connection.md) to distinguish local sessions. This struct is non-exhaustive.

| Member | Meaning |
| --- | --- |
| `port: Option<u16>` | Zero-based port, or None for a negative local marker. |
| `baud: u32` | Line rate. Zero means local, one can indicate stdio or a socket. |
| `connect_speed: u32` | Reported peer rate or the line rate as a fallback. |
| `carrier_detection: bool` | Whether the kernel acts on loss of carrier. |

## ListingColors

IBM-PC attributes used by [`Door::list_files`](Door-list_files.md).

| Member | Meaning |
| --- | --- |
| `title: u8` | Attribute for the listing heading. |
| `name: u8` | Attribute for each filename. |
| `size: u8` | Attribute for the file size. |
| `offline: u8` | Attribute for the offline file indicator. |
| `comment: u8` | Attribute for the file description. |

## LocalScreen

A legacy snapshot of the operator's 80-column text window. Restore it with [`Door::restore_local_screen`](Door-restore_local_screen.md).

## LogMessage

Standard activity log entries. Use with [`Prompt::Log`](#prompt).

| Member | Meaning |
| --- | --- |
| `CarrierLost` | Unexpected loss of carrier. |
| `Hangup` | Operator hangup. |
| `TimeExpired` | Session time exhausted. |
| `Inactivity` | Session ended for lack of input. |
| `ReturnToBbs` | Operator return to the BBS. |
| `ExitCode` | Include `{code}` for the signed exit status. |
| `BeforeShell` | Entry into the operator shell. |
| `AfterShell` | Return from the operator shell. |
| `Paging` | Caller page request. |
| `BeforeChat` | Start of operator chat. |
| `AfterChat` | End of operator chat. |
| `Entry` | Include `{name}` for the caller's name. |
| `ChatReason` | Include `{reason}` for the requested topic. |
| `Exit` | Session exit message without the exit code. |

## MenuAction

What the multiline editor should do after an application menu returns.

| Member | Meaning |
| --- | --- |
| `Resume` | Return to the edit buffer. |
| `Exit` | Finish editing and return the buffer to the application. |

## MenuResult

Outcome of [`Door::hotkey_menu`](Door-hotkey_menu.md).

| Member | Meaning |
| --- | --- |
| `Missing` | The requested menu file could not be opened. |
| `Displayed` | Display finished without a choice in [`MenuWait::DuringDisplay`](#menuwait) mode. |
| `Selected(u8)` | Accepted byte in the spelling supplied by the application. |

## MenuWait

When to accept choices from a display file.

| Member | Meaning |
| --- | --- |
| `DuringDisplay` | Return when display finishes, even without a choice. |
| `Wait` | Keep accepting input until a choice is made. |

## MissingFile

Startup action when the native reader finds no usable drop file.

Related types · [`CustomLogin`](#customlogin)

| Member | Meaning |
| --- | --- |
| `Continue` | Continue normal startup, including fatal failure if data is insufficient. |
| `Local` | Use the native local login path. |
| `Custom(CustomLogin)` | Supply an application-defined login without native drop-file rewrite. |

## MouseAction

Change reported by a local pointer event.

| Member | Meaning |
| --- | --- |
| `Move` | Pointer motion, including dragging with a button held. |
| `Button` | A button changed state. Compare the button snapshot with the previous event. |
| `Wheel` | Signed wheel motion along each axis. |
| `Wheel.horizontal: i32` | Horizontal wheel delta reported by the local display. |
| `Wheel.vertical: i32` | Vertical wheel delta reported by the local display. |

## MouseButtons

Mouse buttons currently held, including both side buttons.

| Member | Meaning |
| --- | --- |
| `left: bool` | Primary mouse button is held. |
| `middle: bool` | Middle mouse button is held. |
| `right: bool` | Secondary mouse button is held. |
| `x1: bool` | First side button is held. |
| `x2: bool` | Second side button is held. |

## MultilineOptions

Buffer and display options for [`Door::edit_multiline`](Door-edit_multiline.md).

Related types · [`Rect`](#rect) · [`TextFormat`](#textformat)

| Member | Meaning |
| --- | --- |
| `area: Option<Rect>` | Inclusive, zero-based rectangle. None uses 80 columns by 23 rows. |
| `format: TextFormat` | How to wrap text and store line breaks. |
| `capacity: usize` | Initial capacity in bytes of text. Excludes the reserved terminator. |
| `grow: bool` | Permit V6 to request additional storage during editing. |

## Notification

Asynchronous facts recorded during native calls, in observation order. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `ChatStarted` | The native before-chat hook ran. |
| `ChatEnded` | The native after-chat hook ran. |
| `TimeMessage(String)` | Native time or inactivity message, truncated to 160 CP437 bytes. |
| `Disconnected` | An explicit carrier check observed a disconnected remote caller. |
| `SessionEnding` | V6 began shutdown. The hook does not identify its cause. |
| `Overflow(usize)` | Number of newer notifications dropped since the previous drain. |

## OperatorKey

An IBM operator keystroke. Extended keys usually have ASCII zero.

Methods · [`new`](OperatorKey-new.md)

| Member | Meaning |
| --- | --- |
| `scan: u8` | IBM keyboard scan code for the physical key. |
| `ascii: u8` | Character byte, usually zero for an extended key. |
| `OperatorKey::DISABLED` | Leave a built-in command unassigned. |

## OperatorKeys

The current built-in mappings. Personalities can change them at startup or on selection. Built-in commands take priority over application keys.

Related types · [`OperatorKey`](#operatorkey)

| Member | Meaning |
| --- | --- |
| `chat: OperatorKey` | Start or end operator chat. |
| `shell: OperatorKey` | Open the operator shell. |
| `return_to_bbs: OperatorKey` | End the session and return control to the BBS. |
| `hangup: OperatorKey` | Disconnect the caller and end the session. |
| `keyboard_toggle: OperatorKey` | Toggle input from the caller's keyboard. |
| `less_time: OperatorKey` | Reduce the caller's time balance. |
| `lockout: OperatorKey` | Invoke the operator lockout command. |
| `more_time: OperatorKey` | Increase the caller's time balance. |
| `status: [OperatorKey; 9]` | Normal, seven alternate displays and hidden. |
| `sysop_next: OperatorKey` | Request that the BBS give the next session to the operator. |

## PageKeys

Case-insensitive responses to the listing continuation prompt.

| Member | Meaning |
| --- | --- |
| `yes: char` | Show the next page. |
| `no: char` | Stop the listing. |
| `nonstop: char` | Continue to the end without further page prompts. |

## PagePolicy

When a caller may page the operator.

| Member | Meaning |
| --- | --- |
| `Never` | Reject all pages. |
| `Always` | Permit pages at any time. |
| `Hours` | Permit pages inside the configured local time window. |

## Paging

Operator paging schedule, audible alert and optional status display.

Related types · [`PagePolicy`](#pagepolicy) · [`StatusLine`](#statusline)

| Member | Meaning |
| --- | --- |
| `policy: PagePolicy` | Whether to consult the time window when a page arrives. |
| `start_minute: u16` | Inclusive local minute after midnight, 0 through 1439. |
| `end_minute: u16` | Exclusive end. Equal times permit all day, earlier ends cross midnight. |
| `beep: Duration` | Whole seconds, up to 255. |
| `status: Option<StatusLine>` | None keeps the current status line while paging. |

## Personality

V6 console personalities. Registered names are case insensitive.

| Member | Meaning |
| --- | --- |
| `Standard` | Standard OpenDoors operator display. |
| `OneRow` | Compact single-row OpenDoors display. |
| `RemoteAccess` | RemoteAccess-style display and operator commands. |
| `Wildcat` | Wildcat-style display and operator commands. |
| `PcBoard` | PCBoard-style display and operator commands. |
| `Named(String)` | Select a registered personality by its case-insensitive name. |

## PersonalityContext

Exclusive access during a personality callback. The screen is available only during display and update, with a zero-based 80 by 25 viewport.

Methods · [`add_key`](PersonalityContext-add_key.md) · [`has_console_helpers`](PersonalityContext-has_console_helpers.md) · [`print`](PersonalityContext-print.md) · [`read_cells`](PersonalityContext-read_cells.md) · [`remove_key`](PersonalityContext-remove_key.md) · [`set_attribute`](PersonalityContext-set_attribute.md) · [`set_cursor`](PersonalityContext-set_cursor.md) · [`set_status_text`](PersonalityContext-set_status_text.md) · [`status_text`](PersonalityContext-status_text.md) · [`user_age`](PersonalityContext-user_age.md) · [`write_bytes`](PersonalityContext-write_bytes.md) · [`write_cells`](PersonalityContext-write_cells.md)

## PersonalityEvent

Operation requested of an application personality.

Related types · [`OperatorKey`](#operatorkey) · [`StatusLine`](#statusline)

| Member | Meaning |
| --- | --- |
| `Initialize` | Prepare the personality for use. |
| `Display(StatusLine)` | Draw the requested status display. |
| `Update(StatusLine)` | Refresh a previously drawn status display. |
| `Hotkey(OperatorKey)` | Handle an operator keystroke. |
| `Deinitialize` | Release personality state when it is deselected. |

## Popup

A menu scoped to [`Door::with_popup`](Door-with_popup.md). Child menus use the next free level.

Methods · [`choose`](Popup-choose.md) · [`door`](Popup-door.md)

## PopupMenu

Popup definition in zero-based screen coordinates. A caret marks the shortcut in each label. Without one the first character is used.

Methods · [`new`](PopupMenu-new.md)

| Member | Meaning |
| --- | --- |
| `row: u16` | Top row of the popup frame, starting at zero. |
| `column: u16` | Left column of the popup frame, starting at zero. |
| `title: Option<&'a str>` | Optional caption in the menu border. |
| `items: &'a [&'a str]` | Menu labels in display order, borrowed for the menu lifetime. |
| `allow_cancel: bool` | Let the caller cancel without choosing an item. |
| `pulldown: bool` | Report left and right navigation to the surrounding menu bar. |

## PopupResult

Selection or navigation request from a popup menu.

| Member | Meaning |
| --- | --- |
| `Selected(usize)` | Zero-based index in the supplied label slice. |
| `Cancelled` | The caller cancelled a menu that allowed cancellation. |
| `Left` | Move to the previous pull-down menu. |
| `Right` | Move to the next pull-down menu. |

## Program

A child program and its individual arguments. Use with [`Door::run_program`](Door-run_program.md) or [`Door::launch_program`](Door-launch_program.md).

Methods · [`arg`](Program-arg.md) · [`arg0`](Program-arg0.md) · [`args`](Program-args.md) · [`environment`](Program-environment.md) · [`new`](Program-new.md)

## ProgramInfo

Program identification used by native displays and logs.

| Member | Meaning |
| --- | --- |
| `name: String` | Program name shown to callers and operators. |
| `version: String` | Version string paired with the program name. |
| `copyright: String` | Copyright notice for the program's About display. |

## Prompt

A CP437 message or template. Percent signs are always literal.

Related types · [`LogMessage`](#logmessage)

| Member | Meaning |
| --- | --- |
| `AfterChat` | Message shown when chat ends. |
| `AfterShell` | Message shown after returning from the operator shell. |
| `BeforeChat` | Message shown before entering chat. |
| `BeforeShell` | Message shown before opening the operator shell. |
| `ChatReason` | Ask the caller for the topic of a page. |
| `Continue` | Ask whether to continue a paginated listing. |
| `HangingUp` | Notice sent before hangup. |
| `Exiting` | Notice shown when leaving the door. |
| `Help` | First row of operator key help. Allow 80 columns. |
| `Help2` | Second row of operator help. Keep it within 80 columns. |
| `InactivityWarning` | Advance warning that idle time is running out. |
| `InactivityTimeout` | Notice that the inactivity limit was reached. |
| `NoKeyboard` | Ten-column indicator for disabled caller input. |
| `NoSysop` | Paging is unavailable at the current time. |
| `NoResponse` | The operator did not answer before the page expired. |
| `NoTime` | Notice that the session time balance is exhausted. |
| `Offline` | Indicator for an unavailable file in a listing. |
| `Paging` | Message displayed while trying to reach the operator. |
| `PressKey` | Request a keystroke before continuing. |
| `SendingRip` | Notice shown while sending RIP graphics. |
| `StatusTop` | Top status background. Use 80 display columns. |
| `StatusCaller` | Include {name}, {location} and {baud} in that order. |
| `StatusBottom` | Bottom status background. Use 79 display columns. |
| `SysopNext` | Five-column indicator that the sysop has the next session. |
| `TimeLeft` | Include {minutes} or {minutes:4} for a padded value. |
| `TimeWarning` | Include {minutes}. Maximum 79 bytes after formatting. |
| `WantChat` | Eleven-column indicator that the caller wants to chat. |
| `Day(u8)` | Sunday (0) through Saturday (6). |
| `Month(u8)` | January (1) through December (12). |
| `Log(LogMessage)` | Customize the selected activity log entry. |

## Rect

Inclusive zero-based window coordinates. Operations validate the bounds.

Methods · [`new`](Rect-new.md)

| Member | Meaning |
| --- | --- |
| `left: u16` | First column included. |
| `top: u16` | First row included. |
| `right: u16` | Last column included. |
| `bottom: u16` | Last row included. |

## Reservation

Exclusive borrow of a door with an outstanding reservation request. Wait for acquisition before accessing shared files. Close those files before calling [`Reservation::end`](Reservation-end.md). Drop cancels or releases on a best-effort basis.

Methods · [`door`](Reservation-door.md) · [`end`](Reservation-end.md) · [`poll`](Reservation-poll.md) · [`wait`](Reservation-wait.md) · [`wait_timeout`](Reservation-wait_timeout.md) · [`wait_until`](Reservation-wait_until.md)

## ReservationStatus

A pending ticket keeps its queue position until acquisition or cancellation.

| Member | Meaning |
| --- | --- |
| `Acquired` | The reservation is held and the protected files may be opened. |
| `Pending` | The request is still queued. Wait before opening protected files. |

## Result

An operation returns `Ok(value)` on success or `Err(error)` with an [`Error`](#error). Use `?` to propagate the error while keeping the successful value.

```rust
pub type Result<T> = std::result::Result<T, Error>;
```

## SavedScreen

Opaque drawing state for this process's sole session.

## ScrollMode

How to handle rows exposed by a vertical scroll.

| Member | Meaning |
| --- | --- |
| `Clear (default)` | Blank the exposed rows in the current attribute. |
| `Overwrite` | The application will overwrite every exposed cell immediately. ANSI skips clearing. AVATAR still clears the rows. |

## Secret

Data intentionally excluded from diagnostic formatting. Copies remain in memory until released. No encryption or memory wiping is implied.

Methods · [`expose`](Secret-expose.md) · [`new`](Secret-new.md)

## SendError

Progress in original input bytes, even when Telnet expands a byte on the wire.

Related types · [`Error`](#error)

| Member | Meaning |
| --- | --- |
| `accepted: usize` | Number of input bytes accepted before the failure. |
| `unsent: &'a [u8]` | Remaining slice of the original input. Retry only this suffix when appropriate. |
| `error: Error` | Reason the send stopped. |

## SerialOptions

Serial initialization inputs. Zero selects the native default for numeric fields. A pre-opened transport bypasses numbered-port setup. Hardware address, IRQ, UART FIFO and FOSSIL options apply to legacy drivers only.

Related types · [`FifoTrigger`](#fifotrigger) · [`FlowControl`](#flowcontrol)

| Member | Meaning |
| --- | --- |
| `address: u16` | UART base I/O port address. |
| `irq: u8` | Zero or 1 through 14. |
| `flow: FlowControl` | Hardware handshake policy. |
| `receive_buffer: u16` | Requested input buffer size in bytes. |
| `transmit_buffer: u16` | Requested output buffer size in bytes. |
| `fifo_trigger: FifoTrigger` | Receive FIFO threshold on a compatible UART. |
| `disable_fifo: bool` | Disable UART FIFO buffering. |
| `disable_fossil: bool` | Bypass the legacy FOSSIL driver. |

## SessionPolicy

Policies that may change during a session. Read the current value before editing it to preserve the effects of the launcher and operator commands.

Related types · [`Paging`](#paging)

| Member | Meaning |
| --- | --- |
| `page: Paging` | When and how callers can page the operator. |
| `caller_keyboard: bool` | Accept new remote keystrokes. Disabling this discards new caller input. |
| `inactivity_suspended: bool` | Suspend idle enforcement without suspending the session time limit. |
| `clear_on_exit: bool` | Request a screen clear during exit. |
| `always_clear: bool` | Clear even when the caller record requests that the screen be preserved. |
| `rip_window: bool` | Preserve the default RIP text window when clearing. |
| `full_color: bool` | Send complete color changes. |
| `full_updates: bool` | Send unchanged cells too during block updates. |
| `status_enabled: bool` | Enable status displays on supporting local interfaces. |
| `diagnostics: bool` | Request additional diagnostics on supported diagnostic builds. |

## Shutdown

Explicit shutdown. The default keeps the connection and supplies code zero.

| Member | Meaning |
| --- | --- |
| `code: i32` | Status supplied to the native exit routine. |
| `hangup: bool` | Request a hangup when closing the session. |

## StatusLine

The eight personality displays and the hidden setting.

| Member | Meaning |
| --- | --- |
| `Normal` | The personality's primary status display. |
| `Alternate1` | First alternate display, defined by the personality. |
| `Alternate2` | Second alternate display, defined by the personality. |
| `Alternate3` | Third alternate display, defined by the personality. |
| `Alternate4` | Fourth alternate display, defined by the personality. |
| `Alternate5` | Fifth alternate display, defined by the personality. |
| `Alternate6` | Sixth alternate display, defined by the personality. |
| `Alternate7` | Seventh alternate display, defined by the personality. |
| `Hidden` | Hide the operator status line. |

## SuppressedDoor

An owned protocol exchange for callers that cannot use a Rust closure. Call [`SuppressedDoor::restore`](SuppressedDoor-restore.md) to resume the session. Dropping the scope without restoring it attempts restoration and then closes the door.

Methods · [`door`](SuppressedDoor-door.md) · [`restore`](SuppressedDoor-restore.md)

## SystemInfo

Owned BBS and event information. Available details depend on the drop file. This struct is non-exhaustive.

Related types · [`EventStatus`](#eventstatus)

| Member | Meaning |
| --- | --- |
| `name: String` | BBS name supplied by the host. |
| `sysop: String` | Name of the system operator. |
| `calls: i32` | System-wide call count from EXITINFO. |
| `last_caller: String` | Previous caller’s name. |
| `start_date: String` | Starting date of the BBS traffic log. |
| `busy_per_hour: [i16; 24]` | Hourly traffic counters indexed by hour 0 through 23. |
| `busy_per_day: [i16; 7]` | Daily traffic counters indexed from Sunday through Saturday. |
| `sysop_next: bool` | True requests that the BBS reserve the next session for the sysop. |
| `last_handle: String` | Previous caller’s alias in RemoteAccess 2.x. |
| `event_status: EventStatus` | State of the next BBS event. |
| `event_start_time: String` | Scheduled event time, normally HH:MM. |
| `event_error_level: u8` | BBS error level associated with this event. |
| `event_days: u8` | Sunday through Saturday in bits 0–6. Bit 7 means every day. |
| `event_force: bool` | True for a forced event. |
| `event_last_run: String` | Date when the BBS event last ran. |
| `node: u16` | Effective node number after startup processing. |

## TelnetBinary

Directions in which a Telnet connection uses BINARY, relative to the door. IAC escaping still applies in both directions.

| Member | Meaning |
| --- | --- |
| `None` | Neither direction uses BINARY. |
| `Receive` | Receive binary data from the peer. |
| `Transmit` | Transmit binary data to the peer. |
| `Both` | Use BINARY for sending and receiving. |

## TelnetStatus

Current transport settings. An RFC 859 response may change both directions. This struct is non-exhaustive.

Related types · [`TelnetBinary`](#telnetbinary)

| Member | Meaning |
| --- | --- |
| `mode: TelnetBinary` | Effective BINARY directions, including any fallback before a report. |
| `reported: bool` | True once the peer has supplied a valid STATUS snapshot. |

## Terminal

BBS-reported terminal capabilities. A local window can be smaller. This struct is non-exhaustive.

Related types · [`Encoding`](#encoding)

| Member | Meaning |
| --- | --- |
| `columns: u16` | Reported width of the text display in cells. |
| `rows: u16` | Reported screen length in text rows. |
| `ansi: bool` | The terminal supports ANSI escape sequences. |
| `avatar: bool` | The terminal supports AVATAR commands. |
| `rip: bool` | The terminal supports Remote Imaging Protocol graphics. |
| `rip_version: u8` | RIP version byte supplied by RemoteAccess. Zero when unavailable. |
| `eight_bit: bool` | Whether the path supports eight-bit characters. |
| `encoding: Encoding` | Current connection codec for text input and output. |

## TextFormat

Line break and wrapping policy in the multiline editor.

| Member | Meaning |
| --- | --- |
| `Paragraphs (default)` | Wrap paragraphs for display without storing soft breaks. |
| `Lines` | Wrap text and store the resulting line breaks. |
| `NoWordWrap` | Store line breaks without wrapping newly entered text. |
| `Ftsc` | Use CR paragraph breaks and skip FTSC control lines in the display. |

## TimeMessageHook

Time and inactivity message handler.

```rust
pub type TimeMessageHook = Box<dyn Fn(&str)>;
```

## TimeRemaining

Caller time balance as represented by the native minute counter. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `Finite(Duration)` | Session time with whole-minute precision. Expired balances are zero. |
| `AtMaximum` | The V6 counter is saturated. The BBS may have no deadline or a distant one. |

## USAGE

The portable launch options accepted by [`DoorBuilder::args`](DoorBuilder-args.md).

`const USAGE: &str`

## User

An owned snapshot. It remains valid across later calls and after shutdown. This struct is non-exhaustive.

Methods · [`name_bytes`](User-name_bytes.md)

Related types · [`Secret`](#secret) · [`UserId`](#userid)

| Member | Meaning |
| --- | --- |
| `id: Option<UserId>` | Stable caller key when the host or library can identify the caller. |
| `name: String` | Current caller’s name. |
| `location: String` | Caller’s city or other location text. |
| `password: Secret<Vec<u8>>` | Password bytes from the caller record. An empty field can also mean unavailable. Use [`Secret::expose`](Secret-expose.md) only where needed. Keep decoded text out of logs. |
| `data_phone: String` | Data or business telephone number. |
| `home_phone: String` | Home telephone number from the caller record. |
| `last_time: String` | Time of the previous call, normally HH:MM. |
| `last_date: String` | Date of the previous call in the host’s format. |
| `attribute: u8` | First EXITINFO attribute mask, including the screen-clearing preference. |
| `flags: [u8; 4]` | Four bytes of BBS-defined access flags. |
| `net_credit: u32` | Remaining NetMail credit. |
| `account_credit: u32` | Separate 32-bit session credit in pre-RA2 EXITINFO records. |
| `pending: u32` | Value of NetMail written by this caller and pending processing. |
| `messages: u16` | Total messages written by the caller. |
| `last_read: u32` | Highest message number read. |
| `security: u16` | Current numeric BBS access level. |
| `calls: u32` | Number of calls made by this user. |
| `uploads: u32` | Files uploaded by the caller. |
| `downloads: u32` | Files downloaded by the caller. |
| `upload_kb: u32` | Total uploaded kilobytes. |
| `download_kb: u32` | Total downloaded kilobytes. |
| `today_kb: u32` | Kilobytes downloaded today. |
| `minutes_used: u16` | Elapsed BBS session minutes reported by EXITINFO. |
| `screen_length: u16` | Reported terminal rows. |
| `calls_since_password_change: u8` | Calls since the last password change. |
| `attrib2: u8` | Second EXITINFO caller attribute mask. |
| `group: u16` | Caller’s RemoteAccess group number. |
| `netmail_entered: bool` | True when new NetMail has been entered. |
| `echomail_entered: bool` | True when new EchoMail has been entered. |
| `login_time: String` | Time of the current BBS login, normally HH:MM. |
| `login_date: String` | Date of the current BBS login. |
| `login_security: i32` | Security level at login from EXITINFO.BBS. |
| `number: u16` | BBS user database record number. Numbering depends on the host. |
| `read_through: i16` | Raw signed EXITINFO read-through value. |
| `pages: i16` | Number of requests to page the operator. |
| `download_limit_kb: i16` | Download allowance for this call in kilobytes. |
| `created_at: String` | Creation time recorded by EXITINFO. |
| `login_password: Secret<Vec<u8>>` | Password captured at login. Keep private. |
| `wants_chat: bool` | True when the caller has requested chat. |
| `ansi: bool` | True permits ANSI terminal commands. |
| `minutes_deducted: i16` | Time deducted during this call in extended RemoteAccess records. |
| `menu_stack: [String; 50]` | BBS menu history with up to 50 menu names. |
| `menu_depth: u8` | BBS menu stack position. QuickBBS allows 0 through 20, other layouts through 50. |
| `alias: String` | Caller’s handle when available. |
| `comment: String` | Operator’s private note about this caller. |
| `first_call: String` | First call date from the host. |
| `combined_record: [u8; 200]` | Bitmap of combined message areas, starting with the low bit of byte zero. |
| `birthday: String` | Birth date used by supported status displays. |
| `subscription_expiry_date: String` | Subscription expiration date in the host’s date format. |
| `screen_width: u16` | Reported terminal columns. |
| `language: u8` | RemoteAccess language table index. |
| `date_format: u8` | RemoteAccess date display selector. |
| `forward_to: String` | RemoteAccess message forwarding destination. |
| `error_free: bool` | True denotes a connection reported as error-corrected. |
| `emsi_session: bool` | IEMSI session flag from RemoteAccess. |
| `emsi_terminal: String` | IEMSI terminal definition. |
| `emsi_protocols: String` | Transfer protocols reported by the IEMSI client. |
| `emsi_capabilities: String` | Client capability list from the IEMSI handshake. |
| `emsi_requests: String` | Client requests from the IEMSI handshake. |
| `emsi_software: String` | IEMSI client software identification. |
| `hold_attr1: u8` | First held-message attribute byte. |
| `hold_attr2: u8` | Second held-message attribute byte. |
| `hold_len: u8` | Raw held-message length byte. |
| `chat_reason: String` | Reason given for requesting an operator chat. |
| `call_sign: String` | Caller’s amateur radio call sign. |
| `message_area: u16` | Current message area number. |
| `file_area: u16` | Current file area number. |
| `protocol: u8` | RemoteAccess default transfer protocol selector. |
| `file_group: u16` | Current file group number. |
| `last_birthday_check: u8` | RemoteAccess last date-of-birth check byte. |
| `sex: u8` | Single-byte value supplied by the BBS. |
| `xi_record: u32` | Record number in USERXI.BBS. |
| `message_group: u16` | Current message group number. |
| `avatar: bool` | True permits AVATAR terminal commands. |
| `organization: String` | Organization from the extended caller record. |
| `address: [String; 3]` | Up to three postal address lines. |
| `password_crc: Secret<i32>` | Stored RemoteAccess password checksum. Keep private. |
| `login_password_crc: Secret<i32>` | Password checksum at login. Keep private. |
| `last_cost_menu: String` | Base name of the last chargeable menu. |
| `menu_cost: u16` | Cost per minute associated with `last_cost_menu`. |
| `rip: bool` | True when RIP graphics are active. |
| `rip_version: u8` | Raw RIP version byte supplied by RemoteAccess. |
| `attrib3: u8` | Third RemoteAccess caller attribute mask. |
| `expert: bool` | Expert mode preference from TRIBBS.SYS. |

## UserId

Persistent caller key supplied or synthesized by the BBS. The bytes can contain legacy text, so equality and hashing preserve them exactly.

Methods · [`as_bytes`](UserId-as_bytes.md)

## WindowIcon

Shared Windows icon loaded from the system or the application's resources.

| Member | Meaning |
| --- | --- |
| `Application` | Standard Windows application icon. |
| `Information` | System information icon. |
| `Warning` | System warning icon. |
| `Error` | System error icon. |
| `Question` | System question mark icon. |
| `Shield` | Windows security shield icon. |
| `Resource(u16)` | Numeric icon resource ID in the application executable. |
| `NamedResource(String)` | Named icon resource in the application executable. |

## WindowOptions

Windows frame options. Console applications store these without creating a frame.

Related types · [`WindowIcon`](#windowicon) · [`WindowShow`](#windowshow)

| Member | Meaning |
| --- | --- |
| `show: WindowShow` | Initial frame visibility and size state. |
| `icon: Option<WindowIcon>` | Shared system or application icon. None leaves the default in place. |

## WindowShow

Startup state of the Windows GUI frame.

| Member | Meaning |
| --- | --- |
| `Default (default)` | Use the library's default window state. |
| `Minimized` | Start with the frame minimized. |
| `Command(i32)` | Preserve the startup value supplied to WinMain. |

## WindowStyle

Complete IBM text attributes for a temporary text window.

| Member | Meaning |
| --- | --- |
| `border: u8` | Attribute for the frame characters. |
| `title: u8` | Attribute for the title in the frame. |
| `interior: u8` | Attribute used to fill the inside of the window. |
