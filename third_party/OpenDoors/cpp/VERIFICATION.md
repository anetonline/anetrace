# C++ verification record

## Local environment and commands

FreeBSD 15.2-RELEASE amd64, C++20, CMake 3.31.12, Ninja 1.13.2 and Python
3.12.16. The native project builds in C with testing disabled and an
unusable C++ compiler setting. The verifier enables the native examples
to exercise the C Vote door.
The first tests ran against 6.3.0. The workspace version moved to 6.4.0
during development. A fresh 6.4.0 SDK was built for both linkage modes
and the CMake consumer uses the matching 6.4 component.

From the repository root the offline check is

```sh
CMAKE_GENERATOR=Ninja python3 cpp/tools/verify.py
```

Use an installed CMake generator. The command builds the C SDK, archives
and relocates it, checks installed headers and native symbols, and runs
the existing package consumer and independent C++ tests. The shared
consumer compares the loaded module with the SDK library. On FreeBSD,
passing the old 6.3 library path to the 6.4 shared consumer correctly
returned status 2.

For a targeted rebuild let `T` name a disposable working directory.
Configure a native build and the C++ project separately.

```sh
cmake -S . -B "$T/native" -G Ninja -DBUILD_TESTING=OFF \
    -DOPENDOORS_BUILD_EXAMPLES=ON -DCMAKE_INSTALL_PREFIX="$T/stage"
cmake --build "$T/native" -j4
cmake --install "$T/native"
mv "$T/stage" "$T/sdk"
cmake -S cpp -B "$T/Static" -G Ninja -DCMAKE_PREFIX_PATH="$T/sdk" \
    -DOPENDOORS_VARIANT=Static
```

After header edits repeat `cmake --build "$T/native"` and
`cmake --install "$T/native" --prefix "$T/sdk"` before rebuilding the
consumer. Use a new build directory for a different SDK version or linkage.

## Test-first record

Each CMake target below was built before its implementation. The command was
`cmake --build "$T/Static" --target TARGET` with the indicated target
names. After the change the same target was rebuilt and executed. The
full test command is `ctest --test-dir "$T/Static" --output-on-failure`.

| Target | Initial failure | Passing checks |
| --- | --- | --- |
| `consumer` | Neither translation unit could find `opendoors.hpp` in the installed SDK. | Both include orders, repeated inclusion, packing, C linkage, key type, typed diagnostics and standard library use. |
| `codec` | Missing encoding types and conversion helpers. | All 256 CP437 bytes, malformed UTF-8, replacement, bounded fields, embedded NULs and path validation. |
| `lifecycle native_failure` | No `door` type or `cleanup_error`. | One owner across translation units and competing threads, serialized thread handoff and destruction, window cleanup on callback failure and after shutdown, preflight retry, unwind, explicit and automatic shutdown, fatal and returning startup errors, stale diagnostics and dual exceptions. |
| `caller` | Builder lacked `parse_args` and snapshot operations. | Launcher precedence, program and path limits, local defaults, inactivity policy, time saturation, owned snapshots and persistence. DOOR.SYS restored the startup deduction. DOOR32.SYS and BBSDEV.DRP stayed identical. Failed rewrites were reported with and without a second exception. |
| `native_failure` | Missing Telnet fallback and connection state. | Inherited direction before initialization, lost carrier and native failure with stale diagnostics cleared. |
| `display` | No screen operations, color type or literal printing. A second red run rejected format arguments. | CP437 and UTF-8 socket bytes, literal text, checked formatting, controls split between calls, emulation, file selection, screen cells, box and scroll limits, cursor and snapshot restoration. |
| `input` | Missing checked time conversion, decoder and event methods. | Polling, idle expiry, automatic shutdown in a wait, lost carrier, key source, UTF-8 fragmentation, local interruptions, controls, scan codes, absolute deadlines and line editing. |
| `transport` | No output guard, byte operations or Telnet query. | Nested scopes, restoration during unwinding and dual exceptions, NUL and timeout, UTF-8 transition, all four BINARY fallback directions and STATUS changes. A 4096-byte IAC block forced a partial write. Retrying the remaining span delivered exactly 8192 escaped bytes. |
| `native_failure` | Missing raw write and send exception. | Preserved a two-byte accepted prefix on error and on shutdown during the call. |
| `services native_failure` | Missing reservation, log settings and notifications. | Competing remote processes, cancellation, release, C registry interoperability, logging, menu, paging, ordered bounded notifications, deferred warnings and exactly one shutdown after failed log initialization. |

