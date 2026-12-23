# Building and linking

OpenDoors supports current Windows, Linux, and macOS toolchains through CMake.
It also retains legacy makefiles and a separate Open Watcom project for
16-bit and 32-bit DOS.

## Current host builds

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
cmake --install build --config Release --prefix /path/to/prefix
```

The test tree requires a Python 3 interpreter. If `BUILD_TESTING` was not
specified and Python 3 is unavailable, CMake sets `BUILD_TESTING=OFF` and the
libraries, examples, and install targets remain available. Pass
`-DBUILD_TESTING=ON` when tests are required; configuration then fails rather
than silently omitting them if Python 3 cannot be found.

Both library variants are enabled by default. They can be selected
independently; at least one must remain enabled:

```sh
cmake -S . -B build \
  -DOPENDOORS_BUILD_SHARED=ON \
  -DOPENDOORS_BUILD_STATIC=OFF
```

The example above builds only the shared library. With both variants
enabled, Unix-like systems produce `libODoors.so` (`libODoors.dylib` on macOS)
and `libODoors.a`. On Windows, MSVC and MinGW both produce `ODoors64.dll`.
MSVC names the import and static libraries `ODoorW.lib` and
`ODoors-static.lib`. MinGW names them `libODoorW.dll.a` and
`libODoors-static.a`.

The install step installs the selected libraries, [`OpenDoor.h`](../reference/api/index.md),
[`ODStat.h`](../reference/personality/index.md), the license, and
CMake package files. CMake desktop SDKs also include the [C++20 interface](../reference/cpp/index.md)
`opendoors.hpp` and its supporting headers. When upgrading from 6.3,
[rebuild against the new ABI](versioning.md#upgrading-from-63-to-64).
A downstream CMake project can request either installed library variant.

```cmake
find_package(OpenDoors 6.4 CONFIG REQUIRED COMPONENTS Static)
target_link_libraries(mydoor PRIVATE OpenDoors::Static)
```

Use the `Shared` component and `OpenDoors::Shared` target for dynamic linking.
Requesting a component which was not built causes `find_package()` to fail.
Windows CMake packages expose a console target for each enabled variant,
`SharedConsole`, `StaticConsole` or `StaticMTConsole`. Each links the same
binary as its base target and propagates `OD_WINDOWS_CONSOLE`, which selects
the `argc`/`argv` spelling of [`od_parse_cmd_line()`](../reference/api/od_parse_cmd_line.md).
A program may instead link the ordinary target and call
[`od_parse_cmd_line_cons()`](../reference/api/od_parse_cmd_line_cons.md)
explicitly.
On Windows, `OpenDoors::Static` also supplies the required
[`OD_WIN32_STATIC`](../reference/constants/general.md) definition. Projects
which link `ODoors-static.lib` without the CMake target must define it
themselves before including [`OpenDoor.h`](../reference/api/index.md).

With MSVC, `OPENDOORS_BUILD_MSVC_STATIC_MT=ON` adds
`OpenDoors::StaticMT` and `ODoors-static-mt.lib`, built with Microsoft's
static C runtime. The option requires `OPENDOORS_BUILD_STATIC=ON` and is not
available with other compilers. MinGW uses `OpenDoors::Shared` and
`OpenDoors::Static`, but its `.dll.a` and `.a` libraries are distinct from
MSVC's `.lib` files.

When linking `OpenDoors::StaticMT`, select the matching runtime on your
executable. Use `/MT` for the release SDK and `/MTd` with a Debug SDK.
The following example assumes `cmake_minimum_required(VERSION 3.20)`
or later before `project()`.

```cmake
target_link_libraries(mydoor PRIVATE OpenDoors::StaticMT)
set_property(TARGET mydoor PROPERTY MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>")
```

The PowerShell wrapper selects an MSVC architecture and keeps each build tree
separate:

```powershell
.\build-msvc.ps1 -Architecture x64 -Configuration Release
.\build-msvc.ps1 -Architecture x86 -Configuration Debug
```

Use `-Clean` when the selected build tree must be recreated. All example
programs are self-contained apart from their OpenDoors dependency.

## Open Watcom for Windows 95 and NT 4.0

Use the `OpenDoors-<version>-windows-openwatcom-x86.zip` release package
for either system.
It supplies a static C library and a linker response file. From the
extracted SDK root, build a console door named `door.c` with Open Watcom 2.0.

```sh
wcc386 -bt=nt -bm -3r -za99 -dWIN32 -dOD_WIN32_STATIC -dOD_WINDOWS_CONSOLE -i=include -fo=door.obj door.c
wlink system win95 runtime console=4.0 name door.exe file door.obj @odoors.rsp
```

The response file links `lib/ODWin32.lib` and Winsock 1 and embeds
`lib/ODRes.res`. Use the multithreaded runtime (`-bm`) and register calling
convention (`-3r`) throughout the door. See the SDK's `README.TXT` for the
included GUI example and [Windows programming](windows.md#console-character-encoding)
for console encoding on each system.

## Unix operator display

Build the optional local display with CMake 3.22 or later. The OpenDoors
source tree includes the SyncTERM console component and CP437 font it uses.

```sh
cmake -S . -B build -DOPENDOORS_BUILD_LOCAL_DISPLAY=ON \
  -DCMAKE_INSTALL_PREFIX=/path/to/prefix
cmake --build build --parallel
cmake --install build
```

The terminal, Wayland, and X11 backends run inside the door process. Quartz
and SDL run in `opendoors-local-display` so they can use its main thread.
For those backends, bundle the helper next to the door executable. OpenDoors
looks there even when the door starts from another working directory or
through a symbolic link. CMake builds the helper in `build/bin` when Quartz
or SDL is available and installs it in `CMAKE_INSTALL_BINDIR`. For a helper
kept elsewhere, set `OPENDOORS_LOCAL_DISPLAY_HELPER` to its absolute path.

Set `OPENDOORS_LOCAL_DISPLAY=window` to open a separate window. On macOS
this selects Quartz. On other Unix systems it tries Wayland and then X11,
depending on the build and desktop session. The values `wayland`, `x11`,
`quartz`, and `sdl` select a specific backend. SDL uses the SDL2 development
headers at build time and loads the SDL2 library at runtime.

For a local login, the backend provides the CP437 display and local keyboard.
The default drawing area is 80×25. A door can request a
[larger local text screen](terminal-screen.md#larger-local-text-screens). When no backend is selected, it uses a terminal if stdin and
stdout are terminals, or tries a window otherwise. Select `tty` to request
the terminal explicitly. A silent login or a login without a usable backend
can still use the legacy stdio path.

For a remote caller, OpenDoors uses the operator terminal by default when
the caller is on a socket and stdout is a terminal. Otherwise it tries a
separate window. The Unix operator display presents text without forwarding
its keyboard to the caller's input queue. A door can open bitmap mode in
an X11 or Wayland operator window and receive its input through the bitmap
API. A stdio caller keeps its input and output streams, and a failed
operator display leaves the caller connected. Set `OPENDOORS_LOCAL_DISPLAY=off`
to disable the local interface on any platform for local logins and remote
calls. For remote callers, `-SILENT` also suppresses local presentation.

## Windows operator display

Build with CMake 3.22 or later and `-DOPENDOORS_BUILD_LOCAL_DISPLAY=ON`.
Set `OPENDOORS_LOCAL_DISPLAY=window` before starting a Windows console
door to select the st_console GDI window for local text and input. If
the window cannot start, OpenDoors falls back to the native console.

Use [`od_local_bitmap_open()`](../reference/api/od_local_bitmap_open.md) to
switch a GDI, X11, or Wayland operator window to indexed bitmap mode
during a local login or a remote call.
The Windows GDI backend is available in the shared and regular static
libraries. The optional MSVC static-CRT library uses its native console
presenter.

## DOS

The DOS project is deliberately separate from the host CMake project. With
Open Watcom 2.0 configured in the environment:

```sh
cmake -S dos -B build/dos -G "Watcom WMake" \
  -D CMAKE_SYSTEM_NAME=DOS \
  -D CMAKE_SYSTEM_PROCESSOR=I86 \
  -D CMAKE_BUILD_TYPE=Release
cmake --build build/dos
```

This creates the large-model `ODoorl.lib` library. The normal CI build also
runs its DOS smoke test under DOSBox.

### 32-bit flat-model DOS

The same DOS-specific project selects a separate implementation when
[`CMAKE_SYSTEM_PROCESSOR`](https://cmake.org/cmake/help/latest/variable/CMAKE_SYSTEM_PROCESSOR.html)
is `I386`:

```sh
CC=wcl386 cmake -S dos -B build/dos32 -G "Unix Makefiles" \
  -D CMAKE_SYSTEM_NAME=DOS \
  -D CMAKE_SYSTEM_PROCESSOR=I386 \
  -D CMAKE_BUILD_TYPE=Release
cmake --build build/dos32
```

This defaults to Open Watcom's `dos4g` linker system and produces
DOS/4GW-compatible LE executables. For native DOS/32A LX executables with the
extender embedded, configure a separate directory with:

```sh
CC=wcl386 cmake -S dos -B build/dos32a -G "Unix Makefiles" \
  -D CMAKE_SYSTEM_NAME=DOS \
  -D CMAKE_SYSTEM_PROCESSOR=I386 \
  -D CMAKE_BUILD_TYPE=Release \
  -D OPENDOORS_DOS32_EXTENDER=DOS32A
cmake --build build/dos32a
```

The build creates two libraries. `ODOOR32R.lib` is for applications compiled
with Open Watcom's `-3r` register convention; `ODOOR32S.lib` is for the `-3s`
stack convention. Every object in an application must use the convention
matching the selected library. [`OpenDoor.h`](../reference/api/index.md)
selects the matching API callback convention from the compiler mode and scopes
its enumeration and structure layout so unrelated compiler defaults cannot
change the DOS32 ABI.

The libraries target ordinary 32-bit flat-model DOS applications and do not
fix the executable format or extender. CI links and runs them as both
DOS/4GW LE and native DOS/32A LX programs. Release example executables use the
native DOS/32A link system and do not require a separate extender file. This
product uses DOS/32 Advanced DOS Extender technology.

The 32-bit DOS communication implementation supports both
[`COM_FOSSIL`](../reference/constants/session.md#communication-methods) and
[`COM_INTERNAL`](../reference/constants/session.md#communication-methods).
FOSSIL block calls use DPMI conventional memory as a transfer buffer and fall
back to byte-at-a-time calls when that buffer is unavailable. The internal
method accesses the UART directly and installs its interrupt handler through
the DOS extender. CI exercises both paths through DOSBox's TCP-backed COM1;
the FOSSIL integration tests use X00 1.50. X00 retains its last DCD state when
DOSBox closes the null-modem TCP peer, so the FOSSIL run verifies carrier while
connected and the direct-UART run verifies the carrier-loss transition. After
the FOSSIL door records that [`od_exit()`](../reference/api/od_exit.md)
returned, the test harness terminates the emulator rather than depending on
DOSBox's command shell to exit with X00 still resident.

## Older build systems

The GNU, Windows make, and DOS makefiles remain for established projects and
older compilers. New projects should normally use CMake, but using the modern
build does not change the public OpenDoors calling interface.
