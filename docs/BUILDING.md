# Building ANetRACE

ANetRACE is C99 with CMake. OpenDoors is vendored in `third_party/OpenDoors`
(a copy of https://github.com/RealDeuce/OpenDoors, commit `2325949`,
December 2026) and built as part of the project. The copy carries one fix,
`patches/opendoors-telnet-cr.patch`, so Enter works with one press over a
telnet socket; apply it with `git apply` if you swap in a fresh OpenDoors.

## Everything at once (from Linux)

    util/build_all.sh
    util/make_release.sh 2.1.2

`build_all.sh` builds the four release targets below (skipping any whose
compiler isn't installed); `make_release.sh` strips and packages them, with
the docs, into `releases/anetrace_v2.1.2/`, plus a source archive.

Compilers used: `gcc`, `aarch64-linux-gnu-gcc`, `x86_64-w64-mingw32-gcc`,
`i686-w64-mingw32-gcc` (Debian/Ubuntu packages `gcc`,
`gcc-aarch64-linux-gnu`, `gcc-mingw-w64`).

## One target at a time

| Target | Commands |
|---|---|
| Native (development) | `cmake -S . -B build && cmake --build build` |
| Linux x86-64, static | `cmake -S . -B build-static -DCMAKE_EXE_LINKER_FLAGS=-static && cmake --build build-static` |
| Raspberry Pi / ARM64, static | `cmake -S . -B build-pi -DCMAKE_TOOLCHAIN_FILE=cmake/aarch64-toolchain.cmake -DCMAKE_EXE_LINKER_FLAGS=-static && cmake --build build-pi` |
| Windows 64-bit | `cmake -S . -B build-win -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-toolchain.cmake && cmake --build build-win` |
| Windows 32-bit | `cmake -S . -B build-win32 -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-i686-toolchain.cmake && cmake --build build-win32` |

The static Linux builds print a linker warning about `getpwuid` from inside
OpenDoors. It is harmless: OpenDoors only uses it to look up the local user
name in local mode.

## Things that matter

- **Windows must link `OpenDoors::StaticConsole`** (CMakeLists.txt does this).
  With plain `OpenDoors::Static` the program links but OpenDoors refuses to
  start in a console.
- **CP437 glyphs are written as `\xNN` escapes**, never typed as Unicode, so
  the binary sends single CP437 bytes. Every source file is plain ASCII.
- **Input is read with `GETIN_RAW`** and arrow-key escape sequences are
  decoded in `src/term.c`. OpenDoors' own translation mode copies every byte
  that arrives within 250 ms of an ESC into a 10-byte static buffer without a
  bounds check (`ODGetIn.c`, `szCurrentSequence`), which an ESC followed by a
  burst of keys overflows. ANetRACE never uses that path.
- All screen output goes through one function (`scr_flush` in `src/term.c`),
  which never sends a bare line feed and never writes the bottom-right cell.

## Test build

    cmake -S . -B build-test -DANR_TESTING=ON && cmake --build build-test

A test build reads `ANR_AUTOPILOT=1` from the environment: the car drives,
fires and boosts itself, so a test harness can run whole races. Release
builds ignore it.

## Source layout

| File | What |
|---|---|
| `src/main.c` | OpenDoors set-up, title screen and every menu: race picker, garage, perks, leaders, awards, daily challenge, results |
| `src/race.c` | the race: road projection, sky, rivals and traffic, physics, weapons, pickups, HUD, ghosts |
| `src/gfx.c` | 80x42 half-block pixel buffer, sprites, the 5x7 font |
| `src/track.c` | the eight tracks: themes, layouts, scenery placement |
| `src/profile.c` | players, levels and perks, cars, awards, daily challenge, leaderboards, ANSI bulletin, ghosts, 1.x import |
| `src/ibbs.c` | InterBBS: score outbox, cached boards, `--enroll` / `--sync` (curl on Linux, WinHTTP on Windows), HMAC signing |
| `src/sha256.h` | SHA-256 / HMAC-SHA-256 (from PUMPKO) |
| `src/term.c` | screen buffer, changed-cells-only output, keyboard input, timing |
