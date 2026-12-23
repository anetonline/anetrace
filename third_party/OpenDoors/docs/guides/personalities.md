# Console personalities

The DOS and Windows-console versions of OpenDoors can replace their local status display and sysop
function keys as a unit. Each such unit is called a *personality*. OpenDoors
includes Standard, OD_ONEROW, PCBoard, RemoteAccess, and Wildcat personalities;
a door may also supply its own.

DOS, DOS32 and standard Windows consoles display personalities locally.
[Expanded Windows consoles](terminal-screen.md) skip personality selection
and use the entire drawing area for door output. Personality screen
functions never send output to the remote terminal.

## Writing a personality

Include [`OpenDoor.h`](../reference/api/index.md) and
[`ODStat.h`](../reference/personality/index.md), then define an
[`OD_PERSONALITY_PROC`](../reference/types.md). OpenDoors calls the procedure
with a [`PEROP_*`](../reference/constants/components.md#personality-procedure-operations)
operation:

- [`PEROP_INITIALIZE`](../reference/constants/components.md#personality-procedure-operations)
  establishes function keys and initial state.
- [`PEROP_DISPLAY1`](../reference/constants/components.md#personality-procedure-operations)
  through [`PEROP_DISPLAY8`](../reference/constants/components.md#personality-procedure-operations)
  draw complete displays.
- [`PEROP_UPDATE1`](../reference/constants/components.md#personality-procedure-operations)
  through [`PEROP_UPDATE8`](../reference/constants/components.md#personality-procedure-operations)
  update changing fields.
- [`PEROP_CUSTOMKEY`](../reference/constants/components.md#personality-procedure-operations)
  handles the key in
  [`od_control.od_last_hot`](../reference/control/runtime.md).
- [`PEROP_DEINITIALIZE`](../reference/constants/components.md#personality-procedure-operations)
  removes keys and releases personality state.

Install custom keys with
[`ODStatAddKey()`](../reference/personality/ODStatAddKey.md), and remove every
installed key with
[`ODStatRemoveKey()`](../reference/personality/ODStatRemoveKey.md) during
deinitialization. After changing a value displayed by the current status line,
[`ODStatForceStatusUpdate()`](../reference/personality/ODStatForceStatusUpdate.md)
requests its incremental update operation.

## Drawing the local display

The output procedures in [`ODStat.h`](../reference/personality/index.md) use
one-based local-screen coordinates. During a display or update callback,
OpenDoors permits access to the complete 80 by 25 local screen and restores the
door's output boundary afterward.

[`ODScrnSetAttribute()`](../reference/personality/ODScrnSetAttribute.md) and
[`ODScrnSetCursorPos()`](../reference/personality/ODScrnSetCursorPos.md) select
the output settings. Text can then be written with
[`ODScrnDisplayChar()`](../reference/personality/ODScrnDisplayChar.md),
[`ODScrnDisplayBuffer()`](../reference/personality/ODScrnDisplayBuffer.md),
[`ODScrnDisplayString()`](../reference/personality/ODScrnDisplayString.md), or
[`ODScrnPrintf()`](../reference/personality/ODScrnPrintf.md).

Rectangles can be cached with
[`ODScrnGetText()`](../reference/personality/ODScrnGetText.md) and restored with
[`ODScrnPutText()`](../reference/personality/ODScrnPutText.md). Their buffers
contain row-major character/attribute pairs and therefore require
`2 * width * height` bytes. Both corners are inclusive.

[`szStatusText`](../reference/personality/szStatusText.md) is the traditional
80-byte shared work area. A personality may instead use its own storage.

## Selecting a personality

To choose a default, assign its procedure to
[`od_control.od_default_personality`](../reference/control/customization.md#od_default_personality)
before initialization. The default applies when configuration does not
select a valid name. A null pointer selects the standard personality.

Register a custom name and procedure before initialization with
[`od_add_personality()`](../reference/api/od_add_personality.md). Select a
registered name at run time with
[`od_set_personality()`](../reference/api/od_set_personality.md). Both calls
work without the configuration reader or the multiple-personality component.

To let the operator select a registered name with the `Personality`
configuration keyword, enable both components before initialization.

```c
od_control.od_config_file = INCLUDE_CONFIG_FILE;
od_control.od_mps = INCLUDE_MPS;
```

The output bounds passed to [`od_add_personality()`](../reference/api/od_add_personality.md)
describe the portion reserved for normal door output. For example, lines 1
through 23 leave lines 24 and 25 for the personality.

## Detailed reference

DOS applications and statically linked Windows console applications can use
the personality SDK. On Windows, `OpenDoors::StaticConsole` defines
`OD_WINDOWS_CONSOLE` and selects the static library. The DLL lacks the
personality helpers and shared status buffer.
See [`ODStat.h`](../reference/personality/index.md) for the public declarations.

The following table pairs each built-in name with the procedure to assign
as the default.

| Personality name | Procedure |
| --- | --- |
| `STANDARD` | [`PER_OPENDOORS`](../reference/constants/components.md#per_opendoors) |
| `OD_ONEROW` | [`PER_OD_ONEROW`](../reference/constants/components.md#per_od_onerow) |
| `PCBOARD` | [`PER_PCBOARD`](../reference/constants/components.md#per_pcboard) |
| `REMOTEACCESS` | [`PER_RA`](../reference/constants/components.md#per_ra) |
| `WILDCAT` | [`PER_WILDCAT`](../reference/constants/components.md#per_wildcat) |

The PCBoard, RemoteAccess and Wildcat personalities mimic the status lines and function keys used by the BBS packages with those names. The Standard personality, which is the personality used by default, is a trimmed down version of the status lines provided by OpenDoors 4.10 and earlier. OD_ONEROW is a compact Standard-style personality which reserves only row 25, leaving rows 1 through 24 for door output. Its normal row omits security and connection speed. F8 and F9 show its first and second help text, respectively; F10 hides the status row, and F1 restores the normal row.

A custom personality can set
[`od_control.od_page_statusline`](../reference/control/runtime.md#od_page_statusline)
to choose the status line shown when the caller pages the operator.
