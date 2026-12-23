# Go implementation plan

**Goal.** A door author can build Hello, Vote, Ski and a binary echo door
with the Go toolchain, cgo and a native C compiler. A default build compiles
the OpenDoors console library from this checkout. The same program can use
an installed shared library with `-tags opendoors_system`. Keep application
code and public behavior tests usable with a future [V7 backend](v7-api-design.md).

**Status.** All eight milestones have a local implementation and verification
record. See [Writing a Go door](../guides/go.md) to get started.
`go/VERIFICATION.md` lists red and green results, toolchains and platform
gaps. `go/RELEASING.md` records the offline version rehearsal.

**Expanded scope.** The [extended API](../reference/go/capabilities.md)
adds capabilities excluded from the initial eight milestones, including
operator personalities, typed control records, editors, child processes
and local bitmap display. The initial scope below is historical.
`go/contract.tsv` and its checker track the current implementation.

**Stopping point.** Deliver a locally verified, unpublished implementation
and a release checklist. Leave the native 6.4.0 release until the planned
bindings are ready. Version changes, pushes, tags, publication, public proxy
requests and package indexing are separate release decisions.

## What a door author writes

```go
package main

import (
    "flag"
    "log"

    "github.com/RealDeuce/OpenDoors/v6/go/opendoors"
)

func main() {
    cfg := opendoors.Config{Program: "Hello", Version: "1.0"}
    cfg.RegisterFlags(flag.CommandLine)
    flag.Parse()
    if err := cfg.Run(hello); err != nil {
        log.Fatal(err)
    }
}

func hello(d *opendoors.Door) error {
    user, err := d.User()
    if err != nil {
        return err
    }
    if err := d.Printf("Hello, %s!\n", user.Name); err != nil {
        return err
    }
    if err := d.Println("Press any key to return to the BBS."); err != nil {
        return err
    }
    _, err = d.ReadKey()
    return err
}
```

From the repository root, with standard input attached, the two paths are

```sh
go run ./go/examples/hello --local --silent
go run -tags opendoors_system ./go/examples/hello --local --silent
```

An application can skip flag registration and set `Local` and `Silent`
directly. Registering flags on a caller-supplied `flag.FlagSet` lets the
door own parsing, help, its own options and the process exit status.

## Repository and compatibility boundaries

| Location | Responsibility |
| --- | --- |
| `go.mod`, `sources.go` at repository root | Module `github.com/RealDeuce/OpenDoors/v6` and bundled source dependencies |
| `go/opendoors/` | Public package, Go value types, session ownership, codecs and portable tests |
| `go/opendoors/internal/native/` | Private cgo interface, C bridge, build selection, callbacks, ABI checks and V6 details |
| `go/examples/{hello,vote,ski,binary}/` | Standalone consumers of the public API |
| `go/tools/` and Go CI workflow | Source checks, SDK builds, subprocess fixtures, external consumers and offline verification |
| `go/README.md`, `go/VERIFICATION.md`, `go/RELEASING.md` | Usage, reproducible test evidence and future release procedure |

Start with the Go standard library. Keep all cgo and unsafe operations
private. Use a concrete `*Door` and a statically selected backend. Keep
native types, global state and version switches out of application code.
Review the [Rust implementation plan](rust-implementation-plan.md) and
[Rust API reference](../reference/rust/index.md) for shared behavior and fixtures. Go
applications must work independently of Cargo and the Rust workspace.

Preserve the C API, ABI, examples, DOS toolchains and release packaging.
Keep Go optional for every existing build. Leave legacy personalities,
direct port access, bitmap pointers, raw native callbacks, GUI entry
points and arbitrary process spawning outside the initial Go contract.
Record the disposition and test owner of native features against
`tests/acceptance/public-contract.json` and review changes alongside
`rust/contract.tsv`. There is no public raw Go binding.

## Implementation sequence

