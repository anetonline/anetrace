# C++ implementation plan

**Goal.** A door author can build Hello, Vote, Ski and Binary in C++20
against an installed OpenDoors SDK. The binding owns the session, converts
text and time values, and reports errors in C++ terms. A new application
can do all four jobs without touching [`od_control`](../reference/control/index.md)
or managing native buffers.

**Status.** All eight milestones are complete locally and unpublished.
On FreeBSD amd64, Clang 21, GCC 14 and Clang with ASan and UBSan each
passed 74 C++ cases, seven shared example scenarios and the legacy
consumer in each of the static and shared builds. GCC 12 passed targeted
checks without standard formatting. MinGW-w64 x64 cross-linked both
builds. Native Windows, Linux, macOS and remote CI runs are outstanding.
Start with [Writing a C++ door](../guides/cpp.md).
Existing C++ programs can keep using the [C API](../guides/programming-tutorial.md).
See `cpp/VERIFICATION.md` for commands, red tests, compiler versions and
platform gaps.

| Milestone | Local evidence |
| --- | --- |
| 1. Installed headers | The C-only build installs the tree. The relocated archive passes multi-file C++20 and unchanged legacy consumer tests. |
| 2. Session ownership | Competing opens, thread handoff, fatal and returning errors, scope exit and dual failures are exercised in isolated processes. |
| 3. Startup and caller | Fixtures cover launcher precedence, BBSDEV deadlines, legacy rewrites, unchanged read-only records and owned snapshots. |
| 4. Text and screens | Cell checks and socket transcripts verify CP437, UTF-8, literal and formatted output, coordinates and restoration. |
| 5. Input and timing | Key, scan code, CR LF, fragmented Unicode, timeout, idle and loaded frame tests pass. |
| 6. Transport and services | Tests force partial sends and mode changes and check guard restoration, notifications, cancellation and reservation reuse. |
| 7. Examples | Hello, Vote, Ski and Binary pass the shared BBS fixtures. C Vote and Rust Ski interoperability were also exercised locally. |
| 8. Delivery | The offline verifier builds the guide example and checks installed headers, symbols and runtime selection. See `.github/workflows/cpp.yml` and `cpp/RELEASING.md` for CI and release checks. |

**Deliverable.** Ship a header-only binding with the hosted SDK. Use the
C++20 standard library and the existing native library. Keep the C API,
ABI, examples, legacy C++ consumers and DOS builds intact. Stop at a
locally verified, unpublished implementation with CI definitions and a
release checklist. Leave pushes, tags, publication, changes to `VERSION`
and the native release for a separate decision.

## What a door author writes

```cpp
#include <opendoors.hpp>
#include <exception>
#include <iostream>

int main(int argc, char** argv)
{
    try {
        auto door = opendoors::door::builder()
            .program("Hello", "1.0")
            .parse_args(argc, argv)
            .open();

        door.print("Hello world! This is a very simple OpenDoors program.\n\r");
        door.print("Press any key to return to the BBS!\n\r");
        door.read_key();
        door.finish();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
```

Run `hello --local --silent` in a terminal or let the BBS launch it.
Pass `opendoors::door&` to other application functions. Explicit
`finish()` reports errors while returning control to the BBS. If the
application returns early or throws, the destructor attempts the same
cleanup without throwing. Only `hangup()` requests a disconnect.

For a game, wait until the next frame using a monotonic clock. Keep the
same deadline after each key so continuous input cannot starve animation.

```cpp
using namespace std::chrono_literals;
using clock_type = std::chrono::steady_clock;
auto next = clock_type::now() + 100ms;
while (playing) {
    auto now = clock_type::now();
    if (now >= next) {
        advance_frame(door);
        next += 100ms;
    } else if (auto event = door.read_event_for(next - now)) {
        handle_input(*event);
    }
}
```

## SDK and source layout

Use the SDK from the same revision. Earlier 6.3 installations can lack
the new headers or required transport functions. A static console consumer
should need only this project file and its own source.

```cmake
cmake_minimum_required(VERSION 3.20)
project(Hello LANGUAGES CXX)
set(variant Static)
if(WIN32)
    set(variant StaticConsole)
endif()
find_package(OpenDoors 6.4 CONFIG REQUIRED COMPONENTS ${variant})
add_executable(hello hello.cpp)
target_compile_features(hello PRIVATE cxx_std_20)
target_link_libraries(hello PRIVATE OpenDoors::${variant})
```

