# Changelog

OpenDoors release versions use dotted `major.minor.patch` notation. See the
[versioning guide](docs/guides/versioning.md) for its relationship to the
traditional OpenDoors notation.

## Unreleased

- Batch display output on raw and Telnet sockets until control returns to
  the door, including when OpenDoors invokes a callback. Flush prompts
  before waiting for input and stream files one line or partial line at a
  time. Display writes time out after one second without progress. OpenDoors
  disables Nagle's algorithm during TCP sessions and restores the inherited
  setting on normal close. Unix now leaves inherited sockets nonblocking
  on return to the BBS, matching Windows.

- Read DOORDROP.INI 1.0 from an explicit path or `DOORDROP_INI`. Doors can
  use the existing caller, terminal and session fields and obtain the exact
  `USER_KEY` through `od_get_user_id()`.

## 6.4.0 - In preparation

Traditional OpenDoors version 6.40.

### Compatibility

- Rebuild with the enlarged `tODInputEvent` structure. Use `GETIN_UNICODE`
  to read Unicode code points. In UTF-8 BBSDEV.DRP sessions, ordinary
  reads now return CP437 and skip unmappable characters. `GETIN_RAW`
  still returns bytes. `GETIN_UTF8` preserves bytes and key translation.
  Test `btFlags & OD_INPUT_MALFORMED` to distinguish malformed input from a
  literal U+FFFD.
- Recompile callbacks with `ODCALLBACK`. Built-in component and personality
  functions use the C calling convention on 32-bit Windows. Unix and Windows
  headers handle caller packing and reject incompatible enum sizes.
- `user_screenwidth` is now a word and `od_current_statusline` is a byte.
  `user_account_credit` exposes the separate legacy EXITINFO session credit.
  `user_credit` and `caller_credit` still select `user_net_credit`.

- Bumped the shared library ABI to 6.4. MinGW now uses byte packing for
  `tODControl` on both Windows architectures. Rebuild doors against the
  matching SDK. See [Upgrading from 6.3](docs/guides/versioning.md#upgrading-from-63-to-64).
- Install `ODoors64.dll` for the appropriate Windows toolchain and runtime.
  Existing 6.3 applications can keep using their original DLL.

### Door development

- Added `EDIT_FLAG_CP437` for CP437 Latin letters and case conversion in
  formatted fields. Greek and drawing characters are allowed in printable
  positions. Use `EDIT_FLAG_UNRESTRICTED` to accept non-C0 bytes unchanged
  in editable positions, or `EFLAG_CP437` for high bytes in multiline text.
  C++, Go, Python and Rust expose the same choices. Existing modes keep
  their original character rules.

- Added standalone UTF-8 and CP437 string and code point conversions.
  Pass a replacement byte or zero to `od_utf8_to_cp437()` to replace or
  strip characters without a mapping.

- C++20, Go, Python and Rust now offer CP437 byte events alongside
  Unicode events and wire bytes. Raw reads can recover partial UTF-8 input
  after a timeout. Standalone encoders support replacement and omission.

- Added a native C and C++ source archive for downstream packages and a
  SHA-256 manifest covering the release archives.
- Added the Rust workspace with a bundled static library, an installed SDK
  option and Hello, Vote, Ski and binary echo examples. The initial crate
  versions are `opendoors-sys 6.4.0` and `opendoors 6.4.0`.
- Added Python bindings with a native extension, type information and
  examples including SQLite trivia. The [Python reference](docs/reference/python/index.md)
  covers startup options, editable caller and system profiles, callbacks,
  terminal I/O, operators, file reservations and child processes.
- Added Go bindings with bundled and installed library modes and C++20
  headers for the desktop SDK.
  The bindings use version `6.4.0`. Go shares the native release tag and
  uses the import path `github.com/RealDeuce/OpenDoors/v6/go/opendoors`.
  Rust and Python have separate registry uploads.
- Added pkg-config metadata and Windows console targets. Reorganized
  headers, sources and example data while preserving the C examples.
  Vote supports portable shared files and Ski builds without xpdev.
- Added a cooperative Windows console frontend and a one-row personality.
  The native console uses Unicode on NT-based Windows and leaves the
  console code pages unchanged. The Windows 9x fallback requests CP437
  and continues if Windows rejects the request.
  The optional graphical operator display supports indexed bitmap frames,
  mouse input and pointer visibility. Doors can query whether local output
  uses a terminal.

### Sessions and transport

- Added `BBSDEV.DRP` support, stable caller identifiers, eight-bit data
  accessors, session timing, deadline-based input and cooperative file
  reservations for multi-node doors.
- Fixed shutdown under reservation contention, port cleanup and the last
  activity log entry. Preserved NUL bytes in raw input and handled Telnet
  carriage returns immediately.
- Added `od_set_telnet_binary_fallback()` and `od_get_telnet_binary()` on
  Windows and Unix-like systems to configure inherited Telnet BINARY
  directions and inspect the effective settings and their source.
- Added `od_enable_unsolicited_output()` to defer time warnings and operator
  chat and shell requests during a transfer. Session limits remain in force.
- Added `od_reset_inactivity()` so a door can restart the caller's inactivity
  interval before restoring inactivity checks after a long operation.
- Added `od_send()` for resumable remote output with a per-call timeout and
  an input byte count. Existing display APIs and DLL ordinals are unchanged.
- On Windows, OpenDoors now sets inherited sockets to nonblocking mode so
  a full send buffer cannot stall `od_send()`. The socket remains nonblocking
  when control returns to the BBS.
- Fixed unlimited `BBSDEV.DRP` sessions appearing expired to doors. OpenDoors
  keeps `user_timelimit` at 32,767 minutes until a shorter limit is applied.

### DOS

- Added an Open Watcom 32-bit flat-model DOS platform with separate register-
  and stack-convention libraries.
- Added DOS/32A- and DOS/4GW-tested runtime, ABI, personality, and FOSSIL
  coverage, including DPMI-buffered block calls with byte-call fallback.
- Added a DOS32 release SDK containing both libraries and native DOS/32A LX
  register-convention examples with the extender embedded.

### Verification

- Added public acceptance tests, stricter unit coverage checks and expanded
  the C API reference. Desktop acceptance tests now check control block
  sizes and field offsets against the 6.4 ABI.

## 6.3.0 - 2026-08-08

Traditional OpenDoors version: 6.30.

- Added maintained CMake builds for shared and static libraries on current
  Windows, macOS, and Unix-like systems.
- Added installable CMake package targets and a two-header public SDK.
- Added dynamically sized virtual screens and size-aware screen save and
  restore functions without changing existing screen interfaces.
- Added modern Markdown reference documentation and GitHub Pages publishing.
- Restored and tested 16-bit DOS builds with Open Watcom and Turbo C 2.01.
- Restored the documented DOS personality SDK and its standard personalities.
- Added warning-clean compatibility paths for modern, Watcom, Turbo C,
  Borland, and Microsoft compiler families.