Use test-driven development for each behavior. Run the smallest failing
test before implementing it, record the command and intended failure,
then rerun it and the affected regressions. Isolate Go logic in unit
tests. Exercise real native state in child processes with disposable
working directories, bounded waits and captured diagnostics. Never use
live caller files. Follow the repository rules for native changes and
coverage. Keep test fixtures out of production code.

### 1. Build both linkage modes from the outset

**Bundled by default.** Keep `src/` and `include/` as the single source of
native code. The root module makes both available in the module archive.
In the private cgo package, use one small C file per translation unit to
preserve independent compilation. For example, the wrapper for `ODCore.c`
contains only

```c
//go:build !opendoors_system

#include "../../../../src/ODCore.c"
```

Check the wrapper list against `src/CMakeLists.txt`, including platform
selection. Use the static console settings in `rust/opendoors-sys/bundled.rs`
as a cross-check. Supply the appropriate include directories, integer and
formatting defines, Darwin settings, Windows static define and platform
libraries. Select Windows-only sources on Windows. Verify how to include
the resources from `ODRes.rc` for each Windows architecture before claiming
bundled Windows support. Keep any resource preparation on the maintainer
side and test the resulting module with ordinary `go build`.

**Incremental builds.** [cgo](https://pkg.go.dev/cmd/cgo) tracks files in
the package directory. Includes outside it can otherwise leave stale
objects. Give the root package a bundled-only dependency on those inputs
and import it for side effects from the bundled cgo configuration.

```go
//go:build !opendoors_system

package sources

import "embed"

//go:embed src/*.c src/*.h include/*.h
var files embed.FS
```

Keep the variable unexported and unused at runtime. Verify that the linker
drops its contents and that the module archive and `go mod vendor` retain
all required inputs. Check the dependency patterns against the actual
build, including resources where applicable. In a disposable checkout
warm the cache, change a public header, a private header and a C source
separately, and require plain `go build` to observe each edit. Treat the
observed cache and linker behavior as a regression test on supported Go
versions. Avoid source copies in Git, build-time downloads, symlinks,
and consumer-side generation.

**Installed shared library.** Constrain bundled flags, the source import
and every native wrapper to `!opendoors_system`. Keep a common bridge
that includes `<OpenDoor.h>` from the selected SDK. In `system.go` use

```go
//go:build opendoors_system

package native

// #cgo pkg-config: opendoors-shared
import "C"
```

Use `PKG_CONFIG_PATH` for a private installation and target-specific
pkg-config search paths for cross builds. Document a Windows alternative
with explicit include and import-library flags if provided. It must
exclude the pkg-config directive. Keep
[`OD_WIN32_STATIC`](../reference/constants/general.md#od_win32_static)
out of DLL builds. Check the actual loader dependency and runtime library. Unix
uses the 6.4 ABI line, for example `libODoors.so.6.4` on FreeBSD.
MinGW links `libODoorW.dll.a` and loads `ODoors64.dll`. Test 32-bit
calling conventions and 64-bit imports separately.

Check header version, target, packed layout, field access and required
transport symbols. Older SDKs can share the version number while missing
functions. Exercise a fresh build with missing metadata, a stale SDK and
a mismatched target. Report failures clearly. Verify that the shared
binary depends on the shared library even when a static archive is
installed. Changing an external SDK can leave cached objects in place.
Use an isolated build cache in verification and document `go build -a`
after an SDK replacement.

**Exit check.** Build an external consumer from a local replacement,
an offline module archive and a vendored tree. Run a native call with
no SDK installed in bundled mode, then with a matching shared SDK.
Inspect selected C files, symbols and loader dependencies. Prove the
shared build compiles only the bridge and the default build ignores
installed SDKs. Keep this consumer as the first end-to-end test and
expand it into Hello as the API lands.

### 2. Own the session and report failures

- Make `Config.Run(func(*Door) error) error` the normal lifetime boundary.
  Validate before claiming the process-wide initialization attempt.
  Once claimed, never reset it, including after native failure, return or
  panic. Copies of a door must share the same validity state.
- Serialize native entry across goroutines, including blocking waits.
  Allow the runtime to schedule the session on different OS threads.
  Handle Unix hangups in Go. Reject callback reentry and expired handles.
- Defer returning cleanup on success, errors and panic. Preserve a panic
  during unwinding and join simultaneous application and cleanup failures
  with `errors.Join`. Support explicit `Hangup` and prevent double shutdown.
  Observe native exit during cooperative calls before making another call.
  Document V6 fatal startup paths that can terminate the process directly.
- Use sentinel errors with `errors.Is` for initialization, ended sessions,
  disconnection, timeout, unsupported features, ANSI and remote access.
  Provide `*OpError` with operation, native code, cause and `Unwrap` for
  `errors.As`. Translate results per operation.
- Keep retained strings, callback state and packed field access in the
  bridge with explicit ownership and release points. Never retain a Go
  pointer to movable Go data in native state. Test cgo pointer checks.

**Exit check.** Cover invalid configuration followed by a valid attempt,
competing claims, a second run, use after return, panic, hangup, automatic
shutdown, fatal startup and simultaneous failures in isolated processes.

### 3. Configure and inspect the caller

Use a zero-value `Config` with `Validate` and `RegisterFlags`. Support
program name and version, local and silent mode, drop path, node, time
limit, inactivity policy, encoding and replacement policy, Telnet
fallback, notifications, log file and registry. Distinguish defaults
from explicitly disabled settings. Match the portable Rust launcher
options and test precedence with BBSDEV, environment and drop records.
Validate NULs, encoded field lengths, path conventions, units and ranges
before touching native state.

Return owned `User`, `System` and `Terminal` snapshots plus `Connection`.
Use UTF-8 Go strings, a comparable opaque optional `UserID` and a copy
of original name bytes for legacy data. Keep live remaining time separate,
including V6's saturated counter. Use `time.Duration` with checked
conversion to minutes or seconds for time, inactivity and live setters.
Document which legacy files can be rewritten on exit.

**Exit check.** Test local and remote launch records, flag composition,
invalid and boundary values, snapshot lifetime, caller name encoding,
time adjustments and persistence against fixtures shared with Rust.

### 4. Display text and manage the screen

Implement `Print`, `Println` and `Printf` with Go formatting. Treat
percent signs and backticks in the resulting text literally. Define
newline handling for LF, CRLF and lone CR, including split writes.
Preserve control effects and distinguish display acceptance from remote
delivery. Test CP437 cells, UTF-8 transport, strict conversion before
output, replacement mode and double conversion.

Provide a text `io.Writer` adapter for `fmt` and templates. Specify
how it buffers split UTF-8, reports incomplete input at flush, counts
accepted input bytes and handles short writes. Keep `WriteEncoded`,
`WriteEmulated`, `SendFile` and raw writes distinct. Test NUL handling,
supported destinations and unsupported combinations independently.

Use zero-based row and column, inclusive rectangle edges, checked V6
conversion, color and attribute operations, cursor queries, clearing,
boxes and scrolling. Make saved screens opaque and bound to the original
session and dimensions. Check capabilities before drawing.

**Exit check.** Compare terminal bytes and local screen cells, including
template output, invalid input, split sequences, rectangle boundaries,
save and restore, and a plain terminal.

### 5. Read input and service the cooperative kernel

Represent a key with a code and a `rune`. An `Event` also records local
or remote origin. Provide `ReadKey`, `ReadEvent`, `PollEvent`,
`ReadEventTimeout`, `ReadLine`, `Answer`, `KeyPending` and `ClearInput`.
Keep ordinary control characters distinct from extended keys.

`ReadEventTimeout(time.Duration) (Event, bool, error)` returns false
and a nil error on expiry. Zero polls. Reject invalid durations, round
positive fractions up to native resolution and use one absolute deadline
across decoding and translation. Preserve partial UTF-8 across local
events and timeouts. Document V6 escape-sequence polling delays.

Expose `Poll`, cooperative `Sleep` and inactivity reset. Use synchronous
calls for progress. Ski should wait until its next frame, recalculate
the remaining budget after input and advance frames even under continuous
input. Keep kernel processing cooperative.

**Exit check.** Run Hello end to end. Exercise local keys, remote scan
codes, fragmented input, idle expiry, disconnection, clearing type-ahead
and frame progress with and without input.

### 6. Transfer bytes and coordinate shared work

**Binary transport.** Provide `ReadRaw` and `WriteRaw` with a byte slice,
a duration and `(n, error)` results. Specify zero, finite and indefinite
waits explicitly. Count original bytes accepted before framing. After
partial progress resume with exactly `p[n:]`. Distinguish timeout, NUL,
disconnect and unavailable remote streams. Guard transitions from
partially decoded input. Provide a raw `io.Reader` and `io.Writer`
adapter with deadlines and exercise `io.ReadFull` and `encoding/binary`.

Support `WithUnsolicitedOutputDisabled` across a complete exchange,
including retries. Restore the prior state under nesting, errors and panic.
Test deferred warnings and shutdown during restoration. Preserve both
operation and cleanup errors. Configure inherited Telnet BINARY directions
and inspect effective mode and STATUS provenance. Test IAC, NVT CR handling
and mode changes without assuming transparent transport.

**Notifications and services.** Queue opted-in notifications in native
callbacks. Drain them from the owner after native calls. Preserve ordering,
bound the queue and report overflow. Test time warnings, chat transitions,
carrier loss and exit without running arbitrary Go application code in a
native callback. Document responsibility for displaying intercepted
warnings. Include logging, operator paging and menu handling.

**Reservations.** Scope named reservations to short callbacks using a
shared registry. Service the kernel while waiting, release or cancel
on every exit path and surface cleanup errors. Close and flush files
before release. Keep prompts outside reservations.

**Exit check.** Use real socket pairs or loopback fixtures, partial sends,
malformed data, nested suppression and competing child processes. Verify
timeout, cancellation, reacquisition and interoperability with C names.

### 7. Exercise the public API in four example doors

| Example | Acceptance evidence |
| --- | --- |
| Hello | Greet a fixture caller, await input and return to the BBS in local and remote sessions. |
| Vote | Add a question, vote, reject a duplicate and reload results. Interleave C, Rust and Go nodes on the same records and check simultaneous updates. |
| Ski | Script steering, frame timing, collisions, scoring, quit and reload with ANSI and plain displays. |
| Binary | Exchange bounded length-prefixed frames with the Rust example's `ODBIN1` protocol. Check timeouts, partial progress and Telnet changes. |

For Vote preserve 236-byte users, 664-byte questions, little-endian fields,
exact name bytes, `VOTE.SYN`, `VoteUsers` and `VoteQuestions`. Test
truncation, failed writes and recovery limits. For Ski keep C's
ABI-dependent scores separate. Prefer the documented [Rust score
format](../guides/examples.md#ski) if sharing scores and locks is
verified. Use deterministic inputs for game logic. Keep every original
C and Rust target and fixture intact.

### 8. Verify, document and rehearse distribution

Provide one local verification command under `go/tools/`. Use installed
tools and offline inputs. Build a disposable shared SDK, set loader paths
for child processes and exercise both modes with clean and warm caches.
Include formatting, vet, package tests, race detection where supported,
cgo checks, example runs and an external consumer. The basic checks from
the repository root should include

```sh
go vet ./...
go test ./...
go vet -tags opendoors_system ./...
go test -tags opendoors_system ./...
```

Start on FreeBSD. Add CI coverage for Linux, macOS and Windows console
builds including MinGW x86 and x64. Record Go and C versions, architectures,
minimum verified Go release, linkage and runtime results. Separate
cross-link evidence from execution. Keep the Go workflow independent
of existing C, DOS and Rust prerequisites. Run the repository inventory
and strict unit checker and keep CI results distinct from local results.

Write Go package documentation, a getting-started guide, build and
troubleshooting instructions, redistribution and relinking notes, and
a maintainer checklist. Include sample output, errors, caller ownership,
native exit limitations, loader paths and cross-compilation requirements.

#### Offline release rehearsal and 6.4.0

Use `github.com/RealDeuce/OpenDoors/v6/go/opendoors` to share the
native [6.4.0 release](../guides/versioning.md#upgrading-from-63-to-64)
tag. The root module uses the `/v6` suffix under
[Go's major version rules](https://go.dev/ref/mod#major-version-suffixes).

1. Use disposable fixtures and a local file proxy to exercise module
   archives, exact versions, `@latest` and vendoring from an unrelated
   application. Check the pre-module `v6.3.0` tags on the unsuffixed
   path and the shared `v6.4.0-rc1` and `v6.4.0` tags on `/v6`.
2. Check the shared `v6.*` trigger and manual dispatch guard in
   `.github/workflows/release.yml`. Preserve native version validation
   and strict coverage.
3. Record the chosen policy, remaining blockers and a future release
   checklist. Leave [public distribution](https://go.dev/doc/modules/publishing)
   and indexing to a separately authorized release. Do not publish a
   tag, upload an archive, request public indexing or contact a public
   Go proxy during the rehearsal.

## V7 migration contract

Keep the portable suite and examples independent of the native backend.
Only introduce `opendoors_v7` once real headers and a library exist.
Select exactly one backend independently of `opendoors_system`. Run the
same consumers in all available combinations before changing defaults.

| Go contract | V6 implementation | Check against the V7 draft |
| --- | --- | --- |
| One attempt, explicit startup and cleanup | Serialize calls and detect automatic exit | Configuration setters, initialization status and returning shutdown. Retain serialization. |
| Owned snapshots and live values | Copy packed fields and transient strings | Copy accessor results. Distinguish local updates from BBS persistence. |
| Unicode and timed input | CP437 conversion, incremental UTF-8 and key decoding | UTF-8 text, Unicode events, source and timeout semantics |
| Terminal operations | Convert to one-based native coordinates | Pass zero-based positions directly and review the pending color model. |
| Raw streams and notifications | Track partial progress, framing, deferred work and pending input | Verify destination masks, byte counts, input ordering, suppression and Telnet support individually. |
| Errors and disconnects | Interpret native results and lifecycle hooks | Map status codes and permit state saving before explicit shutdown. |
| Session bootstrap | Local, drop records and inherited transport | Keep IPC and legacy bootstrap transparent to application logic. |

Return an explicit unsupported error for missing capabilities. Review any
observable differences before migration. A pure Go IPC implementation is
a separate future project.

## Evidence and completion

| Milestone | Evidence available for review |
| --- | --- |
| 1. Linkage | External applications, fresh SDKs, package discovery, module archive, vendoring, cache changes and MinGW imports |
| 2. Session | Isolated claims, lifecycle and native exit fixtures including errors and panic |
| 3. Caller | Flag and codec tests, live time, local and remote records and write-back |
| 4. Display | Real loopback bytes, writer and template tests, screen cells and snapshots |
| 5. Input | Decoder tests, deadlines, idle expiry, Hello and frame progress |
| 6. Transport and services | Partial writes, Telnet STATUS, scoped output, notifications and competing reservations |
| 7. Examples | Hello, Vote, Ski and Binary in both modes with C and Rust interoperability |
| 8. Distribution | Offline Git and file proxy resolution, CI configuration, contract checks, guides and release checklist |

FreeBSD amd64 passed the local rehearsal on Go 1.26.12 and additional
package and archive checks on Go 1.27.5. The shared tag
fixture selects `v6.4.0` as latest on the `/v6` path.

MinGW x86 and x64 cross-builds verified DLL imports and bundled resources.
Windows execution, hosted Linux and macOS results and race detection
remain outstanding. Keep the implementation unpublished. The native
6.4.0 tag also publishes the Go module. V7 is a separate task.
