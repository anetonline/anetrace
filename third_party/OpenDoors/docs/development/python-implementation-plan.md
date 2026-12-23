# Python implementation plan

**Goal.** A door author installs one wheel, writes a short Python script
and runs the same file locally and under a BBS. On supported wheel targets
the sysop needs CPython and the package. The wheel carries the native
console library. Use a SQLite trivia game to demonstrate why someone
would choose Python, alongside the existing cross-language examples.

**Status.** All eight milestones have local implementations. Start with
[Writing a Python door](../guides/python.md). See the
[verification record](https://github.com/RealDeuce/OpenDoors/blob/master/python/VERIFICATION.md)
for FreeBSD evidence and pending CI targets. The steps below retain
the design and acceptance criteria. Publication is pending.

**Deliverable.** A tested, unpublished package, source distribution,
wheels, a guide for door authors, verification records and a release
checklist. Keep publication, tags, pushes, changes to native `VERSION`
and the planned 6.4.0 release separate.

## What a door author writes

Save this as `hello.py`. Run `python hello.py --local` in a terminal, or let
the BBS launch it with a drop file and the appropriate inherited transport.

```python
from opendoors import Door

with Door.from_args(name="Hello", version="1.0", errors="replace") as door:
    door.print("Hello world! This is a very simple OpenDoors program.\n\r")
    door.print("Press any key to return to the BBS!\n\r")
    door.read_key()
```

Use `Door(name="Hello", version="1.0", local=True)` when the application
handles arguments. Construction and import have no session side effects.
Entering the context starts OpenDoors. Leaving it returns to the BBS,
including when the body raises. Explicit `door.hangup()` requests a
disconnect. Run each invocation in a fresh process. Some fatal V6 startup
paths terminate that process before Python can run cleanup.

For a game loop, let the input wait service the door and use a monotonic
clock to schedule frames. This example shows the proposed event types.

```python
from datetime import timedelta
from time import monotonic

def play(door):
    tick = monotonic() + 0.1
    while True:
        wait = timedelta(seconds=max(0.0, tick - monotonic()))
        event = door.read_event(timeout=wait)
        if event is not None and event.key.char in ("q", "Q"):
            return
        if monotonic() >= tick:
            door.print(".")
            tick += 0.1
```

## Architecture and scope

Start with a typed Python package over a private PyO3 extension. Use
maturin to build it against the **safe** `opendoors` Rust crate from this
checkout. Reuse its V6 backend, session claim, codecs, input decoder,
transport accounting and notification queue. A future Rust backend can
then carry Python forward to [V7](v7-api-design.md). See the
[Rust API reference](../reference/rust/index.md) for the session contracts shared by both
bindings.

| Location | Responsibility |
| --- | --- |
| `python/pyproject.toml` | Distribution metadata, Python floor, maturin backend and private module name `opendoors._native` |
| `python/Cargo.toml`, `python/Cargo.lock`, `python/src/` | Independent, unpublished extension crate, locked dependencies, conversion and session access |
| `python/py/opendoors/` | Public context manager, CLI, enums, frozen data classes, exceptions, annotations, private extension stubs and `py.typed` |
| `python/tests/`, `python/examples/` | Public behavior tests, child processes, protocol fixtures and standalone scripts |
| `python/tools/`, Python CI | Offline verification, staging, wheel inspection, external installs and example runs |
| `python/README.md`, `VERIFICATION.md`, `RELEASING.md` under `python/` | Usage, platform evidence, known gaps and release checklist |

Keep Python dependencies out of the Rust workspace and its lockfile.
Use a path dependency on `../rust/opendoors` for checkout builds. Keep
the C API, ABI, DOS builds, C examples and existing release targets intact.
No public access to native pointers, packed fields, raw callbacks or
`opendoors-sys`. Defer GUI entry points, personalities, direct port I/O,
embedding in a long-lived server and simultaneous
sessions. Keep the Python runtime dependencies within the standard library.

### Which thread owns the session?

The [C contract](../guides/windows.md#threads-and-serialized-api-access)
permits handoff between threads. The application must serialize complete
calls, including waits, global access and the useful lifetime of returned
pointers. The [V7 draft](v7-api-design.md) also permits sequential calls
from different threads.

The current Rust `Door` is deliberately `!Send` and `!Sync`. Its compile-fail
tests protect those guarantees. For the Rust-backed Python implementation,
the thread entering the synchronous context owns it through shutdown.
[AsyncDoor](../reference/python/AsyncDoor.md) enters and runs that context
on a dedicated Rust worker for the asyncio event loop. Other threads
can use copied caller data and send work to the owner through ordinary
Python queues. A mutex around the current Rust value would still require
it to be transferable. Keep the Rust guarantees intact.

Prototype a private, thread-local Rust slot holding the actual `Door`.
Give Python an opaque token. Check the originating process, owner, token,
state and a nonblocking reentry guard on every operation, including close.
Use fallible borrowing. Make invalid access a Python exception before
entering OpenDoors. Neither Python reference counting nor the GIL enforces
this contract. Reject copying and pickling a live handle. A child after
`fork` must exec a fresh program before using OpenDoors.

Avoid placing the Rust owner directly in an
[unsendable Python class](https://pyo3.rs/main/class.html). Foreign-thread
access and garbage collection would be difficult to handle predictably.
Ensure that collecting a token on another thread cannot call native
shutdown. Make explicit close reliable and test abandoned sessions in
isolated processes, including interpreter and thread teardown. Avoid
calling into Python from a native destructor.

## Implementation sequence

For each behavior, run the smallest new test first, record its command and
expected failure, implement the behavior and rerun the test. Use isolated
tests for conversion and policy. Use fresh child processes with disposable
drop files, controlled environments, hard timeouts and captured diagnostics
for native sessions. Reuse fixtures from `rust/tools/test_examples.py` where
practical. Keep tests outside production sources and follow the repository
unit and coverage rules for native changes.

### 1. Prove the extension and packaging choices

1. Inventory installed tools and cached dependencies. Select compatible
   PyO3 and maturin versions and record the Rust and Python minima. Obtain
   explicit authorization before fetching any missing third-party software.
2. Build a minimal mixed Python/Rust package on FreeBSD. Exercise local
   startup, caller access, literal output, timed input, polling and finish
   through an installed wheel in a clean environment outside the checkout.
3. Test a competing owner, cross-thread use, attempted reentry, token
   collection on another thread, module reload and normal interpreter exit.
   Exercise a Python worker making progress during a blocking read.
4. Prototype one reservation and one suppressed binary exchange through
   the safe Rust API. Resolve the closure lifetimes in step 6 before
   promising Python context managers for those operations.
5. Compare with a small direct CPython extension if the Rust path fails
   a required check. Direct C can support serialized thread handoff but
   would need its own lifecycle, packed-field access, codec, callback and
   V7 work. Record any decision to switch and rerun the same tests.

**Exit check.** An installed Hello runs with no SDK on the loader path.
Record the extension's actual dependencies, supported interpreter, thread
behavior, interrupt latency and any Rust API gaps. Resolve these before
expanding the API.

### 2. Specify configuration, lifecycle and exceptions

`Door.from_args(argv=None, *, name, version, ...)` reads `sys.argv[1:]`
when omitted. An explicit sequence excludes the executable. Follow the
[portable options](../guides/rust.md#startup-and-caller-data), including
last-setting precedence, local mode, drop path, node, minutes, silent
mode and Telnet BINARY fallback. Use the Rust argument parser where
possible. Translate help to normal CLI help and bad options to usage with
exit status 2 before claiming a session. Keep `Door(...)` independent of
process arguments. Document a custom `argparse` example.

Accept path-like objects through the filesystem protocol. Preserve Unix
path bytes. Check V6 Windows ASCII paths, embedded NULs, 39-byte CP437
program fields, 59-byte drop paths, 79-byte log paths, node 1–65535 and
whole-minute caps through 1440 with zero disabling the cap. Reject
booleans as numeric settings. Exercise launcher precedence for
`BBSDEV_DRP`, explicit local mode, node and encoding overrides.

| State | Allowed behavior |
| --- | --- |
| Configured | Validate all options before native setup. Invalid arguments leave the process claim available. |
| Starting | Let the safe crate claim the single attempt. Once claimed, even failed initialization consumes it. |
| Active | Allow one owner operation at a time. Reject duplicate entry, reentry and foreign-thread calls. |
| Native shutdown observed | Stop native calls. Drain queued notifications while the Rust owner still exists. Preserve the reason only when known. |
| Closed | Consume the owner once via `close()` or `hangup()`. Context exit after explicit closure is harmless. Reject further I/O and reopening. |

Use built-in `TypeError`, `ValueError`, `UnicodeError` and `OSError` for
ordinary Python failures. Define `DoorError` subclasses for ownership,
initialization, session end, disconnect, expired time, missing capabilities
and native failures. Preserve operation and numeric code when supplied.
Handle unknown Rust enum variants explicitly. Never infer a disconnect
from a generic shutdown.

Propagate body exceptions with their tracebacks, including
`KeyboardInterrupt` and `SystemExit`. Raise cleanup errors on their own
when the body succeeds. When both fail, preserve both in a
`BaseExceptionGroup` in body-first order. If Python fails while wrapping
a successfully initialized session, close it before propagating the error.

**Exit check.** Test validation followed by success in one process,
competing claims, startup failure, body and cleanup errors together,
automatic shutdown during input, explicit hangup and attempts to restart.
Check a fatal V6 startup in a subprocess by exit status and diagnostics.

### 3. Expose owned values and live settings

| Public interface | Contract |
| --- | --- |
| `door.user` | Immutable snapshot with `name`, `alias`, `location`, `security`, exact `name_bytes` and an opaque `id` of type `bytes` or `None` |
| `door.system` | BBS name, sysop name and node |
| `door.terminal` | Reported rows, columns, ANSI and RIP capability, effective remote encoding |
| `door.time_remaining` | Live `timedelta` or explicit `TimeRemaining.AT_MAXIMUM` when V6 saturates |
| `door.inactivity` | Live timeout and warning durations with a disabled value |
| `door.connection` | Local, connected or disconnected when observable |

Return a fresh snapshot on each read. Use frozen, slotted data classes
and enums. Allow snapshots to outlive shutdown. Preserve BBSDEV UTF-8
names even on CP437 connections. Use opaque IDs for new stored data
and original name bytes for Vote. Never manufacture a stable caller
identity from the displayed name.

Validate writes to time and inactivity through the safe crate. Use exact
integer duration arithmetic. Check whole-minute balances, startup deductions,
whole-second inactivity settings, warning bounds and zero values. Explain
which legacy files can be rewritten at shutdown. Verify DOOR32.SYS and
BBSDEV.DRP remain unchanged.

**Exit check.** Compare snapshots and balances with Rust fixtures for
local, legacy, DOOR32 and BBSDEV sessions. Include missing IDs, maximum
values, changed settings and malformed field data.

### 4. Write text, render screens and read input

Keep Python strings, encoded display data and transport bytes distinct.
Delegate conversion to Rust. Avoid implicit `str(bytes)`, platform default
codecs and a second UTF-8 conversion.

| Operation | Behavior |
| --- | --- |
| `print(text)`, `println(text)` | Literal `str` on both screens. Preserve controls, percent signs and backticks. Append CR LF for `println`. |
| `write_encoded(data, ...)` | Counted CP437 bytes, including NUL, to both displays or remote only |
| `write_emulated(data, ...)` | Trusted ANSI, AVATAR or BBS stream to both displays or local only. Reject NUL. |
| `send_file(path)` | Display a trusted file, with native extension selection when omitted |
| `read_event(timeout=None)` | Return an `InputEvent` carrying source and key, or `None` on expiry |
| `read_key(timeout=None)` | Same wait, returning just the key or `None` |
| `read_line(max_bytes)`, `answer(choices)` | Edited input sized by encoded bytes (1–65534), or a case-insensitive printable ASCII choice |

Use `errors="strict"` by default. Reject unrepresentable text before
display. Offer `"replace"` for question marks on output and U+FFFD on
invalid UTF-8 input. V6 still models CP437 cells on a UTF-8 wire. Expose
color, attribute, cursor, cell, clearing, box, scroll and save/restore
operations. Use zero-based row and column and inclusive rectangles.
Check active dimensions, the V6 80 by 25 box limit and screen ownership.
Keep saved screens opaque.

Represent a key with a kind and the applicable character, function number
or extended code. Set `key.char` to `None` for non-character keys. Keep
ordinary control characters distinct from special keys. Provide
`key_pending()`, `clear_input()`, `poll()`, cooperative
`sleep(duration)` and `reset_inactivity()`. A pending byte may be only
part of a character. Preserve partial remote UTF-8 across local events
and timeouts. Clearing discards both the decoder state and queued input.

**Exit check.** Compare remote transcripts and local cells. Test strict
and replacement policies, split and invalid input, backspace, scan codes,
escape sequences, line capacity, saved screens and plain terminals.

### 5. Make waits responsive to Python

Use `datetime.timedelta` for timeouts. Omission or `None` waits indefinitely
where supported. Zero polls once. Reject negative durations and finite
values above 4294967294 milliseconds. Round positive fractions up to the
next millisecond. Keep one monotonic deadline across all partial reads,
translation and retries. V6 can spend up to 250 ms between escape bytes
during a zero-time poll. Use positive budgets for frame timing.

For blocking work, convert arguments to owned Rust data first. Use
[PyO3 detachment](https://pyo3.rs/main/parallelism.html) with a closure
that looks up the slot on the calling thread. Keep borrowed Python
objects and the non-transferable Rust owner out of the closure captures.
Return owned results before building Python objects. Keep the operation
guard active across waits and signal handling.

Use bounded native waits for interruptible input, sleep and transport.
Between slices, reattach and [check Python signals](https://docs.python.org/3/c-api/exceptions.html#c.PyErr_CheckSignals)
on the main thread. Release mutable borrows before running Python.
Verify slicing preserves partial keys, escape decoding and total budgets.
Build line editing and choice loops on interruptible events if the
existing blocking methods cannot provide checkpoints. Document latency
for native prompts and calls that cannot be interrupted safely.

**Exit check.** Verify idle and busy frame progress, a second Python
thread making progress, main-thread interrupt during a read, a signal
handler attempting reentry, disconnect during a wait and shutdown after
interruption. Exercise real terminals as well as pipes and socket fixtures.

### 6. Coordinate nodes, notifications and binary transfers

**Reservations.** Start with a callable API such as
`door.with_reservation("VoteUsers", update, timeout=limit)` that returns
the callable's result. The Rust closure runs after acquisition, outside
native callbacks. Keep any Python exception and traceback separate from
the Rust release result. Block door reentry while the callable works.
Close and flush files inside the callable. Never hold a ticket across
a prompt. Use one registry for cooperating nodes and test cancellation,
release on exceptions, timeout, contention and reacquisition.

**Output suppression.** The current Rust
`with_unsolicited_output_disabled` gives its closure a temporary mutable
door reference. A Python `with` block could outlive that borrow. Prototype
an owned scope in the safe Rust crate that consumes the door and returns
it with the restoration result. Keep the active owner in the slot and
delegate operations through the scope while suppressed. For example,
`with door.suppress_unsolicited_output():` would cover both the initial
send and all retries. Check that nested scopes restore settings in reverse
order. Test shutdown during restore, exceptions and abandoned scopes.
Test this addition independently in Rust first.
If that API change is undesirable, start with a bounded exchange implemented
entirely inside a Rust closure and defer general Python suppression.
Never extend a borrowed reference's lifetime to implement a Python handle.

**Binary transport.** Use `read_raw(size, timeout=None) -> bytes` and
`write_raw(data, timeout=None) -> int` for remote streams. Zero length
returns immediately. On read wait for the first byte, then return available
data up to the limit. Raise `TimeoutError` on expiry before any byte.
Preserve NUL. On successful send return the original byte count. On
failure retain `accepted`, the unsent bytes and the cause. On timeout
retry only the unsent suffix before writing anything else. Include all
retries in the suppressed exchange. Test incomplete decoded input, local
operator keys, short reads, unavailable remote transport and partial sends.

Expose the effective Telnet BINARY directions and whether STATUS supplied
them. Check for changes during reads, IAC doubling and NVT CR framing.
Keep CR LF together. Transport acceptance cannot confirm delivery.

**Services.** Opt in to `drain_notifications()`. Convert the Rust queue
to ordered Python values including overflow counts, chat transitions,
warnings, carrier loss and session ending. The application must display
intercepted warnings. Keep native callbacks free of Python calls. Include
logging, menus and operator paging with documented blocking behavior.

**Exit check.** Interleave independent nodes on real files. Exercise
loopback and inherited sockets, retries without duplicated bytes, deferred
warnings, nested suppression and simultaneous operation and cleanup errors.

### 7. Build example doors as external consumers

Get Hello and Trivia into a sysop's hands for local evaluation first.
The other examples measure parity with the C, Rust and planned Go packages.
Keep all examples on the public Python interface.

| Example | Acceptance evidence |
| --- | --- |
| Hello | Run the exact introductory script locally and under a launcher. Verify caller greeting, key wait, exit status and return to the BBS. |
| Trivia | Use standard-library `sqlite3` and a small bundled question set. Score timed rounds, persist scores by caller ID, and offer guest play when no ID exists. Test concurrent nodes, a locked database, rollback and replay. Keep transactions short and outside input waits. |
| Vote | Read and write the C and Rust files, add a question, reject duplicate votes and reload. Test truncation, failed writes and competing processes. |
| Ski | Script turns, continuous input, collisions, scoring, quit and reload. Verify ANSI and plain displays. Use deterministic logic tests independent of wall time. |
| Binary | Interoperate with the Rust `ODBIN1` greeting, two-byte big-endian length and payload up to 4096 bytes. Reject oversized frames and loss of required Telnet BINARY mode. |

Preserve Vote's 236-byte users, 664-byte questions, little-endian fields,
padding, original name bytes, `VOTE.SYN`, `VoteUsers` and `VoteQuestions`.
Explain the crash window between the two file updates. Share Ski data
only after verifying the [Rust score format and locks](../guides/examples.md#ski).
Leave C's ABI-dependent scores separate. Run with disposable data files.
Include Go interoperability as its examples become available.

### 8. Verify installation, distribution and documentation

Propose CPython 3.11 as the floor for exception groups. Test GIL-enabled
versions through 3.15 with the selected toolchains.
Evaluate [PyO3's stable ABI support](https://pyo3.rs/main/building-and-distribution/multiple-python-versions.html)
with `abi3-py311`. Check wheel tags and run the same artifact on every
claimed minor. Fall back to per-minor wheels if required APIs are missing.
Keep free-threaded Python, subinterpreters and PyPy outside the first
support matrix. Verify unsupported configurations fail clearly.

| Target | Initial evidence required |
| --- | --- |
| FreeBSD amd64 | Local source build, wheel installation and execution against the bundled library |
| Linux x86-64 glibc | Audited manylinux wheel, compatible runtime baseline and execution on a clean host |
| Windows x64 MSVC console | Native wheel, resource compilation, runtime imports, inherited sockets and local console |
| macOS arm64 and x86-64 | Per-architecture wheels, deployment target, loader inspection and native execution |

Publish support claims only for tested combinations. Record cross-builds
separately. Track Linux arm64, Windows x86 and musl as follow-up targets.

1. Stage the extension and both Rust crates from one revision in a new
   tree. Reuse `rust/tools/stage.py` for the canonical native sources,
   headers, resources and Trio files. Adjust staged paths and workspace
   metadata so every first-party dependency resolves within the archive.
   Keep the extension lockfile. Unset `OPENDOORS_PREFIX` and
   `OPENDOORS_LINK` for bundled artifacts. Test an installed shared SDK
   separately if offered for packagers.
2. Build a wheel and [source distribution](https://www.maturin.rs/distribution.html).
   Inspect both manifests, package metadata, type information, license
   texts, Trio notices and platform tags. Inspect the extension's actual
   library dependencies. Rebuild from the unpacked archive outside the
   checkout without Git, an SDK or published OpenDoors crates, using
   pre-provisioned build tools and cached third-party dependencies offline.
3. In a clean environment with no compiler or SDK, install only the
   candidate wheel. Run from an unrelated directory with no source tree
   on the import path. Check the imported path, type-check a consumer,
   run the examples and repeat with the wheel rebuilt from the archive.
4. Provide a single offline verifier. Include Rust formatting and lints,
   Python type and behavior tests, installed-package examples, packaging
   checks, repository inventory and strict unit checks. Trigger Python CI
   on package, Rust, native source, resource, header, build and workflow
   changes. Keep this job separate from the native and Rust workflows.
   Users building C or Rust alone need no Python extension tooling.
5. Write a quick start, launcher recipes, time and encoding rules, debugging
   instructions and a migration guide for C door authors. Test the exact
   documented code. Build strict online and offline documentation. Track
   each public operation, backend capability and test owner against the
   Rust contract and `tests/acceptance/public-contract.json`.
6. Prepare a release checklist covering project name and ownership,
   matching the native release version (initial candidate `6.4.0`), dependency
   versions, checksums, notices, corresponding sources and a tested
   rebuild/relink procedure. Review `rust/RELEASING.md` and the repository
   license against the actual wheel contents. Keep CI read-only and
   rehearse entirely with local artifacts.

The proposed verifier and consumer smoke check from the repository root
use an already provisioned build environment and a fresh consumer virtual
environment respectively. Use the absolute wheel directory from the
verification record.

```sh
python3 python/tools/verify.py --offline
python -m pip install --no-index --only-binary=:all: --find-links "$WHEEL_DIR" opendoors
python -I python/examples/hello.py --local --silent
```

**Exit check.** A sysop can install a wheel and run the door unchanged
without Rust, a C toolchain or an OpenDoors SDK. A maintainer can rebuild
it from the source archive and reproduce the same behavior.

## V7 migration and completion

Keep the Python API and example tests independent of Rust backend
selection. When a real V7 backend exists, run the same installed-package
suite against each backend. Review startup errors versus fatal V6 exits,
caller identity, time precision, Unicode and screen cells, coordinate and
color semantics, partial transfers, notifications, IPC bootstrap and the
ability to save state after disconnect. Expose unsupported capabilities
explicitly. Revisit thread handoff if the safe Rust contract changes.

**Local implementation.** The first FreeBSD probe exercised a Rust owner
through Python ctypes. The full implementation uses PyO3 and maturin with
the safe Rust crate. Python handles portable launch options with argparse
and accepts [startup keywords and callbacks](../reference/python/startup.md).
The optional Rust `binding` feature keeps windows, popups, reservations,
bitmap displays and output suppression alive between Python context entry
and exit. The [operations index](../reference/python/operations.md) lists
the public session interface. Installed-package tests check it against
the Rust reference and check the Python manual against the package.
The verifier builds an independent wheel from the unpacked source
distribution and runs both installed packages through the same tests.

**Completion.** Record commands, versions, platforms, artifact identifiers,
test results and outstanding gaps for all eight steps. Require an external
consumer, the five examples, a clean wheel install, a source rebuild and
the two documentation builds before proposing publication. Leave the
package unpublished for review.
