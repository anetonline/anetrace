# OpenDoors 6.4.0 pre-release checks

Local checks on 2026-12-21 used the FreeBSD amd64 development tree,
including the Go and C++ work in progress. Repeat the applicable checks
on the final commit. The [release checklist](../RELEASING.md) covers
the separate hosted rehearsal, public tags and package publication.

## Windows acceptance on 2026-12-23

On `257dd77`, [MinGW32 Shared](https://github.com/RealDeuce/OpenDoors/actions/runs/51408825014/job/158847837770)
and [Static](https://github.com/RealDeuce/OpenDoors/actions/runs/51408825014/job/158847837959)
failed to find the Python interpreter required by the installed consumer.
The [MinGW32 smoke job](https://github.com/RealDeuce/OpenDoors/actions/runs/51408804120/job/158847172815)
passed with zero tests in the main build. Its two package consumers ran.
The workflows now pass the runner's Python path to CMake, enable testing
explicitly and fail on an empty CTest selection.

Local checks used i686 MinGW GCC 15.2.0 on FreeBSD to build separate
shared-only and static-only SDKs. Each installed SDK was tested with
`tests/acceptance` and `-DOPENDOORS_ACCEPTANCE_EXTENDED=ON`. Both builds
used `-DBUILD_TESTING=ON` and an explicit `-DPython3_EXECUTABLE` path
containing a space. Wine passed 47/47 shared and 49/49 static tests.
A missing interpreter failed configuration and `ctest --no-tests=error`
rejected an empty test directory.

The [Windows display job](https://github.com/RealDeuce/OpenDoors/actions/runs/51408825014/job/158847836958)
failed at the first `wait_for_pointer(TRUE)`. Its log did not record the
cursor handle or flags. To reproduce that assertion locally, use a
disposable copy of the test and call `ShowCursor(FALSE)` once on the
window thread before the first client check. A thread-specific
`WH_CALLWNDPROC` hook on a synchronous `WM_NULL` can do this without
changing the library. Run the display-enabled x64 MinGW build under Wine.

```sh
tools/wine-ctest --display :164 --wine /usr/local/bin/wine64.bin \
  --prefix "$prefix" --artifacts "$artifacts" --test-dir "$build" \
  -R '^acceptance\.local_bitmap(_remote)?$' --no-tests=error --output-on-failure
```

At a display count of -1, Wine returned a valid cursor handle with flags
zero. The old check failed. Checking the selected handle passed, and
deliberately leaving the cursor selected on the first hide request
failed at `wait_for_pointer(FALSE)` even with flags zero. Returning
`CLR_INVALID` on the first pixel read reproduced a separate intermittent
failure at `text_pixel != CLR_INVALID`. The bounded retry passed with both
conditions forced. Without fault injection, all three Windows display
cases passed the JUnit report check and both bitmap cases passed ten
consecutive runs each.

On `c257706` hosted [MinGW32 smoke](https://github.com/RealDeuce/OpenDoors/actions/runs/51415565285/job/158870565122)
ran 43 tests. The [shared](https://github.com/RealDeuce/OpenDoors/actions/runs/51415579214/job/158870727795)
and [static](https://github.com/RealDeuce/OpenDoors/actions/runs/51415579214/job/158870727848)
installed consumers passed 47/47 and 49/49 tests respectively.
The [display job](https://github.com/RealDeuce/OpenDoors/actions/runs/51415579214/job/158870727440)
passed the initial cursor check, then `GetCursorInfo` returned error 87
after the first hide request. The log does not establish why.

To exercise that failure path, use the Wine command above with a
disposable test copy that returns `FALSE` with `ERROR_INVALID_PARAMETER`
from the global query when the cursor handle is null. The first
`wait_for_pointer(FALSE)` failed as in CI. Querying `GetCursor` on the
window thread instead passed ten consecutive local runs and a run with
the display count at -1. Deliberately leaving the cursor selected failed
the hide check. Preventing the thread from responding also failed the
test, so a missing observation cannot count as a hidden cursor.

## Windows chat shutdown on 2026-12-23

On `6cc4bc3` the [MSVC x86 Shared job](https://github.com/RealDeuce/OpenDoors/actions/runs/51398342196/job/158811626231)
reported a segfault in `acceptance.windows_chat`. Its CTest logs had no
stack trace. The following evidence comes from MinGW shared builds under
Wine on FreeBSD.

To reproduce, use a disposable copy of `tests/acceptance/windows_chat_test.c`.
In `BeforeChat`, save the frame thread ID before confirming the close.
After sending `IDYES`, wait for `IsWindow(frame)` to become false within
the existing five-second deadline. Post `WM_NULL` to the saved thread
with `PostThreadMessage` and, if posted, allow 50 ms for delivery before
returning to the door.

Both original DLLs faulted reading the accelerator handle through a null
window data pointer. With MinGW RelWithDebInfo and Wine DLL load tracing,
the x86 fault at DLL offset `0x2fc94` read `0x20`, and the x64 fault at
`0x2e7c6` read `0x40`. Both mapped to `ODFrameTranslateAccelerator` at
`src/ODFrame.c:1654` in that revision. A native Windows dump would be
needed to confirm the same fault site in the hosted run.

The isolated regression command was

```sh
tools/unit-xvfb --display :164 run --platform windows \
  --windows-architecture x64 --cc x86_64-w64-mingw32-gcc \
  --wine /usr/local/bin/wine64.bin --function ODFrameMessageLoop --coverage
```

Before the fix, the loop fetched another message after dispatch destroyed
the frame and tried to translate a message when a sent close destroyed
the frame during `GetMessage`. Both cases and normal dispatch passed on
x86 and x64 after checking that the frame was still active before and
after the wait. On each architecture, both the original chat test and
the queued-message reproduction passed ten consecutive runs.

## Binding version alignment on 2026-12-23

FreeBSD amd64, local working tree. The binding packages now share the
native `6.4.0` version. The independent tag rehearsal in the
[Go record](../go/VERIFICATION.md) predates this change.

| Command | Before alignment | After alignment |
| --- | --- | --- |
| `python3 tools/test_version.py` | The checker accepted stale safe Rust and Python manifests and the unsuffixed Go module. | All three mismatches and raw crate drift are rejected. |
| `python3 go/tools/test_versions.py -v` | Go rejected the exact RC because the module path lacked `/v6`. | Go 1.26.12 and 1.27.5 resolve both shared tags and select the final version for latest. |
| `python3 go/tools/test_build.py Build.test_candidate_packages` | Package discovery returned unsuffixed import paths. | Only the expected `/v6` module and package appear. |

A disposable Git repository with the working tree and both 6.4 tags
on the same commit passed a Go 1.26.12 consumer rehearsal. The application
upgraded from the exact RC to the final tag, passed `go mod verify` and
ran Hello from both the module cache and a vendored build. With only
the historical tags and the RC present, direct `@latest` tried the old
stable 6.3 tag and failed. Use the exact RC until the final tag exists.

The native version checker accepted both `v6.4.0-rc1` and `v6.4.0`.
`python3 rust/tools/test_package.py` and
`python3 rust/tools/test_consumer.py Consumer.test_archives` passed with
both 6.4.0 crates. The full Go verifier (`--rust --cross-windows`)
passed nine build checks, including MinGW cross-links, and 24 example
tests per linkage mode. Windows execution remains separate.

The staged Python wheel and source archive both reported `opendoors`
version `6.4.0`. The wheel and its rebuild from the archive each passed
89 tests on FreeBSD. These tests use local inputs and do not establish
registry availability.

## Failures observed before the changes

| Check | Initial result | After the change |
| --- | --- | --- |
| `python3 tools/check_version.py --tag v6.4.0` | Rejected the tag against 6.3.0 | Accepted the final and `-rc1` forms and rejected mismatched versions |
| `ctest --test-dir build/release-guide/native -R '^acceptance.public_surface$' --output-on-failure` after rebuilding the test | The old header failed the 6.4 ABI assertion | Passed in a fresh 6.4 build and with both installed library variants |
| `python3 rust/tools/test_sdk.py Discovery.test_abi_change` with `OPENDOORS_PREFIX` set | Accepted 6.3 headers and metadata with transport symbols | Rejected 6.3 and 6.5 and accepted a 6.4.15 fixture |
| `python3 go/tools/test_build.py Build.test_sdk_rejections` with the installed SDK on the pkg-config path | Accepted the 6.3 fixture | Rejected the old ABI |
| `python3 go/tools/test_versions.py Versions.test_release_routing` | The native workflow matched every `v*` tag | Only `v6.*` tags enter native release validation, with branch dispatch preserved |

A local fault-injection test (`python3 build/pre64/version_drift.py`)
substituted a stale 6.3.0 release heading, raw crate version and generated
Unix and Windows version constants one at a time. The original checker
accepted all four. The updated checker rejected each. To reproduce without
the local test harness, make each substitution separately in a disposable
checkout and run `python3 tools/check_version.py`.

## Local results

- **Native** — A warnings-as-errors Release build passed all 66 CTest
  cases. Both installed variants passed the external package consumer,
  all 28 installed acceptance tests and builds of the six companion C
  examples. CMake rejected the previous 6.3.0 SDK. CMake and GNU make
  emitted the `libODoors.so.6.4` SONAME.
- **ABI** — Compared all three Windows definition files with `v6.3.0`.
  Every previous export entry and ordinal was present. Both MinGW
  architectures produced `ODoors64.dll`. The public surface test passed
  under Wine with static linkage and again with the installed DLL. It
  checks the 6.4 control block size and selected offsets independently of
  regenerated bindings.
- **Initialization** — The working-tree selector included `ODInitPartTwo`,
  which uses the DLL name and status text. Its isolated tests passed on
  FreeBSD with coverage, MinGW x86 and x64 under Wine, Open Watcom DOS16
  and DOS32 (both calling conventions), and Turbo C 2.01 under DOSBox.
- **Rust 1.100.1** — `python3 rust/tools/verify.py --bindings all --extended`
  passed, including 594 ABI comparisons per linkage mode, example and
  contention tests, offline package and local Git consumers and relocated
  executables. The bundled C compilation emitted existing compiler warnings.
- **Python 3.12.16** — Both packaging tests passed. A locally built offline
  wheel installed without dependencies in an isolated environment passed
  38 tests including cross-language Vote.
- **Go 1.26.12** — Contract and resource checks, eight external build
  tests including MinGW cross-links, vet, package tests and 14 example
  tests per linkage mode passed.
- **C++20** — `CMAKE_GENERATOR=Ninja python3 cpp/tools/verify.py`
  passed the legacy consumer and 29 C++ checks per linkage mode using
  a relocated desktop SDK.
- **Repository** — The API reference and 702-item public contract checks,
  inventory, strict ownership (579/579), both strict documentation builds,
  and offline font check passed. Workflow YAML and changed shell blocks
  were checked locally.

## Outstanding evidence

No hosted workflow or release rehearsal was run for these changes.
Wine results cover the local MinGW builds. Native Windows, Linux and
macOS results, the full cross-platform unit matrix, archive attestations
and live registry installation remain unverified for this candidate.