The example commands below initially failed because each executable was
missing. After implementation both commands passed. CTest also exercises
local Hello, help and Binary frames of zero and maximum size, rejection of
oversized frames, a stalled header and a Telnet mode change.

```sh
python3 cpp/tests/examples.py "$T/Static/hello" remote
python3 cpp/tests/examples.py "$T/Static/binary" split
```

`python3 cpp/tools/check_contract.py` initially found no C++ disposition
table. The original table covered all 702 native entries, including 41
direct calls and 34 control fields. It names the test executable for each
wrapped behavior and retains the native contract's evidence for C-only
entries.

The first real lifecycle run exposed a test error. After terminal shutdown
`od_control_get()` returns null. The corrected test checks null and inspects
the diagnostic through the exported control object, as documented. It
does not dereference a post-shutdown return value.

### Examples and subsequent regressions

These are the additional red commands. The compiler commands failed
before the named headers or helpers existed. Each command passed after
implementation. The executable tests also run through CTest unless
identified as a shared fixture.

| Red command | Failure and passing evidence |
| --- | --- |
| `cmake --build "$T/Static" --target codec` | The installed API lacked `to_utf8` and `from_utf8`. Counted file text now round-trips and invalid text is checked. |
| `c++ -std=c++20 -I"$T/sdk/include" -fsyntax-only cpp/tests/records.cpp` | Missing `vote_records.hpp`. The records executable checks offsets, lengths, flags, overflow, little-endian fields and bounded choices. |
| `python3 cpp/tests/vote.py "$T/Static/vote" contention` | Missing Vote executable. Four concurrent sessions, including two for one identity, recorded three votes. Reload and duplicate rejection passed. |
| `c++ -std=c++20 -I"$T/sdk/include" -fsyntax-only cpp/tests/slalom.cpp` | Missing `slalom.hpp`. The executable now runs 2700 deterministic frames, checks both collisions, rank ties, limits and invalid score records. |
| `python3 cpp/tests/examples.py "$T/Static/ski" ansi` | Missing Ski executable. Steering, scoring, collision, quit and reload passed. Additional cases cover plain text, sustained input and truncated scores. |
| `python3 rust/tools/test_examples.py --bin "$T/Static" Examples.test_vote` | The shared fixture timed out waiting for “Question saved” while the new door printed “Question added”. The aligned confirmation now passes the shared fixture. |
| `ctest --test-dir "$T/Static" -R '^input.lines$' --output-on-failure` | The second line was empty after a CR LF pair. Text reads now coalesce a matching LF even across a timeout. Raw input preserves it. All ten input tests passed after reinstalling and rebuilding `input`. |
| `ctest --test-dir "$T/Static" -R '^display\.local_encoding$' --output-on-failure --no-tests=error` | With `LC_ALL=C.UTF-8`, local startup reported CP437 and printed `82 C4` for é─. The test checks the terminal charset and output bytes for locale precedence, codeset spellings, fallback and explicit overrides. |

For the interoperation checks use the native example from the same build.
The final command below was a separate local check using an already built
Rust example. The offline verifier requires no Rust, Go or Python binding.

```sh
python3 cpp/tests/vote.py "$T/Static/vote" interop "$T/native/bin/ex_vote"
python3 rust/tools/test_examples.py --bin "$T/Static" --extended --c-vote "$T/native/bin/ex_vote" \
    Examples.test_hello Examples.test_binary Examples.test_c_screens Examples.test_local_dates \
    Examples.test_ski Examples.test_vote Examples.test_vote_menu Examples.test_vote_pages \
    Examples.test_vote_errors Examples.test_extended_contention Examples.test_c_vote
python3 cpp/tests/scores.py "$T/Static/services" "$T/Static/ski" "$PWD/rust/target/debug/examples/ski"
```

C Vote and C++ Vote took turns reading and writing the same records.
The seven shared Python scenarios passed, including eight concurrent
voters, failed replacement, rollback and the original ODBIN1 bytes.
The C++ suite also checks CP437 answer addition and a preserved recovery
file. C++ and Rust Ski saved and reloaded both callers in the same
directory. A third process held `SkiScores` while both doors tried to
save. After the full runs, the lock test was tightened to check the file
under lock after 300 ms, independently of any buffered terminal output.
It passed three consecutive Clang static runs, the mixed C++/Rust run,
and a GCC 12 shared run.

Two test environment issues surfaced on GCC. The default FreeBSD loader
found the GCC 12 runtime first and reported missing GLIBCXX_3.4.32.
The GCC 14 command below embeds the corresponding runtime path. A shared
Telnet test also assumed a socket write must succeed within one
millisecond. Its isolated send test now checks that one nanosecond rounds
up to exactly one millisecond at the native call. The live test allows
two seconds for delivery and still forces a partial write with a zero
timeout, then checks every escaped byte. No transport behavior or
coverage gate was relaxed.