Use `Shared` or `SharedConsole` for dynamic linking. Test the matching MSVC
`StaticMTConsole` variant when built. Follow the existing
[linking guide](../guides/building.md) for runtime and loader requirements.
Keep the language requirement on C++ consumers. An ordinary C-only SDK
build must still work without a C++ compiler.

| Location | Responsibility |
| --- | --- |
| `include/opendoors.hpp` | Public entry point in namespace `opendoors` |
| `include/opendoors/` | Public value types, builder, session and scoped operations |
| `include/opendoors/detail/` | Inline V6 adapter, codecs, checked conversions and callback state |
| `cpp/CMakeLists.txt`, `cpp/tests/` | Standalone C++20 project, unit tests and installed SDK consumers |
| `cpp/examples/` | Hello, Vote, Ski and Binary using only the public binding |
| `cpp/tools/`, `cpp/VERIFICATION.md` | Offline verification command, test evidence and remaining platform gaps |
| `cpp/README.md`, `docs/guides/cpp.md`, `cpp/RELEASING.md` | Quick start, application guide and SDK release checks |

Keep C types, packed fields, platform macros and version selection out of
public C++ signatures. Use the existing C header for native declarations.
All public C++ names live in `opendoors`. The implementation uses
`opendoors::detail`. Including the umbrella header also makes the original
C declarations and compatibility macros visible. Avoid importing an
entire namespace into a public header.
Keep DOS personalities, port access, GUI hooks, arbitrary process spawning
and direct control-field manipulation available through that header.
Document which facilities remain C-only in a mapping against
`tests/acceptance/public-contract.json`, with a test owner for each wrapped
behavior. No additional binary, generator, package manager or language
runtime is required by the consumer.

Check [Rust transport behavior](../reference/rust/services.md) and the
[shared file formats](../guides/examples.md). Express ownership in C++ with local objects and scoped guards.
For instance, a named reservation can protect a short update with
ordinary block scope.

```cpp
using namespace std::chrono_literals;
{
    auto lock = door.reserve("VoteUsers", 2s);
    update_users();
    lock.release();
}
```

Use explicit `release()` when the application must report release errors.
A guard also attempts cleanup on early return or exception. The same
pattern applies to `door.suppress_unsolicited_output()` and `restore()`.
Keep all guards within the lifetime of their door.
Share fixtures and compare observable results with the
[Go](go-implementation-plan.md) and [Python](python-implementation-plan.md)
bindings. Keep the C++ build independent of them.

## Implementation sequence

Start each change with the smallest failing test. Record the command and
the expected reason it failed before implementing the behavior. Rerun
that test and affected regressions. Give each new function isolated tests
on applicable targets. Use real SDK calls in bounded child processes with
disposable working directories, trusted fixture records and captured
diagnostics. Keep all test doubles outside production headers and sources.

### 1. Install and consume the headers

Install the umbrella header and its complete include tree beside
[`OpenDoor.h`](../reference/api/index.md) through `src/CMakeLists.txt`.
Keep C++ tests and examples opt-in. Verify the native build with C++ disabled and exercise the
existing C and C++ package consumers unchanged.

Build an independent application from a relocated install prefix. Include
the umbrella header in multiple translation units, in both orders with
the C header and with common standard headers. Check include guards,
packing, Windows macros, callback calling conventions and the one
definition rule. Use inline definitions for shared header state.

**Acceptance.** Compile and link static and shared consumers without
source-tree include paths. Check C++20 library features on each toolchain.
Confirm no new exported native symbols or changes to DOS staging.

### 2. Own one session and report failures

The builder owns its strings. Validate and encode options before claiming
the process's only initialization attempt. Construct the final
non-copyable, non-movable `door` directly in `open()` using guaranteed
copy elision. Retain all storage that V6 can reference through shutdown.

| State | Allowed action |
| --- | --- |
| Unclaimed | Parse and validate repeatedly. Invalid options leave the claim available. |
| Starting | Atomically claim once across translation units. Reject competing opens. |
| Active | Allow serialized thread handoff. Include destruction and guard cleanup in the application lock. |
| Ended | Never restart. Reject further I/O and make repeated cleanup harmless. |

Use a single owning application module. An inline guard cannot guarantee
coordination across independently loaded plugins or other bindings.
Prohibit competing raw initialization, changes to lifecycle hooks and
concurrent native access. The application serializes complete C++ operations.
See the native [threading model](threading.md).

