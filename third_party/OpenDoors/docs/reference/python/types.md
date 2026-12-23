# Python types and fields

[Startup](startup.md) · [Operations](operations.md) · [Helper methods](resources.md)

Import these names from `opendoors`. Records are immutable snapshots or options. Use
`dataclasses.replace` to derive a value with a few changed fields. Tables show
constructor order and defaults. Integer fields use the indicated native range, and
fixed-length tuples require exactly the stated number of elements. Unknown codes in
fields annotated with an enum or integer remain integers.

## AsyncDoor

Single-use [async session](AsyncDoor.md). Use `async with` and await operations
on the event loop that entered the context. The worker owns a regular [`Door`](Door.md).

## Bitmap

Context-bound graphics window. See [bitmap methods](resources.md#bitmap).

## BitmapEvent

Local graphics input. For [waiting and dispatch](resources.md#bitmap), inspect kind first.

| Member | Meaning |
| --- | --- |
| `kind: Literal['key', 'close', 'move', 'button', 'wheel']` | One of key, close, move, button or wheel. |
| `key: int | Key | None = None` | For key events, an unsigned byte or an extended Key. |
| `position: tuple[int, int] | None = None` | Zero-based logical pixel coordinates or None outside the image. |
| `buttons: MouseButtons | None = None` | Snapshot of held buttons on a pointer event. |
| `wheel: tuple[int, int] | None = None` | Signed horizontal and vertical wheel deltas. |

## Border

CP437 frame glyphs. A zero bottom or right inherits the top or left the next time
OpenDoors paints a frame.

| Member | Meaning |
| --- | --- |
| `upper_left: int = 218` | CP437 byte for the top left corner. Range 0 to 255. |
| `top: int = 196` | Byte repeated along the top edge. Range 0 to 255. |
| `upper_right: int = 191` | CP437 byte for the top right corner. Range 0 to 255. |
| `left: int = 179` | Byte repeated down the left edge. Range 0 to 255. |
| `lower_left: int = 192` | CP437 byte for the bottom left corner. Range 0 to 255. |
| `lower_right: int = 217` | CP437 byte for the bottom right corner. Range 0 to 255. |
| `bottom: int = 0` | Bottom edge byte. Zero reuses the top edge. Range 0 to 255. |
| `right: int = 0` | Right edge byte. Zero reuses the left edge. Range 0 to 255. |

## ByteEvent

Input before decoding. An integer key is a byte. A Key represents an extended command.

| Member | Meaning |
| --- | --- |
| `source: InputSource` | Where the byte or key was entered. |
| `key: int | Key` | Input after the requested key translation. |

## Cell

A cell in the active session screen.

| Member | Meaning |
| --- | --- |
| `character: str` | One glyph representable in a CP437 screen cell. |
| `attribute: int` | IBM byte combining foreground, background and intensity or blink. Range 0 to 255. |

## ChatControl

Owner-thread stop handle. See [chat control](resources.md#chatcontrol).

## ChatDecision

Decision returned by the before-chat callback.

| Member | Meaning |
| --- | --- |
| `ENTER = 'Enter'` | Enter the native chat loop. |
| `CANCEL = 'Cancel'` | Skip the input loop. The after-chat callback still runs. |

## Color

IBM PC palette. A bright background can blink on legacy terminals.

| Member | Meaning |
| --- | --- |
| `BLACK = 0` | IBM palette index 0, black. |
| `BLUE = 1` | IBM palette index 1, blue. |
| `GREEN = 2` | IBM palette index 2, green. |
| `CYAN = 3` | IBM palette index 3, cyan. |
| `RED = 4` | IBM palette index 4, red. |
| `MAGENTA = 5` | IBM palette index 5, magenta. |
| `BROWN = 6` | IBM palette index 6, brown. |
| `GREY = 7` | IBM palette index 7, light grey. |
| `DARK_GREY = 8` | IBM palette index 8, dark grey. |
| `LIGHT_BLUE = 9` | IBM palette index 9, bright blue. |
| `LIGHT_GREEN = 10` | IBM palette index 10, bright green. |
| `LIGHT_CYAN = 11` | IBM palette index 11, bright cyan. |
| `LIGHT_RED = 12` | IBM palette index 12, bright red. |
| `LIGHT_MAGENTA = 13` | IBM palette index 13, bright magenta. |
| `YELLOW = 14` | IBM palette index 14, yellow. |
| `WHITE = 15` | IBM palette index 15, bright white. |

## ColorMarkup

Markers used only by color-aware formatted output. Each marker must encode as one
nonzero CP437 byte. A missing marker disables that form.

| Member | Meaning |
| --- | --- |
| `` delimiter: str | None = '`' `` | Surround a color description. Takes priority if both markers match. |
| `attribute_prefix: str | None = None` | Introduce a single attribute byte. |

## ColorWord

Keywords in native color descriptions, including synonyms and modifiers.

| Member | Meaning |
| --- | --- |
| `BLACK = 'Black'` | Keyword for black. |
| `BLUE = 'Blue'` | Keyword for blue. |
| `GREEN = 'Green'` | Keyword for green. |
| `CYAN = 'Cyan'` | Keyword for cyan. |
| `RED = 'Red'` | Keyword for red. |
| `MAGENTA = 'Magenta'` | Keyword for magenta. |
| `YELLOW = 'Yellow'` | Keyword for yellow. |
| `WHITE = 'White'` | Keyword for white. |
| `BROWN = 'Brown'` | Keyword for brown. |
| `GREY = 'Grey'` | Keyword for grey. |
| `BRIGHT = 'Bright'` | Modifier for high-intensity foreground text. |
| `FLASHING = 'Flashing'` | Modifier for blinking text on compatible terminals. |

## CommMethod

Transport selected by the native session.

| Member | Meaning |
| --- | --- |
| `LOCAL = 'Local'` | Local operation with no remote driver. |
| `FOSSIL = 'Fossil'` | Legacy FOSSIL communications driver. |
| `INTERNAL = 'Internal'` | Legacy direct UART driver. |
| `WIN32 = 'Win32'` | Windows serial device. |
| `DOOR32 = 'Door32'` | Door32 communications driver. |
| `SOCKET = 'Socket'` | Connected network socket. |
| `STDIO = 'Stdio'` | Standard input and output or an inherited Unix stream. |

## Communications

Snapshot of transport selection and native settings.

| Member | Meaning |
| --- | --- |
| `method: CommMethod | int` | Driver currently selected by OpenDoors. |
| `serial: SerialOptions` | Configured serial defaults, even when using another transport. |
| `uses_socket: bool` | Whether the launch requested socket handling. |
| `handle: int | None` | Nonzero launcher or builder identifier for diagnostics only. It can outlive the connection. Zero, including a launch on stdin, yields None. |
| `disable_dtr_command: str` | Modem command configured for dropping DTR at hangup. |

## ConfigKeyword

Built-in configuration keys in native order. See
[default spellings](resources.md#configuration-vocabulary).

| Member | Meaning |
| --- | --- |
| `NODE = 'Node'` | Set the node number. Default spelling is `Node`. |
| `BBS_DIR = 'BBSDir'` | Set the drop-file search path. Default spelling is `BBSDir`. |
| `DOOR_DIR = 'DoorDir'` | Change the working directory for the door. Default spelling is `DoorDir`. |
| `LOG_FILE_NAME = 'LogFileName'` | Select the activity log path. Default spelling is `LogFileName`. |
| `DISABLE_LOGGING = 'DisableLogging'` | Disable native activity logging. Default spelling is `DisableLogging`. |
| `SUNDAY_PAGING_HOURS = 'SundayPagingHours'` | Set the Sunday paging interval. Default spelling is `SundayPagingHours`. |
| `MONDAY_PAGING_HOURS = 'MondayPagingHours'` | Set the Monday paging interval. Default spelling is `MondayPagingHours`. |
| `TUESDAY_PAGING_HOURS = 'TuesdayPagingHours'` | Set the Tuesday paging interval. Default spelling is `TuesdayPagingHours`. |
| `WEDNESDAY_PAGING_HOURS = 'WednesdayPagingHours'` | Set the Wednesday paging interval. Default spelling is `WednesdayPagingHours`. |
| `THURSDAY_PAGING_HOURS = 'ThursdayPagingHours'` | Set the Thursday paging interval. Default spelling is `ThursdayPagingHours`. |
| `FRIDAY_PAGING_HOURS = 'FridayPagingHours'` | Set the Friday paging interval. Default spelling is `FridayPagingHours`. |
| `SATURDAY_PAGING_HOURS = 'SaturdayPagingHours'` | Set the Saturday paging interval. Default spelling is `SaturdayPagingHours`. |
| `MAXIMUM_DOOR_TIME = 'MaximumDoorTime'` | Cap the door time in minutes. Default spelling is `MaximumDoorTime`. |
| `SYSOP_NAME = 'SysopName'` | Override the operator name. Default spelling is `SysopName`. |
| `SYSTEM_NAME = 'SystemName'` | Override the BBS name. Default spelling is `SystemName`. |
| `SWAPPING_DISABLE = 'SwappingDisable'` | Disable legacy process swapping. Default spelling is `SwappingDisable`. |
| `SWAPPING_DIR = 'SwappingDir'` | Set the legacy swap directory. Default spelling is `SwappingDir`. |
| `SWAPPING_NO_EMS = 'SwappingNoEMS'` | Exclude expanded memory from legacy swapping. Default spelling is `SwappingNoEMS`. |
| `LOCKED_BPS = 'LockedBPS'` | Override the line rate in bits per second. Default spelling is `LockedBPS`. |
| `SERIAL_PORT = 'SerialPort'` | Override the serial port number. Default spelling is `SerialPort`. |
| `CUSTOM_FILE_NAME = 'CustomFileName'` | Select a custom drop file to read. Default spelling is `CustomFileName`. |
| `CUSTOM_FILE_LINE = 'CustomFileLine'` | Map the next record line using `CustomLine`. Default spelling is `CustomFileLine`. |
| `INACTIVITY_TIMEOUT = 'InactivityTimeout'` | Set the idle timeout in seconds. Default spelling is `InactivityTimeout`. |
| `PAGE_DURATION = 'PageDuration'` | Set the paging duration in seconds. Default spelling is `PageDuration`. |
| `CHAT_USER_COLOR = 'ChatUserColour'` | Choose the caller chat attribute. Default spelling is `ChatUserColour`. |
| `CHAT_SYSOP_COLOR = 'ChatSysopColour'` | Choose the operator chat attribute. Default spelling is `ChatSysopColour`. |
| `FILE_LIST_TITLE_COLOR = 'FileListTitleColour'` | Set the listing heading attribute. Default spelling is `FileListTitleColour`. |
| `FILE_LIST_NAME_COLOR = 'FileListNameColour'` | Set the filename attribute. Default spelling is `FileListNameColour`. |
| `FILE_LIST_SIZE_COLOR = 'FileListSizeColour'` | Set the file size attribute. Default spelling is `FileListSizeColour`. |
| `FILE_LIST_DESCRIPTION_COLOR = 'FileListDescriptionColour'` | Set the file description attribute. Default spelling is `FileListDescriptionColour`. |
| `FILE_LIST_OFFLINE_COLOR = 'FileListOfflineColour'` | Set the offline file attribute. Default spelling is `FileListOfflineColour`. |
| `PERSONALITY = 'Personality'` | Select an operator display personality. Default spelling is `Personality`. |
| `NO_FOSSIL = 'NoFossil'` | Disable legacy FOSSIL driver detection. Default spelling is `NoFossil`. |
| `PORT_ADDRESS = 'PortAddress'` | Set the UART base address in hexadecimal. Default spelling is `PortAddress`. |
| `PORT_IRQ = 'PortIRQ'` | Set the UART interrupt request number. Default spelling is `PortIRQ`. |
| `RECEIVE_BUFFER = 'ReceiveBuffer'` | Set the input buffer size in bytes. Default spelling is `ReceiveBuffer`. |
| `TRANSMIT_BUFFER = 'TransmitBuffer'` | Set the output buffer size in bytes. Default spelling is `TransmitBuffer`. |
| `PAGE_PROMPT_COLOR = 'PagePromptColour'` | Set the listing continuation prompt attribute. Default spelling is `PagePromptColour`. |
| `LOCAL_MODE = 'LocalMode'` | Force a local session. Default spelling is `LocalMode`. |
| `POPUP_MENU_TITLE_COLOR = 'PopupMenuTitleColour'` | Set the popup title attribute. Default spelling is `PopupMenuTitleColour`. |
| `POPUP_MENU_BORDER_COLOR = 'PopupMenuBorderColour'` | Set the popup frame attribute. Default spelling is `PopupMenuBorderColour`. |
| `POPUP_MENU_TEXT_COLOR = 'PopupMenuTextColour'` | Set the popup item attribute. Default spelling is `PopupMenuTextColour`. |
| `POPUP_MENU_KEY_COLOR = 'PopupMenuKeyColour'` | Set the popup shortcut attribute. Default spelling is `PopupMenuKeyColour`. |
| `POPUP_MENU_HIGHLIGHT_COLOR = 'PopupMenuHighlightColour'` | Set the selected item attribute. Default spelling is `PopupMenuHighlightColour`. |
| `POPUP_MENU_HIGH_KEY_COLOR = 'PopupMenuHighKeyColour'` | Set the selected shortcut attribute. Default spelling is `PopupMenuHighKeyColour`. |
| `NO_FIFO = 'NoFIFO'` | Disable legacy UART FIFO buffering. Default spelling is `NoFIFO`. |
| `FIFO_TRIGGER_SIZE = 'FIFOTriggerSize'` | Choose the receive FIFO threshold. Default spelling is `FIFOTriggerSize`. |
| `DISABLE_DTR = 'DisableDTR'` | Replace the modem command used to drop DTR. Default spelling is `DisableDTR`. |
| `NO_DTR_DISABLE = 'NoDTRDisable'` | Disable the modem DTR script. Default spelling is `NoDTRDisable`. |

## Connection

Connection state observed when the door checks for a caller. Include a wildcard arm
when matching.

| Member | Meaning |
| --- | --- |
| `LOCAL = 'local'` | The session uses local input and output. |
| `CONNECTED = 'connected'` | A remote caller is present. |
| `DISCONNECTED = 'disconnected'` | The remote carrier has been lost. |

## ConsolePersonality

A Windows console definition. See
[handler arguments and lifetime](startup.md#operator-callbacks).

| Member | Meaning |
| --- | --- |
| `name: str` | Unique ASCII name, ignoring case. |
| `handler: Callable[[PersonalityEvent, StatusLine | OperatorKey | None, PersonalityContext], None]` | Callable receiving the event, optional payload and temporary console. |
| `top: int = 0` | First application row, inclusive. |
| `bottom: int = 22` | Last application row, inclusive. |

## CustomLine

Custom file field mappings in native order. See
[default spellings](resources.md#configuration-vocabulary).

| Member | Meaning |
| --- | --- |
| `IGNORE = 'Ignore'` | Skip one input line. Default spelling is `Ignore`. |
| `COM_PORT = 'ComPort'` | Read a one-based serial port number. Default spelling is `ComPort`. |
| `FOSSIL_PORT = 'FossilPort'` | Read a zero-based FOSSIL port number. Default spelling is `FossilPort`. |
| `MODEM_BPS = 'ModemBPS'` | Read the connection rate in bits per second. Default spelling is `ModemBPS`. |
| `LOCAL_MODE = 'LocalMode'` | Apply the native local-mode flag for this platform. Default spelling is `LocalMode`. |
| `USER_NAME = 'UserName'` | Read the complete caller name. Default spelling is `UserName`. |
| `USER_FIRST_NAME = 'UserFirstName'` | Start the caller name with the given name. Default spelling is `UserFirstName`. |
| `USER_LAST_NAME = 'UserLastName'` | Append a surname to the caller name. Default spelling is `UserLastName`. |
| `ALIAS = 'Alias'` | Read the caller alias. Default spelling is `Alias`. |
| `HOURS_LEFT = 'HoursLeft'` | Add remaining hours to the session balance. Default spelling is `HoursLeft`. |
| `MINUTES_LEFT = 'MinutesLeft'` | Add remaining minutes to the session balance. Default spelling is `MinutesLeft`. |
| `SECONDS_LEFT = 'SecondsLeft'` | Add remaining seconds, truncated to whole minutes. Default spelling is `SecondsLeft`. |
| `ANSI = 'ANSI'` | Read the ANSI capability flag. Default spelling is `ANSI`. |
| `AVATAR = 'AVATAR'` | Read the AVATAR capability flag. Default spelling is `AVATAR`. |
| `PAGE_PAUSING = 'PagePausing'` | Read the pause-at-page-boundaries preference. Default spelling is `PagePausing`. |
| `SCREEN_LENGTH = 'ScreenLength'` | Read the terminal height in rows. Default spelling is `ScreenLength`. |
| `SCREEN_CLEARING = 'ScreenClearing'` | Read the screen-clearing preference. Default spelling is `ScreenClearing`. |
| `SECURITY = 'Security'` | Read the caller access level. Default spelling is `Security`. |
| `CITY = 'City'` | Read the caller location. Default spelling is `City`. |
| `NODE = 'Node'` | Read the BBS node number. Default spelling is `Node`. |
| `SYSOP_NAME = 'SysopName'` | Read the full operator name. Default spelling is `SysopName`. |
| `SYSOP_FIRST_NAME = 'SysopFirstName'` | Start the operator name with the given name. Default spelling is `SysopFirstName`. |
| `SYSOP_LAST_NAME = 'SysopLastName'` | Append a surname to the operator name. Default spelling is `SysopLastName`. |
| `SYSTEM_NAME = 'SystemName'` | Read the BBS name. Default spelling is `SystemName`. |
| `RIP = 'RIP'` | Read the RIP capability flag. Default spelling is `RIP`. |

## CustomLogin

Startup data from an application-defined drop file. Rates and ports can be configured
on `Door`. Zero baud means local operation.

| Member | Meaning |
| --- | --- |
| `name: str = ''` | Caller name supplied to the session. |
| `location: str = ''` | Caller location for the status display. |
| `security: int = 0` | BBS access level for this caller. Range 0 to 65,535. |
| `minutes: int = 0` | Initial session time in whole minutes. Range 0 to 65,535. |
| `graphics: Graphics = Graphics()` | Graphics capabilities reported for the terminal. |
| `baud: int = 0` | Connection speed in bits per second. Zero requests local mode. Range 0 to 4,294,967,295. |

## Destination

Which displays receive output. Each operation lists supported destinations.

| Member | Meaning |
| --- | --- |
| `LOCAL = 'local'` | Send output to the operator display only. |
| `REMOTE = 'remote'` | Send output to the remote caller only. |
| `BOTH = 'both'` | Send output to both local and remote displays. |

## Disconnected

See [ownership and exceptions](index.md#ownership-and-errors).

## DisplayStyle

IBM attributes for built-in chat, prompts, local messages and menus.

| Member | Meaning |
| --- | --- |
| `border: Border = Border()` | Frame characters used when drawing a window. |
| `chat_operator: int = 12` | Attribute for text entered by the operator in chat. Range 0 to 255. |
| `chat_caller: int = 15` | Attribute for text entered by the caller in chat. Range 0 to 255. |
| `page_prompt: int = 15` | Attribute for the operator paging prompt. Range 0 to 255. |
| `local_window: int = 25` | Attribute for local message windows. Range 0 to 255. |
| `menu_title: int = 116` | Attribute for popup titles. Range 0 to 255. |
| `menu_border: int = 112` | Attribute for popup frames. Range 0 to 255. |
| `menu_text: int = 112` | Attribute for unselected menu labels. Range 0 to 255. |
| `menu_hotkey: int = 127` | Attribute for shortcuts on unselected items. Range 0 to 255. |
| `menu_selected: int = 7` | Attribute for the highlighted menu label. Range 0 to 255. |
| `menu_selected_hotkey: int = 15` | Attribute for the highlighted item's shortcut. Range 0 to 255. |

## Door

Open one session with [Door](Door.md) or [Door.from_args](Door-from_args.md). See
[operations by task](operations.md).

## DoorError

See [ownership and exceptions](index.md#ownership-and-errors).

## DropFileFormat

Effective source of the session record. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `DOR_INFO = 'DorInfo'` | DORINFO definition file, including node-specific names. |
| `EXIT_INFO = 'ExitInfo'` | Standard EXITINFO.BBS extended record. |
| `REMOTE_ACCESS1 = 'RemoteAccess1'` | RemoteAccess 1.x EXITINFO.BBS layout. |
| `REMOTE_ACCESS2 = 'RemoteAccess2'` | RemoteAccess 2.x EXITINFO.BBS layout. |
| `QUICK_BBS275 = 'QuickBbs275'` | QuickBBS 2.75 EXITINFO.BBS layout. |
| `CHAIN = 'Chain'` | CHAIN.TXT caller record. |
| `SPITFIRE = 'Spitfire'` | Spitfire SFDOORS.DAT record. |
| `CALL_INFO = 'CallInfo'` | CALLINFO.BBS caller record. |
| `GAP = 'Gap'` | GAP layout of DOOR.SYS. |
| `DOOR_WAY = 'DoorWay'` | DoorWay layout of DOOR.SYS. |
| `WILDCAT = 'Wildcat'` | Wildcat layout of DOOR.SYS. |
| `TRI_BBS = 'TriBbs'` | TRIBBS.SYS caller record. |
| `DOOR32 = 'Door32'` | DOOR32.SYS, which can supply an existing connection. |
| `BBS_DEV = 'BbsDev'` | BBSDev launcher record. |
| `DOOR_DROP = 'DoorDrop'` | DOORDROP.INI launcher record. |
| `CUSTOM = 'Custom'` | Fields supplied by a custom reader or configuration mapping. |
| `NONE = 'None'` | No native door information file was selected. |

## DropFileInfo

Observed drop-file properties. The library selects writeback from these values, so a
live session cannot change them.

| Member | Meaning |
| --- | --- |
| `format: DropFileFormat | int` | Format selected by the native reader. |
| `extended: bool` | The BBS provided an EXITINFO.BBS record. |
| `remote_access: bool` | The extended record uses the RemoteAccess 1.x or 2.x layout. |

## EditAction

How a formatted field finished editing.

| Member | Meaning |
| --- | --- |
| `ACCEPTED = 'Accepted'` | The caller accepted the current field contents. |
| `CANCELLED = 'Cancelled'` | The native editor restored the starting contents. |
| `PREVIOUS = 'Previous'` | Move to the previous field in field mode. |
| `NEXT = 'Next'` | Move to the next field in field mode. |

## EditedField

An edited byte field and its navigation action.

| Member | Meaning |
| --- | --- |
| `action: EditAction` | How the caller left the field. |
| `bytes: bytes` | Resulting field contents without the native terminator. |

## EditedText

Contents and final usable byte capacity of a multiline edit.

| Member | Meaning |
| --- | --- |
| `bytes: bytes` | Final text without the native terminator. |
| `capacity: int` | Usable bytes after any buffer growth, excluding the terminator. |

## Encoding

Connection encodings. See [strict conversion](resources.md#encoding).

| Member | Meaning |
| --- | --- |
| `CP437 = 'cp437'` | IBM PC code page 437, one byte per character. |
| `UTF8 = 'utf-8'` | UTF-8 text on the connection, with CP437 cells in the native screen. |

## EventStatus

BBS event state. Preserve unknown values on round trips.

| Member | Meaning |
| --- | --- |
| `DELETED = 'Deleted'` | The BBS marked this event as deleted. |
| `ENABLED = 'Enabled'` | The event is scheduled to run. |
| `DISABLED = 'Disabled'` | The event is defined but inactive. |

## ExitLevels

Exit codes used by V6 for library-initiated shutdown.

| Member | Meaning |
| --- | --- |
| `critical: int` | Fatal library error during initialization or operation. Range 0 to 255. |
| `carrier_lost: int` | Unexpected loss of the remote carrier. Range 0 to 255. |
| `hangup: int` | Operator-requested disconnection. Range 0 to 255. |
| `time_expired: int` | Exhausted session time balance. Range 0 to 255. |
| `inactivity: int` | Inactivity timeout. Range 0 to 255. |
| `return_to_bbs: int` | Operator request to return control to the host. Range 0 to 255. |
| `normal: int` | Ordinary completion. Range 0 to 255. |

## ExitPolicy

Process exit behavior and native status codes for automatic shutdown.

| Member | Meaning |
| --- | --- |
| `levels: ExitLevels | None = None` | None uses the V6 defaults with fatal startup status 1. |
| `terminate_on_automatic_exit: bool = False` | Allow V6 to terminate the process on automatic shutdown. This skips Python cleanup. Explicit cleanup still returns. |

## Feature

Independent OpenDoors feature switches. The startup-only switches are immutable after
initialization.

| Member | Meaning |
| --- | --- |
| `DROP_FILES = 'DropFiles'` | Discover and load a drop file at startup. |
| `CARRIER_DETECTION = 'CarrierDetection'` | Monitor the remote carrier and respond to disconnects. |
| `TIME_LIMIT = 'TimeLimit'` | End the session when the BBS time balance expires. |
| `LOCAL_OVERRIDE = 'LocalOverride'` | Let a zero rate reported at startup select local mode. |
| `DRIVER_RATE = 'DriverRate'` | Set a FOSSIL driver rate during startup. |
| `LOCAL_INPUT = 'LocalInput'` | Accept ordinary local keys into the caller queue. |
| `OPERATOR_KEYS = 'OperatorKeys'` | Allow operator commands. Disabling these also blocks ordinary local keys. |
| `DTR_SCRIPT = 'DtrScript'` | Run the Win32 modem shutdown script for an owned serial port. |
| `NAME_PROMPT = 'NamePrompt'` | Ask for the caller name at startup when needed. |

## FieldOptions

Formatting and navigation for [edit_field](Door-edit_field.md). Positions start at zero.

| Member | Meaning |
| --- | --- |
| `row: int = 0` | Zero-based row of the field. Range 0 to 65,535. |
| `column: int = 0` | Zero-based column of the first character. Range 0 to 65,535. |
| `normal: int = 7` | IBM text attribute for the inactive field. Range 0 to 255. |
| `highlight: int = 14` | IBM text attribute while editing. Range 0 to 255. |
| `blank: str = '_'` | CP437 fill character or password mask. |
| `no_redraw: bool = False` | Skip ordinary initial and final redraws. |
| `field_mode: bool = False` | Allow navigation to previous and next fields. |
| `strict: bool = False` | Keep class positions aligned by restricting insertion and deletion. |
| `password: bool = False` | Display the mask in place of entered characters. |
| `allow_cancel: bool = False` | Permit Escape to cancel and restore the initial value. |
| `require_full: bool = False` | Accept only a complete field. |
| `auto_enter: bool = False` | Try to accept immediately when full. |
| `auto_delete: bool = False` | Replace the initial value on the first ordinary key. |
| `keep_blank: bool = False` | Retain fill characters on screen after editing. |
| `fixed_literals: bool = False` | Keep quoted literals visible and fixed in position. |
| `leave_blank: bool = False` | Return empty when only leading literals were entered. |
| `show_size: bool = False` | Omit the extra displayed cursor cell. |
| `cp437: bool = False` | Allow Latin CP437 letters in text classes and all high bytes in `*` positions. |
| `unrestricted: bool = False` | Accept non-C0 bytes unchanged in editable positions. Overrides `cp437`. |

## FifoTrigger

UART receive interrupt threshold, in bytes.

| Member | Meaning |
| --- | --- |
| `DEFAULT = 'Default'` | Let the UART driver select its interrupt threshold. |
| `ONE = 'One'` | Trigger when one byte is available. |
| `FOUR = 'Four'` | Trigger at four buffered bytes. |
| `EIGHT = 'Eight'` | Trigger at eight buffered bytes. |
| `FOURTEEN = 'Fourteen'` | Trigger at fourteen buffered bytes. |

## FileDisplay

File display and terminal emulation policy. Start with `Door.file_display` to
preserve the caller's page preference and configured colors.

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
| `DEFAULT = 'Default'` | Let the serial driver select its flow control. |
| `RTS_CTS = 'RtsCts'` | Use hardware request-to-send and clear-to-send signals. |
| `NONE = 'None'` | Disable hardware flow control. |

## Graphics

Defaults for a session without a launcher-supplied graphics mode.

| Member | Meaning |
| --- | --- |
| `ansi: bool = False` | Enable ANSI escape sequences. |
| `avatar: bool = False` | Enable AVATAR control sequences. |
| `rip: bool = False` | Enable Remote Imaging Protocol graphics. |

## HEADER_VERSION

The major, minor and patch integers from the build header. This tuple does not query
a loaded library.

## Inactivity

Whole-second inactivity limit and advance warning. A zero warning is silent.

| Member | Meaning |
| --- | --- |
| `timeout: timedelta` | Idle interval before disconnection. Zero disables enforcement. |
| `warning: timedelta = timedelta()` | Lead time before timeout. Zero suppresses the warning. |

## InitializationError

See [ownership and exceptions](index.md#ownership-and-errors).

## InputEvent

A decoded key with its source.

| Member | Meaning |
| --- | --- |
| `source: InputSource` | Where the key was entered. |
| `key: Key` | Decoded character or keyboard command. |

## InputMode

Character encoding and key translation for a single byte event.

| Member | Meaning |
| --- | --- |
| `NORMAL = 'Normal'` | Translate terminal sequences and control shortcuts such as Ctrl-E. |
| `RAW_CONTROL = 'RawControl'` | Translate terminal sequences but preserve control bytes. |
| `RAW = 'Raw'` | Preserve individual remote bytes, including NUL and Escape. |
| `CP437 = 'Cp437'` | Translate keys and return CP437 bytes, skipping malformed and unmappable characters. |
| `CP437_RAW_CONTROL = 'Cp437RawControl'` | As CP437, preserving control bytes. |

## InputSource

Origin of an input event. Include a wildcard arm when matching.

| Member | Meaning |
| --- | --- |
| `LOCAL = 'local'` | Operator keyboard or local console. |
| `REMOTE = 'remote'` | Input received from the caller. |

## Key

Decoded keyboard input with a discriminating kind.

| Member | Meaning |
| --- | --- |
| `kind: KeyKind` | Kind of input. |
| `char: str | None = None` | Decoded character for CHAR. |
| `number: int | None = None` | Function number for FUNCTION or scan code for EXTENDED. |

## KeyKind

The possible kinds of decoded input.

| Member | Meaning |
| --- | --- |
| `CHAR = 'char'` | One decoded character, including ordinary control characters. |
| `FUNCTION = 'function'` | Function key numbered 1 to 12. |
| `EXTENDED = 'extended'` | An extended key without a portable name. |
| `UP = 'up'` | Up arrow. |
| `DOWN = 'down'` | Down arrow. |
| `LEFT = 'left'` | Left arrow. |
| `RIGHT = 'right'` | Right arrow. |
| `HOME = 'home'` | Home key. |
| `END = 'end'` | End key. |
| `PAGE_UP = 'page_up'` | Page Up key. |
| `PAGE_DOWN = 'page_down'` | Page Down key. |
| `INSERT = 'insert'` | Insert key. |
| `DELETE = 'delete'` | Delete key. |
| `SHIFT_TAB = 'shift_tab'` | Reverse tab from Shift+Tab. |

## LaunchSettings

Effective launch settings after argument, configuration and drop-file processing.

| Member | Meaning |
| --- | --- |
| `drop_file: pathlib.Path | None` | Search path supplied to V6. A discovered file need not appear here. |
| `log_file: pathlib.Path` | Configured log name even when logging is disabled. |
| `max_time: timedelta | None` | A zero cap is reported as None. |
| `force_local: bool` | Whether startup explicitly requested local operation. |
| `silent: bool` | Whether startup requested silent presentation. |

## LegacySettings

Compatibility storage. V6 ignores registration, copyright suppression and key
latency. Swap settings affect only DOS process launches.

| Member | Meaning |
| --- | --- |
| `registration_name: str = ''` | Legacy registration holder name. |
| `registration_key: int = 0` | Numeric legacy registration key. Range 0 to 4,294,967,295. |
| `no_copyright: bool = False` | Stored request to suppress the copyright notice. |
| `max_key_latency: timedelta = timedelta()` | Whole milliseconds up to 4,294,967,295. |
| `swapping_disabled: bool = False` | Legacy request to keep the door resident during a child process. |
| `no_ems: bool = False` | Exclude expanded memory from legacy swapping. |
| `swap_path: pathlib.Path | None = None` | Directory for a legacy swap file, if configured. |

## LineSettings

Effective line configuration. A port number alone does not imply serial I/O. Use
`Door.connection` to distinguish local sessions.

| Member | Meaning |
| --- | --- |
| `port: int | None` | Zero-based port, or None for a negative local marker. |
| `baud: int` | Line rate. Zero means local, one can indicate stdio or a socket. Range 0 to 4,294,967,295. |
| `connect_speed: int` | Reported peer rate or the line rate as a fallback. Range 0 to 4,294,967,295. |
| `carrier_detection: bool` | Whether the kernel acts on loss of carrier. |

## ListingColors

IBM-PC attributes used by `Door.list_files`.

| Member | Meaning |
| --- | --- |
| `title: int` | Attribute for the listing heading. Range 0 to 255. |
| `name: int` | Attribute for each filename. Range 0 to 255. |
| `size: int` | Attribute for the file size. Range 0 to 255. |
| `offline: int` | Attribute for the offline file indicator. Range 0 to 255. |
| `comment: int` | Attribute for the file description. Range 0 to 255. |

## LocalScreen

A legacy snapshot of the operator's 80-column text window. Restore it with
`Door.restore_local_screen`.

## LogMessage

Standard activity log entries. Use with `Prompt.Log`.

| Member | Meaning |
| --- | --- |
| `CARRIER_LOST = 'CarrierLost'` | Unexpected loss of carrier. |
| `HANGUP = 'Hangup'` | Operator hangup. |
| `TIME_EXPIRED = 'TimeExpired'` | Session time exhausted. |
| `INACTIVITY = 'Inactivity'` | Session ended for lack of input. |
| `RETURN_TO_BBS = 'ReturnToBbs'` | Operator return to the BBS. |
| `EXIT_CODE = 'ExitCode'` | Include `{code}` for the signed exit status. |
| `BEFORE_SHELL = 'BeforeShell'` | Entry into the operator shell. |
| `AFTER_SHELL = 'AfterShell'` | Return from the operator shell. |
| `PAGING = 'Paging'` | Caller page request. |
| `BEFORE_CHAT = 'BeforeChat'` | Start of operator chat. |
| `AFTER_CHAT = 'AfterChat'` | End of operator chat. |
| `ENTRY = 'Entry'` | Include `{name}` for the caller's name. |
| `CHAT_REASON = 'ChatReason'` | Include `{reason}` for the requested topic. |
| `EXIT = 'Exit'` | Session exit message without the exit code. |

## MenuAction

What the multiline editor should do after an application menu returns.

| Member | Meaning |
| --- | --- |
| `RESUME = 'Resume'` | Return to the edit buffer. |
| `EXIT = 'Exit'` | Finish editing and return the buffer to the application. |

## MenuResult

Outcomes without a choice. A selection is an integer byte.

| Member | Meaning |
| --- | --- |
| `MISSING = 'Missing'` | The requested menu file could not be opened. |
| `DISPLAYED = 'Displayed'` | Display finished without a choice in `MenuWait.DuringDisplay` mode. |

## MissingFile

Built-in missing-file decisions. Return a CustomLogin to supply a record instead.

| Member | Meaning |
| --- | --- |
| `CONTINUE = 'Continue'` | Continue normal startup, including fatal failure if data is insufficient. |
| `LOCAL = 'Local'` | Use the native local login path. |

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

Buffer and display options for `Door.edit_multiline`.

| Member | Meaning |
| --- | --- |
| `area: Rect | None = None` | Inclusive, zero-based rectangle. None uses 80 columns by 23 rows. |
| `format: TextFormat = TextFormat.PARAGRAPHS` | How to wrap text and store line breaks. |
| `capacity: int = 3999` | Initial capacity in bytes of text. Excludes the reserved terminator. |
| `grow: bool = False` | Permit V6 to request additional storage during editing. |
| `cp437: bool = False` | Allow all high bytes as text. |

## NativeError

See [ownership and exceptions](index.md#ownership-and-errors).

## Notification

A copied [notification](services.md#notifications).

| Member | Meaning |
| --- | --- |
| `kind: NotificationKind` | Event category. |
| `message: str | None` | Text for TIME_MESSAGE. |
| `dropped: int | None` | Number of discarded notifications for OVERFLOW. |

## NotificationKind

Possible events in the notification queue.

| Member | Meaning |
| --- | --- |
| `CHAT_STARTED = 'chat_started'` | The native before-chat hook ran. |
| `CHAT_ENDED = 'chat_ended'` | The native after-chat hook ran. |
| `TIME_MESSAGE = 'time_message'` | Native time or inactivity message, truncated to 160 CP437 bytes. |
| `DISCONNECTED = 'disconnected'` | An explicit carrier check observed a disconnected remote caller. |
| `SESSION_ENDING = 'session_ending'` | V6 began shutdown. The hook does not identify its cause. |
| `OVERFLOW = 'overflow'` | Number of newer notifications dropped since the previous drain. |

## OperatorKey

An IBM operator keystroke. Extended keys usually have ASCII zero.

| Member | Meaning |
| --- | --- |
| `scan: int = 0` | IBM keyboard scan code for the physical key. Range 0 to 255. |
| `ascii: int = 0` | Character byte, usually zero for an extended key. Range 0 to 255. |

## OperatorKeys

The current built-in mappings. Personalities can change them at startup or on
selection. Built-in commands take priority over application keys.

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
| `status: tuple[OperatorKey, ...]` | Normal, seven alternate displays and hidden. Exactly 9 elements. |
| `sysop_next: OperatorKey` | Request that the BBS give the next session to the operator. |

## OwnershipError

See [ownership and exceptions](index.md#ownership-and-errors).

## PageKeys

Case-insensitive responses to the listing continuation prompt.

| Member | Meaning |
| --- | --- |
| `yes: str` | Show the next page. |
| `no: str` | Stop the listing. |
| `nonstop: str` | Continue to the end without further page prompts. |

## PagePolicy

When a caller may page the operator.

| Member | Meaning |
| --- | --- |
| `NEVER = 'Never'` | Reject all pages. |
| `ALWAYS = 'Always'` | Permit pages at any time. |
| `HOURS = 'Hours'` | Permit pages inside the configured local time window. |

## Paging

Operator paging schedule, audible alert and optional status display.

| Member | Meaning |
| --- | --- |
| `policy: PagePolicy = PagePolicy.HOURS` | Whether to consult the time window when a page arrives. |
| `start_minute: int = 480` | Inclusive local minute after midnight, 0 through 1439. Range 0 to 65,535. |
| `end_minute: int = 1320` | Exclusive end. Equal times permit all day, earlier ends cross midnight. Range 0 to 65,535. |
| `beep: timedelta = timedelta(seconds=15)` | Whole seconds, up to 255. |
| `status: StatusLine | None = None` | None keeps the current status line while paging. |

## Personality

Built-in Windows console choices. A registered name can also be passed as a string.

| Member | Meaning |
| --- | --- |
| `STANDARD = 'STANDARD'` | Standard OpenDoors operator display. |
| `ONE_ROW = 'OD_ONEROW'` | Compact single-row OpenDoors display. |
| `REMOTE_ACCESS = 'REMOTEACCESS'` | RemoteAccess-style display and operator commands. |
| `WILDCAT = 'WILDCAT'` | Wildcat-style display and operator commands. |
| `PC_BOARD = 'PCBOARD'` | PCBoard-style display and operator commands. |

## PersonalityContext

Temporary operator console access. See [console methods](resources.md#personalitycontext).

## PersonalityEvent

Operation requested of an application personality.

| Member | Meaning |
| --- | --- |
| `DISPLAY = 'Display'` | Draw the requested status display. |
| `UPDATE = 'Update'` | Refresh a previously drawn status display. |
| `HOTKEY = 'Hotkey'` | Handle an operator keystroke. |
| `INITIALIZE = 'Initialize'` | Prepare the personality for use. |
| `DEINITIALIZE = 'Deinitialize'` | Release personality state when it is deselected. |

## Popup

One retained menu level. See [Popup.choose](resources.md#popup).

## PopupMenu

Labels and placement for [popup_menu](Door-popup_menu.md) and [popup](Door-popup.md).

| Member | Meaning |
| --- | --- |
| `row: int` | Top row of the popup frame, starting at zero. Range 0 to 65,535. |
| `column: int` | Left column of the popup frame, starting at zero. Range 0 to 65,535. |
| `items: Sequence[str]` | Menu labels in display order, kept for the menu lifetime. |
| `title: str | None = None` | Optional caption in the menu border. |
| `allow_cancel: bool = False` | Let the caller cancel without choosing an item. |
| `pulldown: bool = False` | Report left and right navigation to the surrounding menu bar. |

## PopupResult

Navigation results. A selection is an integer index starting at zero.

| Member | Meaning |
| --- | --- |
| `CANCELLED = 'Cancelled'` | The caller cancelled a menu that allowed cancellation. |
| `LEFT = 'Left'` | Move to the previous pull-down menu. |
| `RIGHT = 'Right'` | Move to the next pull-down menu. |

## ProgramInfo

Program identification used by native displays and logs.

| Member | Meaning |
| --- | --- |
| `name: str` | Program name shown to callers and operators. |
| `version: str` | Version string paired with the program name. |
| `copyright: str` | Copyright notice for the program's About display. |

## Prompt

Message selectors. See [calendar and log selectors](resources.md#prompt).

| Member | Meaning |
| --- | --- |
| `AFTER_CHAT = 'AfterChat'` | Message shown when chat ends. |
| `AFTER_SHELL = 'AfterShell'` | Message shown after returning from the operator shell. |
| `BEFORE_CHAT = 'BeforeChat'` | Message shown before entering chat. |
| `BEFORE_SHELL = 'BeforeShell'` | Message shown before opening the operator shell. |
| `CHAT_REASON = 'ChatReason'` | Ask the caller for the topic of a page. |
| `CONTINUE = 'Continue'` | Ask whether to continue a paginated listing. |
| `HANGING_UP = 'HangingUp'` | Notice sent before hangup. |
| `EXITING = 'Exiting'` | Notice shown when leaving the door. |
| `HELP = 'Help'` | First row of operator key help. Allow 80 columns. |
| `HELP2 = 'Help2'` | Second row of operator help. Keep it within 80 columns. |
| `INACTIVITY_WARNING = 'InactivityWarning'` | Advance warning that idle time is running out. |
| `INACTIVITY_TIMEOUT = 'InactivityTimeout'` | Notice that the inactivity limit was reached. |
| `NO_KEYBOARD = 'NoKeyboard'` | Ten-column indicator for disabled caller input. |
| `NO_SYSOP = 'NoSysop'` | Paging is unavailable at the current time. |
| `NO_RESPONSE = 'NoResponse'` | The operator did not answer before the page expired. |
| `NO_TIME = 'NoTime'` | Notice that the session time balance is exhausted. |
| `OFFLINE = 'Offline'` | Indicator for an unavailable file in a listing. |
| `PAGING = 'Paging'` | Message displayed while trying to reach the operator. |
| `PRESS_KEY = 'PressKey'` | Request a keystroke before continuing. |
| `SENDING_RIP = 'SendingRip'` | Notice shown while sending RIP graphics. |
| `STATUS_TOP = 'StatusTop'` | Top status background. Use 80 display columns. |
| `STATUS_CALLER = 'StatusCaller'` | Include {name}, {location} and {baud} in that order. |
| `STATUS_BOTTOM = 'StatusBottom'` | Bottom status background. Use 79 display columns. |
| `SYSOP_NEXT = 'SysopNext'` | Five-column indicator that the sysop has the next session. |
| `TIME_LEFT = 'TimeLeft'` | Include {minutes} or {minutes:4} for a padded value. |
| `TIME_WARNING = 'TimeWarning'` | Include {minutes}. Maximum 79 bytes after formatting. |
| `WANT_CHAT = 'WantChat'` | Eleven-column indicator that the caller wants to chat. |

## Rect

Inclusive zero-based window coordinates. Operations validate the bounds.

| Member | Meaning |
| --- | --- |
| `left: int` | First column included. Range 0 to 65,535. |
| `top: int` | First row included. Range 0 to 65,535. |
| `right: int` | Last column included. Range 0 to 65,535. |
| `bottom: int` | Last row included. Range 0 to 65,535. |

## Reservation

One queued or acquired ticket. See [reservation methods](resources.md#reservation).

## SavedScreen

Opaque drawing state for this process's sole session.

## Secret

A redacted wrapper for legacy password bytes or checksums. See
[Secret.expose](resources.md#secret).

## SectionNotFound

See [ownership and exceptions](index.md#ownership-and-errors).

## SendError

A partial send. Inspect [accepted bytes and the unsent suffix](Door-write_raw.md)
before retrying.

## SerialOptions

Serial initialization inputs. Zero selects the native default for numeric fields. A
pre-opened transport bypasses numbered-port setup. Hardware address, IRQ, UART FIFO
and FOSSIL options apply to legacy drivers only.

| Member | Meaning |
| --- | --- |
| `address: int = 0` | UART base I/O port address. Range 0 to 65,535. |
| `irq: int = 0` | Zero or 1 through 14. Range 0 to 255. |
| `flow: FlowControl = FlowControl.DEFAULT` | Hardware handshake policy. |
| `receive_buffer: int = 0` | Requested input buffer size in bytes. Range 0 to 65,535. |
| `transmit_buffer: int = 0` | Requested output buffer size in bytes. Range 0 to 65,535. |
| `fifo_trigger: FifoTrigger | int = FifoTrigger.DEFAULT` | Receive FIFO threshold on a compatible UART. |
| `disable_fifo: bool = False` | Disable UART FIFO buffering. |
| `disable_fossil: bool = False` | Bypass the legacy FOSSIL driver. |

## SessionEnded

See [ownership and exceptions](index.md#ownership-and-errors).

## SessionPolicy

Policies that may change during a session. Read the current value before editing it
to preserve the effects of the launcher and operator commands.

| Member | Meaning |
| --- | --- |
| `page: Paging = Paging()` | When and how callers can page the operator. |
| `caller_keyboard: bool = True` | Accept new remote keystrokes. Disabling this discards new caller input. |
| `inactivity_suspended: bool = False` | Suspend idle enforcement without suspending the session time limit. |
| `clear_on_exit: bool = True` | Request a screen clear during exit. |
| `always_clear: bool = True` | Clear even when the caller record requests that the screen be preserved. |
| `rip_window: bool = False` | Preserve the default RIP text window when clearing. |
| `full_color: bool = False` | Send complete color changes. |
| `full_updates: bool = False` | Send unchanged cells too during block updates. |
| `status_enabled: bool = True` | Enable status displays on supporting local interfaces. |
| `diagnostics: bool = False` | Request additional diagnostics on supported diagnostic builds. |

## split_command_line

[Split command bytes](resources.md#split_command_line) before entering a session.

## StatusLine

The eight personality displays and the hidden setting.

| Member | Meaning |
| --- | --- |
| `NORMAL = 'Normal'` | The personality's primary status display. |
| `ALTERNATE1 = 'Alternate1'` | First alternate display, defined by the personality. |
| `ALTERNATE2 = 'Alternate2'` | Second alternate display, defined by the personality. |
| `ALTERNATE3 = 'Alternate3'` | Third alternate display, defined by the personality. |
| `ALTERNATE4 = 'Alternate4'` | Fourth alternate display, defined by the personality. |
| `ALTERNATE5 = 'Alternate5'` | Fifth alternate display, defined by the personality. |
| `ALTERNATE6 = 'Alternate6'` | Sixth alternate display, defined by the personality. |
| `ALTERNATE7 = 'Alternate7'` | Seventh alternate display, defined by the personality. |
| `HIDDEN = 'Hidden'` | Hide the operator status line. |

## SystemInfo

Frozen BBS record. Assign changes through [door.system](Door-system.md).

| Member | Meaning |
| --- | --- |
| `name: str` | BBS name supplied by the host. |
| `sysop: str` | Name of the system operator. |
| `node: int` | Effective node number after startup processing. Range 0 to 65,535. |
| `calls: int = 0` | System-wide call count from EXITINFO. Range -2,147,483,648 to 2,147,483,647. |
| `last_caller: str = ''` | Previous caller’s name. |
| `start_date: str = ''` | Starting date of the BBS traffic log. |
| `busy_per_hour: tuple[int, ...] = (0,) * 24` | Hourly traffic counters indexed by hour 0 through 23. Exactly 24 elements. |
| `busy_per_day: tuple[int, ...] = (0,) * 7` | Daily traffic counters indexed from Sunday through Saturday. Exactly 7 elements. |
| `sysop_next: bool = False` | True requests that the BBS reserve the next session for the sysop. |
| `last_handle: str = ''` | Previous caller’s alias in RemoteAccess 2.x. |
| `event_status: EventStatus | int = EventStatus.DELETED` | State of the next BBS event. |
| `event_start_time: str = ''` | Scheduled event time, normally HH:MM. |
| `event_error_level: int = 0` | BBS error level associated with this event. Range 0 to 255. |
| `event_days: int = 0` | Sunday through Saturday in bits 0–6. Bit 7 means every day. Range 0 to 255. |
| `event_force: bool = False` | True for a forced event. |
| `event_last_run: str = ''` | Date when the BBS event last ran. |

## TelnetBinary

Directions in which a Telnet connection uses BINARY, relative to the door. IAC
escaping still applies in both directions.

| Member | Meaning |
| --- | --- |
| `NONE = 'none'` | Neither direction uses BINARY. |
| `RECEIVE = 'rx'` | Receive binary data from the peer. |
| `TRANSMIT = 'tx'` | Transmit binary data to the peer. |
| `BOTH = 'both'` | Use BINARY for sending and receiving. |

## TelnetStatus

Effective Telnet BINARY directions and their source.

| Member | Meaning |
| --- | --- |
| `mode: TelnetBinary` | Effective BINARY directions, including any fallback before a report. |
| `reported: bool` | True once the peer has supplied a valid STATUS snapshot. |

## Terminal

BBS-reported terminal capabilities. A local window can be smaller.

| Member | Meaning |
| --- | --- |
| `columns: int` | Reported width of the text display in cells. Range 0 to 65,535. |
| `rows: int` | Reported screen length in text rows. Range 0 to 65,535. |
| `ansi: bool` | The terminal supports ANSI escape sequences. |
| `rip: bool` | The terminal supports Remote Imaging Protocol graphics. |
| `encoding: Encoding` | Current connection codec for text input and output. |
| `avatar: bool = False` | The terminal supports AVATAR commands. |
| `rip_version: int = 0` | RIP version byte supplied by RemoteAccess. Zero when unavailable. Range 0 to 255. |
| `eight_bit: bool = False` | Whether the path supports eight-bit characters. |

## TextFormat

Line break and wrapping policy in the multiline editor.

| Member | Meaning |
| --- | --- |
| `PARAGRAPHS = 'Paragraphs'` | Wrap paragraphs for display without storing soft breaks. |
| `LINES = 'Lines'` | Wrap text and store the resulting line breaks. |
| `NO_WORD_WRAP = 'NoWordWrap'` | Store line breaks without wrapping newly entered text. |
| `FTSC = 'Ftsc'` | Use CR paragraph breaks and skip FTSC control lines in the display. |

## TimeExpired

See [ownership and exceptions](index.md#ownership-and-errors).

## TimeRemaining

Special time balance returned instead of a finite timedelta.

| Member | Meaning |
| --- | --- |
| `AT_MAXIMUM = 'at_maximum'` | The V6 counter is saturated. The BBS may have no deadline or a distant one. |

## Unsupported

See [ownership and exceptions](index.md#ownership-and-errors).

## USAGE

A string summarizing the portable options accepted by [Door.from_args](Door-from_args.md).
Use `print(f"quiz.py {USAGE}")` to include them in your own command-line help
without parsing arguments or opening a session.

## User

Frozen caller record. Assign a modified snapshot through [door.user](Door-user.md).
Text limits count encoded bytes.

| Member | Meaning |
| --- | --- |
| `name: str` | Current caller’s name. |
| `alias: str` | Caller’s handle when available. |
| `location: str` | Caller’s city or other location text. |
| `security: int` | Current numeric BBS access level. Range 0 to 65,535. |
| `name_bytes: bytes` | Original encoded name bytes. Read-only. |
| `id: bytes | None` | Opaque persistent identity when available. Read-only. |
| `password: Secret[bytes] = Secret(b'')` | Password bytes from the caller record. An empty field can also mean unavailable. Use `Secret.expose` only where needed. Keep decoded text out of logs. |
| `data_phone: str = ''` | Data or business telephone number. |
| `home_phone: str = ''` | Home telephone number from the caller record. |
| `last_time: str = ''` | Time of the previous call, normally HH:MM. |
| `last_date: str = ''` | Date of the previous call in the host’s format. |
| `attribute: int = 0` | First EXITINFO attribute mask, including the screen-clearing preference. Range 0 to 255. |
| `flags: bytes = bytes(4)` | Four bytes of BBS-defined access flags. Exactly 4 bytes. |
| `net_credit: int = 0` | Remaining NetMail credit. Range 0 to 4,294,967,295. |
| `account_credit: int = 0` | Separate session credit in pre-RA2 EXITINFO records. Range 0 to 4,294,967,295. |
| `pending: int = 0` | Value of NetMail written by this caller and pending processing. Range 0 to 4,294,967,295. |
| `messages: int = 0` | Total messages written by the caller. Range 0 to 65,535. |
| `last_read: int = 0` | Highest message number read. Range 0 to 4,294,967,295. |
| `calls: int = 0` | Number of calls made by this user. Range 0 to 4,294,967,295. |
| `uploads: int = 0` | Files uploaded by the caller. Range 0 to 4,294,967,295. |
| `downloads: int = 0` | Files downloaded by the caller. Range 0 to 4,294,967,295. |
| `upload_kb: int = 0` | Total uploaded kilobytes. Range 0 to 4,294,967,295. |
| `download_kb: int = 0` | Total downloaded kilobytes. Range 0 to 4,294,967,295. |
| `today_kb: int = 0` | Kilobytes downloaded today. Range 0 to 4,294,967,295. |
| `minutes_used: int = 0` | Elapsed BBS session minutes reported by EXITINFO. Range 0 to 65,535. |
| `screen_length: int = 0` | Reported terminal rows. Range 0 to 65,535. |
| `calls_since_password_change: int = 0` | Calls since the last password change. Range 0 to 255. |
| `attrib2: int = 0` | Second EXITINFO caller attribute mask. Range 0 to 255. |
| `group: int = 0` | Caller’s RemoteAccess group number. Range 0 to 65,535. |
| `netmail_entered: bool = False` | True when new NetMail has been entered. |
| `echomail_entered: bool = False` | True when new EchoMail has been entered. |
| `login_time: str = ''` | Time of the current BBS login, normally HH:MM. |
| `login_date: str = ''` | Date of the current BBS login. |
| `login_security: int = 0` | Security level at login from EXITINFO.BBS. Range -2,147,483,648 to 2,147,483,647. |
| `number: int = 0` | BBS user database record number. Numbering depends on the host. Range 0 to 65,535. |
| `read_through: int = 0` | Raw signed EXITINFO read-through value. Range -32,768 to 32,767. |
| `pages: int = 0` | Number of requests to page the operator. Range -32,768 to 32,767. |
| `download_limit_kb: int = 0` | Download allowance for this call in kilobytes. Range -32,768 to 32,767. |
| `created_at: str = ''` | Creation time recorded by EXITINFO. |
| `login_password: Secret[bytes] = Secret(b'')` | Password captured at login. Keep private. |
| `wants_chat: bool = False` | True when the caller has requested chat. |
| `ansi: bool = False` | True permits ANSI terminal commands. |
| `minutes_deducted: int = 0` | Time deducted during this call in extended RemoteAccess records. Range -32,768 to 32,767. |
| `menu_stack: tuple[str, ...] = ('',) * 50` | BBS menu history with up to 50 menu names. Exactly 50 elements. |
| `menu_depth: int = 0` | BBS menu stack position. QuickBBS allows 0 through 20, other layouts through 50. Range 0 to 255. |
| `comment: str = ''` | Operator’s private note about this caller. |
| `first_call: str = ''` | First call date from the host. |
| `combined_record: bytes = bytes(200)` | Bitmap of combined message areas, starting with the low bit of byte zero. Exactly 200 bytes. |
| `birthday: str = ''` | Birth date used by supported status displays. |
| `subscription_expiry_date: str = ''` | Subscription expiration date in the host’s date format. |
| `screen_width: int = 0` | Reported terminal columns. Range 0 to 65,535. |
| `language: int = 0` | RemoteAccess language table index. Range 0 to 255. |
| `date_format: int = 0` | RemoteAccess date display selector. Range 0 to 255. |
| `forward_to: str = ''` | RemoteAccess message forwarding destination. |
| `error_free: bool = False` | True denotes a connection reported as error-corrected. |
| `emsi_session: bool = False` | IEMSI session flag from RemoteAccess. |
| `emsi_terminal: str = ''` | IEMSI terminal definition. |
| `emsi_protocols: str = ''` | Transfer protocols reported by the IEMSI client. |
| `emsi_capabilities: str = ''` | Client capability list from the IEMSI handshake. |
| `emsi_requests: str = ''` | Client requests from the IEMSI handshake. |
| `emsi_software: str = ''` | IEMSI client software identification. |
| `hold_attr1: int = 0` | First held-message attribute byte. Range 0 to 255. |
| `hold_attr2: int = 0` | Second held-message attribute byte. Range 0 to 255. |
| `hold_len: int = 0` | Raw held-message length byte. Range 0 to 255. |
| `chat_reason: str = ''` | Reason given for requesting an operator chat. |
| `call_sign: str = ''` | Caller’s amateur radio call sign. |
| `message_area: int = 0` | Current message area number. Range 0 to 65,535. |
| `file_area: int = 0` | Current file area number. Range 0 to 65,535. |
| `protocol: int = 0` | RemoteAccess default transfer protocol selector. Range 0 to 255. |
| `file_group: int = 0` | Current file group number. Range 0 to 65,535. |
| `last_birthday_check: int = 0` | RemoteAccess last date-of-birth check byte. Range 0 to 255. |
| `sex: int = 0` | Single-byte value supplied by the BBS. Range 0 to 255. |
| `xi_record: int = 0` | Record number in USERXI.BBS. Range 0 to 4,294,967,295. |
| `message_group: int = 0` | Current message group number. Range 0 to 65,535. |
| `avatar: bool = False` | True permits AVATAR terminal commands. |
| `organization: str = ''` | Organization from the extended caller record. |
| `address: tuple[str, ...] = ('',) * 3` | Up to three postal address lines. Exactly 3 elements. |
| `password_crc: Secret[int] = Secret(0)` | Stored RemoteAccess password checksum. Keep private. |
| `login_password_crc: Secret[int] = Secret(0)` | Password checksum at login. Keep private. |
| `last_cost_menu: str = ''` | Base name of the last chargeable menu. |
| `menu_cost: int = 0` | Cost per minute associated with `last_cost_menu`. Range 0 to 65,535. |
| `rip: bool = False` | True when RIP graphics are active. |
| `rip_version: int = 0` | Raw RIP version byte supplied by RemoteAccess. Range 0 to 255. |
| `attrib3: int = 0` | Third RemoteAccess caller attribute mask. Range 0 to 255. |
| `expert: bool = False` | Expert mode preference from TRIBBS.SYS. |

## WindowIcon

Built-in icon choices. Also accepts an integer resource ID or string resource name.

| Member | Meaning |
| --- | --- |
| `APPLICATION = 'Application'` | Standard Windows application icon. |
| `INFORMATION = 'Information'` | System information icon. |
| `WARNING = 'Warning'` | System warning icon. |
| `ERROR = 'Error'` | System error icon. |
| `QUESTION = 'Question'` | System question mark icon. |
| `SHIELD = 'Shield'` | Windows security shield icon. |

## WindowOptions

Windows frame options. Console applications store these without creating a frame.

| Member | Meaning |
| --- | --- |
| `show: WindowShow | int = WindowShow.DEFAULT` | Initial frame visibility and size state. |
| `icon: WindowIcon | int | str | None = None` | Shared system or application icon. None leaves the default in place. |

## WindowShow

Built-in frame display modes. A raw integer represents a Windows show command.

| Member | Meaning |
| --- | --- |
| `DEFAULT = 'Default'` | Use the library's default window state. |
| `MINIMIZED = 'Minimized'` | Start with the frame minimized. |

## WindowStyle

Complete IBM text attributes for a temporary text window.

| Member | Meaning |
| --- | --- |
| `border: int = 31` | Attribute for the frame characters. Range 0 to 255. |
| `title: int = 30` | Attribute for the title in the frame. Range 0 to 255. |
| `interior: int = 23` | Attribute used to fill the inside of the window. Range 0 to 255. |
