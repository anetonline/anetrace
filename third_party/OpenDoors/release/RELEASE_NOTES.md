# OpenDoors 6.4.0

OpenDoors 6.40 adds a DOS32 SDK, new transport and multi-node APIs, and
language bindings for door authors.

## Upgrading from 6.3

**Rebuild doors and plugins with the 6.4 headers and libraries.** MinGW
now uses the same byte packing as MSVC for `tODControl`. Mixing a 6.3
MinGW application with the new layout can read or write the wrong fields.
Use `ODoors64.dll` for both x86 and x64, selecting the build that matches
the application's architecture and runtime. The digits identify the ABI.
Keep the 6.3 runtime for existing doors.

Unix and macOS shared libraries now use ABI 6.4. Select the new SDK with
`find_package(OpenDoors 6.4 CONFIG REQUIRED COMPONENTS Shared)` or the
corresponding static component. Clear old SDK paths before rebuilding.
The public C version macro is `OD_VERSION 0x640`.

## Highlights

- Use the Windows console frontend or build the optional graphical local
  display from source. The display supports indexed bitmap output and
  pointer events. Enable it with `-DOPENDOORS_BUILD_LOCAL_DISPLAY=ON`.
- Read `BBSDEV.DRP` caller records, coordinate nodes using filesystem
  reservations and use the portable Vote and Ski examples.
- Use deadline-based input and resumable sends. Doors can inspect Telnet
  BINARY state and pause unsolicited output while transferring data.
  On Unix and Windows, inherited sockets stay nonblocking on return to the BBS.
- The source tree includes Rust, Python and Go bindings. For C++20 use
  the desktop SDK's `opendoors.hpp`. Native C and DOS builds remain
  independent of these language toolchains. The bindings use version
  6.4.0. Go shares the native release tag and uses the import path
  `github.com/RealDeuce/OpenDoors/v6/go/opendoors`. Rust and Python
  have separate registry uploads. See the source guides for build
  instructions and supported targets.

## Native source

Use `OpenDoors-<version>-src.tar.gz` for C and C++ packaging. It includes
the native build files, DOS support, C++20 headers, examples, tests and
third-party sources. The archive extracts into `OpenDoors-<version>/`.
The release includes an attested `SHA256SUMS` file for all 13 archives.
GitHub's automatic source downloads contain the full repository.

## SDKs

- MSVC x86 and x64 SDKs contain the shared DLL, import library, `/MD` static
  library, and `/MT` static library.
- MinGW SDKs are supplied for MINGW32/i686, MINGW64/x86_64, and
  UCRT64/x86_64. They are separate from and not link-compatible with MSVC
  libraries.
- One Open Watcom x86 SDK covers Windows 95 and NT 4.0. It includes the
  static C library, compiled Windows resources, a linker response file and
  a GUI example. Console and lifecycle tests run under both Wine profiles.
- macOS SDKs are supplied separately for x86_64 targeting macOS 10.13 and
  arm64 targeting macOS 11.0.
- DOS large-model SDKs are supplied for Open Watcom and Turbo C 2.01. The
  Turbo C compiler is not redistributed.
- The Open Watcom 32-bit DOS SDK contains `-3r` and `-3s` flat-model libraries
  plus native DOS/32A LX `-3r` examples with the extender embedded. The
  libraries are tested with both the DOS/4GW and DOS/32A linker systems. This
  product uses DOS/32 Advanced DOS Extender technology.
- Reference documentation and example/personality source are supplied in one
  platform-neutral offline bundle.

The public C headers are `OpenDoor.h` and the DOS personality header `ODStat.h`.
Installed CMake consumers may request `OpenDoors::Shared`,
`OpenDoors::Static`, or the MSVC-only `OpenDoors::StaticMT` target.
