# Console personality SDK

`ODStat.h` accompanies [`OpenDoor.h`](../api/index.md) for writing local
status lines and sysop-key handlers. It provides local screen output,
status helpers and the shared [`szStatusText`](szStatusText.md) buffer.

DOS applications can use the SDK directly. On Windows link
`OpenDoors::StaticConsole`, or define `OD_WINDOWS_CONSOLE` and
[`OD_WIN32_STATIC`](../constants/general.md#od_win32_static) and link the
static library. The Windows DLL does not
export these helpers or the status buffer. Unix builds do not expose
the personality SDK.

See [console personalities](../../guides/personalities.md) for callback
lifetimes and personality selection. The [raw Rust bindings](../rust/sys.md#windows-console-personalities)
include these declarations for static Windows builds.