## Results and gaps

### Intermediate runs

The initial offline command passed from a staged 6.4.0 archive on FreeBSD
15.2. Each linkage mode passed 61 C++ CTest cases and the existing
mixed C/C++ package consumer.
These include isolated tests with ordinary native declarations and test
definitions in a standalone executable. Real sessions use bounded child
processes and disposable records. The Unix symbol check found all 89
expected exports. No DOS source or staging changes were required.

The initial `python3 unit/tools/selector.py --working-tree` selected no
native functions for the new headers. A subsequent run also saw the
concurrent native header changes. Representative Unix tests run with
`python3 unit/tools/run.py --function NAME --build "$T/unit-NAME"`
passed for `od_control_get` (2 tests), `od_init` (26) and `od_exit` (10).
The following checks passed with 579 of 579 functions owned.

```sh
PYTHONDONTWRITEBYTECODE=1 python3 unit/tools/inventory.py --check
PYTHONDONTWRITEBYTECODE=1 python3 unit/tools/check.py
```

The static C++ consumers also passed all 61 tests with
`-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -g`.
The C library was uninstrumented. A subsequent static run passed the
21 display, input and transport tests after adding compile-time key and
palette comparisons. The selector again reported no affected native owners
for the binding changes alone.

The working-tree selector later identified a concurrent change to
`ODInitPartTwo`. Its 18 Unix cases passed with
`python3 unit/tools/run.py --function ODInitPartTwo --build "$T/unit-ODInitPartTwo"`.
The installed caller test checks the corresponding cap with a BBSDEV
deadline and unchanged record. The binding changes no C function or
native test ownership.

The full runs below included the concurrent native deadline fix. A
separate static build of the C++ patch alone on 49c0b04 passed seven
of eight tests with `ctest --test-dir BUILD -R '^caller\.|^consumer$'
--output-on-failure`. Only `caller.deadline` failed because the old
native startup code replaced the two-minute cap with the BBSDEV
deadline. Rebuilding with just the working-tree `src/ODInEx1.c` change
made all eight pass. The native fix is a separate dependency.

### Final rehearsal

```sh
CMAKE_GENERATOR=Ninja python3 cpp/tools/verify.py
CMAKE_GENERATOR=Ninja CXX=g++14 CC=gcc14 LDFLAGS=-Wl,-rpath,/usr/local/lib/gcc14 python3 cpp/tools/verify.py
CMAKE_GENERATOR=Ninja python3 cpp/tools/verify.py --sanitize
```

Each run builds the guide's exact source and CMake snippet in a clean
directory and runs it with a remote caller. It extracts a temporary SDK
archive into a different path containing a space. CTest runs the original
mixed C/C++ consumer and the new standalone suite for each linkage. The
seven shared example scenarios run separately for each variant.

| Target and toolchain | Static | Shared |
| --- | --- | --- |
| FreeBSD amd64, Clang 21.1.8, libc++ 210108 | 74/74 CTest, 7/7 shared fixtures, legacy passed | 74/74 CTest, 7/7 shared fixtures, legacy passed |
| FreeBSD amd64, GCC 14.2.0, libstdc++ 20240801 | 74/74 CTest, 7/7 shared fixtures, legacy passed | 74/74 CTest, 7/7 shared fixtures, legacy passed |
| FreeBSD amd64, Clang 21.1.8 with ASan and UBSan on C++ targets | 74/74 CTest, 7/7 shared fixtures, legacy passed | 74/74 CTest, 7/7 shared fixtures, legacy passed |
| FreeBSD amd64, GCC 12.5.0, libstdc++ 20250711 without standard formatting | 10/10 targeted cases | 10/10 targeted cases |
| Windows x64, MinGW-w64 GCC 15.2.0, libstdc++ 20250808 | 15 executables cross-linked | 15 executables cross-linked |

All three complete runs used Release builds with warnings enabled on the
C++ consumers. The instrumented run used the installed native library
without sanitizer instrumentation. The fallback formatting check used
`CXX=g++12` with each installed variant and
`ctest --test-dir BUILD -R '^consumer$|^hello\.|^display\.' --output-on-failure`.
The native checks found all 89 expected Unix symbols. FreeBSD
`nm -D --defined-only` listed those exports plus `_init` and `_fini`,
with no C++ entry points. The only native build change for the binding
installs headers.

