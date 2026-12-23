# Configuration and command lines

OpenDoors can receive settings from the BBS door-information file, its standard
command line, a configuration file, and assignments made by the door itself. The
exact source is less important than timing: settings which control
initialization must be established before
[`od_init()`](../reference/api/od_init.md).

On Unix-like and DOS programs, pass `argc` and `argv` to
[`od_parse_cmd_line()`](../reference/api/od_parse_cmd_line.md). The Windows form
accepts the command-line string supplied to `WinMain`. Programs which need to
split such a string independently may use
[`od_split_cmd_line()`](../reference/api/od_split_cmd_line.md) and must later
release its result with
[`od_free_split_cmd_line()`](../reference/api/od_free_split_cmd_line.md).

The standard parser recognizes OpenDoors options and can pass application
options to callbacks installed in [`od_control`](../reference/control/index.md).
The configuration component is selected through
[`od_control.od_config_file`](../reference/control/customization.md);
[`INCLUDE_CONFIG_FILE`](../reference/constants/components.md) enables the built-in
component, while
[`NO_CONFIG_FILE`](../reference/constants/components.md) disables it. Set
[`od_control.od_config_filename`](../reference/control/customization.md) to
override the default name and use
[`od_control.od_config_function`](../reference/control/customization.md) for
program-specific keywords.

Door-information files supply the caller, system, connection, and time-limit
state used to populate [`od_control`](../reference/control/index.md). OpenDoors
recognizes several established BBS formats as well as Door32 and socket-oriented
operation. Programs should read the normalized
[`od_control`](../reference/control/index.md) fields rather than parse the
original file a second time.

## Selecting a configuration file

Enable the built-in reader before initialization.

```c
od_control.od_config_file = INCLUDE_CONFIG_FILE;
```