Set [`od_noexit`](../reference/control/customization.md#od_noexit)
before initialization and install a nonthrowing,
process-lifetime before-exit hook. Check for automatic shutdown around
each native call, including steps inside compound operations. A failed
native attempt consumes the claim. Clean up a live session if later setup
throws. Some fatal V6 startup paths terminate the process directly and
bypass destructors. Document that limit and test it in a child process.

Use `opendoors::error` derived from `std::runtime_error` with a scoped
error category, operation and optional native code. Distinguish validation,
ownership, encoding, unsupported capability, disconnect, session end and
native failure. Interpret each native return value by its contract.
Clear stale diagnostics where required and capture the relevant code
before another call. Never unwind through a C callback.

Make the destructor `noexcept`. Explicit shutdown reports errors from
[`od_exit()`](../reference/api/od_exit.md) even though the session has
ended. Provide a scoped `run` helper when callers need both an application
exception and a cleanup failure. Preserve both with `std::exception_ptr`.

**Acceptance.** Check type traits, cross-file and competing opens,
thread handoff and destruction, preflight retry, returning and fatal startup failures,
normal scope exit, unwinding, explicit hangup, automatic exit inside a
wait, failed final writes and exactly one shutdown.

### 3. Configure startup and snapshot caller data

Support explicit builder settings and the portable launcher options
`--local`, `--silent`, `--drop`, `--node`, `--time`, `--telnet-binary`
and help, including the short forms in the Rust guide. Let applications
handle help and exit status. Match option ordering, environment and
drop-file precedence. Check embedded NULs, encoded lengths, native paths
and integer ranges before touching global state.

Return owned user, system, connection and terminal values. Copy transient
strings and packed data by value. Preserve original caller-name bytes and
optional opaque identity separately from display text. Decode BBSDEV names
as UTF-8 and legacy fields according to their actual encoding. Expose live
time remaining and inactivity controls with checked `std::chrono` units.
Represent V6's saturated minute counter explicitly.

**Acceptance.** Exercise local and remote records, invalid arguments,
boundary lengths, snapshot use after shutdown, time adjustments and
which drop files change when the door returns.

### 4. Write text and draw screens

Accept borrowed UTF-8 `std::string_view` for synchronous `print` and
`println`. Copy any data retained past the call. Keep percent signs,
backticks and braces literal. Allow `door.println(std::format(...))`
where the standard library supplies `<format>`. Keep basic output usable
on C++20 libraries with incomplete formatting support.

Preserve LF, CR LF and lone CR across write boundaries. Append CR LF
to each `println` call. When the standard library provides checked
format strings, accept `door.println("Hello, {}!", user.name)` as well. Strict conversion
must reject unrepresentable text before displaying any of it. Offer
replacement mode. Verify CP437 screen cells and exactly one conversion
on UTF-8 connections. Separate encoded bytes, emulation, display files
and raw transport, including NUL and destination rules. Explain that
successful display calls cannot confirm remote delivery.

Use zero-based rows and columns, inclusive rectangles and checked native
conversions. Cover color, cursor, clear, box, scroll and opaque screen
save and restore operations. Check capabilities, dimensions and ownership
before restoring a screen.

**Acceptance.** Compare local cells and remote bytes for literal and
formatted text, malformed input, newline splits, rectangle edges and
plain terminals. Exercise saved screens across changed dimensions.

### 5. Read keys and service the cooperative kernel

Represent a key as `std::variant<char32_t, extended_key>` and an event as
a key plus local or remote origin. Keep ordinary control characters
distinct from extended keys. Offer blocking `read_key()` and `read_event()`,
`poll_event()` and timed `read_event_for(duration)`. Return
`std::optional<event>` for polling and timed waits. An empty result means
no event arrived. Report disconnects and failures separately.

Reject negative and unrepresentable waits. Zero polls. Round positive
fractions up to milliseconds without colliding with the indefinite
sentinel. Use one [native deadline](../reference/api/od_get_input_until.md)
across decoding and key translation. Document V6 escape-sequence delays
during polling. Preserve fragmented remote UTF-8 across timeouts and
local input. Clear queued input and decoder state together.

Include line editing, choice prompts, pending input, cooperative polling,
sleep and inactivity reset. Keep kernel progress synchronous.

**Acceptance.** Run Hello end to end. Test a NUL byte, control keys,
remote scan codes, interrupted UTF-8, deadline boundaries, idle shutdown,
and frame progress both with continuous input and without any input.

### 6. Transfer bytes and scope shared work

**Transport.** Use `std::span<std::byte>` for reads and
`std::span<const std::byte>` for writes. Define empty buffers, polling,
finite and indefinite waits. Read the first available bytes without
waiting to fill the span. Return progress in original bytes. A failed
write must carry the accepted count even after partial success. Resume
with `bytes.subspan(accepted)` before sending anything else. Keep spans
out of retained errors. Distinguish timeout, end of session, unavailable
streams and pending decoded input.

Scope unsolicited-output suppression over the entire exchange, including
retries. Restore the previous setting under nesting and exceptions.
Restoration can deliver deferred warnings or end the session. Provide a
checked exit path for reporting restoration errors alongside a primary
exception and a nonthrowing fallback during unwinding.

Configure inherited Telnet BINARY directions and expose effective mode
and whether a peer STATUS report supplied it. Test IAC escaping, NVT CR
handling and changes during reads. A raw operation still uses Telnet
framing. See the [binary protocol](../guides/examples.md#binary).

**Services.** Queue opted-in notifications in bounded, nonthrowing
callbacks and drain them between serialized operations. Report overflow and explain
who displays intercepted warnings. Include logging, paging and menus.
Use scoped named reservations for short shared-file operations. Service
the kernel while waiting, cancel outstanding requests on failure and
release on all exits. Close files before releasing a reservation and
keep prompts outside it.

**Acceptance.** Use socket pairs or loopback connections to force short
transfers, deadlines, disconnects and nested restoration. Verify callback
ordering, overflow, and competing child processes cancelling, releasing
and reacquiring the same C-compatible reservation names.

### 7. Exercise four standalone doors

Build each example as a consumer of the installed SDK. Reuse the
[example data contracts](../guides/examples.md). Use deterministic
inputs for application logic and scripted sessions for end-to-end checks.

| Example | Evidence |
| --- | --- |
| Hello | Greet a fixture caller, read a key and return to the BBS locally and remotely. Check the documented build from a clean directory. |
| Vote | Check filtered pages, configurable results and graphs. Interleave C and C++ nodes, reject duplicates and test simultaneous updates, truncated files and failed writes. |
| Ski | Script steering, collisions, scoring and menu navigation on ANSI and plain displays. Verify frame timing under input load and display local dates. |
| Binary | Exchange `ODBIN1` frames with a two-byte big-endian length and up to 4096 payload bytes. Exercise empty, maximum, oversized and partial frames, deadlines and changing Telnet mode. |

Keep Vote's 236-byte users, 664-byte questions, little-endian fields,
exact caller bytes, `VOTE.SYN`, `VoteUsers` and `VoteQuestions`. Document
recovery limits across two files. Keep C's ABI-dependent Ski scores
separate. Verify the `SKI2` format and locking before sharing score files
with Rust. Compare Binary against the same wire fixtures as Rust.

### 8. Verify and document delivery

Provide one offline command under `cpp/tools/` that stages a clean SDK,
relocates it, builds external consumers and runs the unit, session and
example suites in static and shared modes. Check runtime loader paths so
an older installed library cannot satisfy the test accidentally. Exercise
the shipped headers from a staged archive. Use only installed tools and
local inputs.

Start with FreeBSD and Clang. Add independent CI coverage for Linux with
GCC and Clang, macOS with Apple Clang, and Windows console builds with
MSVC and MinGW. Record compiler and standard library versions, target,
architecture, linkage and results. Distinguish compilation, cross-linking
and native execution. Include warnings and sanitizers where supported.
Keep C++20 out of C and DOS build prerequisites.

Follow the repository's unit selector and targeted platform rules for
native changes. Run the inventory and strict unit checks. Retain existing
coverage gates. Build the online and offline manuals in strict mode.

Write a guide covering the first door, supported compilers, launch
options, encodings, ownership, errors, timing, raw transfers, native
startup limits and troubleshooting. Document static and shared SDK
distribution, relinking and how to verify the installed headers before
a release. Record red and green commands and platform gaps in
`cpp/VERIFICATION.md`. Update the status here as milestones land.

## V7 migration and completion

Keep the [V7 draft](v7-api-design.md) behind the same application-facing
contract. When real headers and a library exist, select one backend at
compile time. Recheck returning initialization and shutdown, snapshot
lifetimes, Unicode input, coordinates, transport counts, notifications
and reservation semantics. Run the same public examples and behavior
tests before switching defaults. Report unsupported operations explicitly.

The local implementation is complete when all eight milestones have
recorded evidence, both installed linkage modes pass on applicable local
toolchains, all four examples run, the existing native consumers still
work, and the guide, CI workflow and release checklist are ready for
review. List unexecuted platforms separately. Remote CI evidence,
publication and a V7 implementation are outside this local goal.