The Windows cross-build used Ninja, `-DCMAKE_SYSTEM_NAME=Windows`,
`x86_64-w64-mingw32-gcc`, `x86_64-w64-mingw32-windres` and
`x86_64-w64-mingw32-g++`. After a C-only install, each separate `cpp`
build pointed `OpenDoors_DIR` at the installed CMake directory.
`x86_64-w64-mingw32-objdump -p` showed the OpenDoors DLL import in
shared Hello only. No Windows executable was run.

The following repository checks passed, including the strict checker
with 579 of 579 native owners. The offline manual contained no Google
Fonts URLs. The CI workflow parsed as YAML.

```sh
PYTHONDONTWRITEBYTECODE=1 python3 unit/tools/inventory.py --check
PYTHONDONTWRITEBYTECODE=1 python3 unit/tools/check.py
python3 tools/check_version.py
python3 tools/check_public_contract.py
python3 cpp/tools/check_contract.py
mkdocs build --strict --site-dir "$T/online"
mkdocs build --strict -f mkdocs-release.yml --site-dir "$T/offline"
git diff --check
```

The separate `python3 tools/check_api_docs.py` passed during development.
A subsequent working-tree run flagged two unlinked references
(`OD_KEY_*` and `PEROP_*`) in a concurrent edit of
`docs/development/v7-api-design.md`. An isolated copy of the current
manual including all C++ edits passed with only that draft taken from
HEAD (49c0b04). The C++ changes leave the concurrent draft untouched.

Linux, macOS, native Windows execution, MSVC static CRT, hosted CI and
release archive testing remain unverified. The workflow is defined in
[cpp.yml](../.github/workflows/cpp.yml). No remote jobs or publications
were initiated.

## Extended hosted binding

The initial command `c++ -std=c++20 -Iinclude -fsyntax-only cpp/tests/capabilities.cpp`
failed on the missing color, repetition, cell and window APIs. The installed
SDK build `cmake --build "$T/Static" --target capabilities native_failure`
also failed before the typed paging flags, startup and exit records, and
command-tail parser were added. The BBSDEV fixture caught a prompt stored as
UTF-8 in the CP437 display field. Local checks also caught the inactivity
default overwriting a configured warning and a one-past-end menu stack index.
The `capabilities.extended` and `capabilities.startup` fixtures exposed
page and clock defaults replacing requested values and callbacks retaining
captures after shutdown. The lifetime check releases the application's own
copy of the callable before checking the binding's copy.

Run `ctest --test-dir "$T/Static" -R 'capabilities|native_failure|caller.bbsdev|services.contention' --output-on-failure`
after reinstalling and rebuilding. The remote fixture drives both editors
and a retained popup. The isolated native adapter exercises bitmap frames,
input, pointer errors, cleanup and callback exceptions. Windows console
builds select the personality system, with local SDK tests on static builds.

The contract checker requires binding owners for every public function,
control field and console helper. It checks direct dependencies separately
from equivalent counted-output operations. Field ownership is grouped by
adapter and the tests exercise representative values and boundaries.

On FreeBSD 15.2 amd64 with Clang 21, `CMAKE_GENERATOR=Ninja python3 cpp/tools/verify.py --sanitize`
passed 79 CTest cases, seven launcher fixtures and the legacy consumer
for each of Static and Shared. Clang 21 and GCC 14 also compiled reads
and permitted assignments for all 235 Unix field tags. The strict MkDocs
build and native inventory and ownership checks passed. This run used the
headless bitmap fallback and a deterministic test adapter for successful
frames. It did not exercise Windows, a graphical display or a physical modem.

### Restoring the C examples

With the installed SDK and C Vote configured in `$T/cpp`, the first
run of the following command failed all four tests. Hello sent a shorter
greeting, Slalom started in column 20 instead of 17, and Ski and Vote
never displayed the expected menus.

```sh
ctest --test-dir "$T/cpp" -R '^(hello.remote|slalom|ski.plain|vote.append)$' -j4 --output-on-failure
```

The same command passed after restoration. A separate run of
`ctest --test-dir "$T/cpp" -R '^vote.last_answer$' --output-on-failure`
initially reported a file write failure when another voter took the last
answer slot. It now checks the capacity message, the winning answer and
rollback of the other caller's vote flag.

On FreeBSD amd64, Clang 21 passed all 81 static CTest cases and GCC 14
passed the 15 affected shared cases. The C and C++ plain and ANSI screens
matched for Hello, the Grand Slalom menu, Vote question entry and the
split-vote results table. The mixed Rust and C++ Ski test verified
concurrent saves and reloads of dated `SKI2` records. The three restored
examples and the two record and course test executables cross-linked
with MinGW-w64 for Windows x64. Windows execution remains unverified.