Leaving [`od_config_filename`](../reference/control/customization.md#od_config_filename)
at `NULL` selects the optional `door.cfg` in the current directory. Use that
exact case on case-sensitive file systems. The examples include a commented
`door.cfg` that you can adapt for your door.

An explicit filename makes the file **required**, even if the name is
`"door.cfg"`. For example, set `od_control.od_config_filename = "MYDOOR.CFG";`
before initialization. If the path contains a directory separator or drive
and cannot be opened, OpenDoors retries the basename in the current directory
when it fits in the 257-byte buffer. Failure to open a required file, including
an empty filename, ends startup with [`ERR_FILEOPEN`](../reference/constants/errors.md#err_fileopen).

## Built-in settings

Use one keyword per line, followed by any options. Separate them with spaces
or tabs. A semicolon starts a comment. The reader skips blank lines, folds
keywords to uppercase and keeps at most 32 keyword characters. Keep lines
short enough for a single read of 256 bytes including the line ending.
Settings are processed in file order. For example, put `BBSDir` before
`CustomFileName` so the search uses the intended directory.

The names below are the defaults in
[`od_cfg_text`](../reference/control/customization.md#od_cfg_text).

### Files and startup

- `BBSDir` sets the drop-file search path (up to 59 characters).
- `DoorDir` requests a working directory change after initialization (up to
  79 characters). OpenDoors ignores an empty value or a request for which it
  cannot save the original directory. It restores the saved directory on exit.
- `LogFileName` sets the [log](logging.md) path (up to 79 characters).
  `DisableLogging` suppresses logging.
- `Node` supplies the startup node number. OpenDoors checks `TASK`, then
  `SBBSNNUM`, then the configuration value, then an existing nonzero
  [`od_node`](../reference/control/connection.md#od_node), and finally defaults to 1. A drop file may supply a new value.
- `LocalMode` requests local operation. When drop-file processing is enabled,
  an explicit `BBSDEV_DRP` takes precedence over this request.
- `CustomFileName` and successive `CustomFileLine` settings define a
  [custom drop file](door-information-formats.md).
- `SysopName` and `SystemName` override the names after drop-file processing.
  Each accepts up to 39 characters.
- `Personality` selects a local personality when the
  [multiple-personality component](../reference/constants/components.md#include_mps)
  is enabled on a supported display.

### Paging and time limits

- Use `SundayPagingHours` through `SaturdayPagingHours` with two 24-hour
  times, for example `MondayPagingHours 08:30 22:00`. The reader uses the
  weekday at startup. With [`PAGE_USE_HOURS`](../reference/constants/session.md#page_use_hours), [`od_page()`](../reference/api/od_page.md)
  includes the start and excludes the end. An earlier end crosses midnight.
  **Equal times permit paging all day.** Use [`PAGE_DISABLE`](../reference/constants/session.md#page_disable) to refuse pages.
- `PageDuration` sets the length of a page in seconds.
- `MaximumDoorTime` caps the caller's remaining time at 1 to 1,440 minutes.
  Values outside this range impose no additional cap.
- `InactivityTimeout` overrides the initial 200-second limit with a positive
  value. Zero leaves the limit unchanged. To disable inactivity shutdown,
  set [`od_inactivity`](../reference/control/customization.md#od_inactivity)
  to zero after initialization.

### Colors

Use the spelling `Colour` in the built-in keywords. Values follow
[`od_color_config()`](../reference/api/od_color_config.md), for example
`ChatUserColour Bright white on black`.

| Display | Settings |
| --- | --- |
| Chat | `ChatUserColour`, `ChatSysopColour` |
| File listings | `FileListTitleColour`, `FileListNameColour`, `FileListSizeColour`, `FileListDescriptionColour`, `FileListOfflineColour` |
| Continue prompt | `PagePromptColour` |
| Popup menus | `PopupMenuTitleColour`, `PopupMenuBorderColour`, `PopupMenuTextColour`, `PopupMenuKeyColour`, `PopupMenuHighlightColour`, `PopupMenuHighKeyColour` |

### Swapping and serial communications

These settings depend on the target platform and communications driver.

- `SwappingDir` supplies the disk swapping directory. `SwappingNoEMS`
  disables EMS swapping and `SwappingDisable` disables swapping altogether.
- `LockedBPS` supplies the forced rate. A value of 1 leaves the rate alone.
  A local zero rate takes precedence unless [`DIS_LOCAL_OVERRIDE`](../reference/constants/session.md#dis_local_override) is set.
  `SerialPort` selects the zero-based port number (normally 0 for COM1).
- `NoFossil` disables FOSSIL use. For direct UART access, `PortAddress`
  supplies the hexadecimal base address and `PortIRQ` the interrupt number.
  The parser skips leading non-hexadecimal characters and leaves the address
  unchanged if it finds no hexadecimal digit.
- `ReceiveBuffer` and `TransmitBuffer` set buffer sizes. `NoFIFO` disables
  FIFO use and `FIFOTriggerSize` sets the receive trigger level.
- `DisableDTR` supplies the modem command sequence for disabling DTR response.
  `NoDTRDisable` suppresses this step.

## Adding application settings

Install [`od_config_function`](../reference/control/customization.md#od_config_function)
before initialization. It receives each nonblank line after built-in processing.
Ignore keywords you do not handle. For `RegisteredTo John Smith` the callback
receives `"REGISTEREDTO"` and `"John Smith"`. A keyword alone supplies an empty
option string. Copy any text you need to keep before returning.

This example accepts a numeric registration key, a default text color, and
a presence-only `DisplayWinners` setting.

```c
#include <stdlib.h>
#include <string.h>
#include "OpenDoor.h"

static unsigned long key;
static BYTE default_color = 0x07;
static BOOL display_winners = FALSE;

static void ODCALLBACK custom_line_function(char *keyword, char *options)
{
   if (strcmp(keyword, "REGISTRATIONKEY") == 0)
      key = strtoul(options, NULL, 10);
   else if (strcmp(keyword, "DEFAULTCOLOR") == 0)
      default_color = od_color_config(options);
   else if (strcmp(keyword, "DISPLAYWINNERS") == 0)
      display_winners = TRUE;
}

int main(void)
{
   od_control.od_config_file = INCLUDE_CONFIG_FILE;
   od_control.od_config_function = custom_line_function;
   od_init();
   od_set_attrib(default_color);
   /* Use key and display_winners here. */
   od_exit(0, FALSE);
   return 0;
}
```
