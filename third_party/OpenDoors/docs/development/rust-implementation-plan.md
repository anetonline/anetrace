# Rust implementation plan

**Goal.** A door author can build and run Hello, Vote and Ski in safe Rust
against an installed OpenDoors 6.4 SDK. The same application code and contract
tests should be usable when a [V7 backend](v7-api-design.md) becomes available.
This page tracks the implementation. The V7 API is a draft.

**Binding completion.** The original milestones below covered the examples
and an initial subset of the safe API. The current goal includes all applicable
public behavior, including the features originally deferred to the raw layer.
The coverage report from `python3 rust/tools/audit.py` joins `rust/capabilities.tsv`,
`rust/access.tsv`, `rust/values.tsv` and the public contract. See the
[screen reference](../reference/rust/terminal.md#screen) for the new block,
scrolling, temporary window and local snapshot operations. The
[display and input reference](../reference/rust/terminal.md) also covers
color markup, display-file sections, byte input and the native editors.
[Services](../reference/rust/services.md) include scoped and queued
reservations, chat, hotkey menus and deferred logging.

**Progress.** The eight milestones have implementations in this checkout.
See [Writing a Rust door](../guides/rust.md) for usage and
`rust/VERIFICATION.md` for test evidence and outstanding platform coverage.
Native Rust execution outside FreeBSD awaits separate verification.

**Cargo distribution follow-up.** The initial SDK-only defaults below
describe the original implementation. The [current build guide](../guides/rust.md)
covers the new default static bundle, which uses the optional Cargo build
dependency `cc`. Installed SDK mode retains shared linking by default.
See `rust/RELEASING.md` for staged packages and release checks.

**Preserve all C examples.** Keep the sources, supporting files, build targets,
tests and release packaging in place. Add the Rust examples under
`rust/opendoors/examples/`. Keep Rust optional for every C and C++ user.
Neither the native ABI nor the 16-bit and 32-bit DOS builds acquire a Rust
dependency. Native DOS support continues independently of the Rust targets.

## What a door author writes

The first end-to-end test should be small enough to use as the getting-started
example. This sketch assumes that the BBS supplies session information.

```rust
use opendoors::{Door, Result};

fn main() -> Result<()> {
    Door::builder()
        .program("Hello", env!("CARGO_PKG_VERSION"))
        .run(|door| {
            let user = door.user()?;
            door.println(format_args!("Hello, {}!", user.name))?;
            door.println("Press any key to return to the BBS.")?;
            door.read_key()?;
            Ok(())
        })
}
```

Also support explicit ownership with `let mut door = builder.init()?`, followed
by `door.finish()?` to return to the BBS or `door.hangup()?` to end the call.
The application chooses the process exit status. Use synchronous operations
and cooperative polling, so a game loop can wait for input until its next
frame without a background runtime. The optional [async interface](../guides/rust.md#async-sessions)
owns the same synchronous `Door` on a dedicated thread.

## Deliverables and boundaries

| Component | Responsibility |
| --- | --- |
| `rust/Cargo.toml` | Independent workspace, shared lint and test policy, reproducible offline build |
| `rust/opendoors-sys/` | Raw declarations, constants, target selection, SDK discovery and linking |
| `rust/opendoors/src/` | Builder, session, public value types, errors, encoding, input, output, screen, events and reservations |
| `rust/opendoors/src/backend/v6/` | All V6-specific unsafe access, retained storage, callbacks and error translation in the safe crate |
| `rust/opendoors/tests/` | Backend-independent behavior tests, subprocess driver and V6-specific regressions |
| `rust/opendoors/examples/` | Standalone Hello, Vote and Ski programs consuming only the safe public crate |
| `rust/tools/` and Rust CI | Binding regeneration, ABI comparisons, installed-package and example checks |
| Rust READMEs, rustdoc and the reference site | Build instructions, usage, behavior differences and maintainer procedures |

Use a private, statically selected backend. Expose one concrete `Door` type.
Keep C structs, numeric constants, pointers, error codes and version tests
out of application signatures. Retain native codes as diagnostic detail.
Start with V6 only. Add V7 selection when its headers and library exist.

Bind the target-applicable public [`OpenDoor.h`](../reference/api/index.md) surface at the raw layer.
Track each declaration in a table derived from
`tests/acceptance/public-contract.json`, with its applicable targets, safe
mapping or reason for raw-only access, and test owner. Include components,
callbacks, globals and control fields. Account separately for C-only macros,
aliases and DOS or static Windows console personality declarations.
For legacy BBS-specific fields, AVATAR controls, ports, bitmaps, platform
hooks, process spawning and callbacks, define the ownership and error contract
in Rust. Keep foreign pointers and calling conventions inside the backend.
Publishing packages and implementing V7 itself are separate decisions.

## Implementation sequence

Each numbered milestone ends with runnable evidence. For each behavior, write
the smallest relevant test first, run it and record the intended failure,
then implement and rerun it. Keep the red command and reason in the handoff.
Use isolated Rust tests for individual functions, compile-fail tests for
ownership rules, and real installed-library tests for foreign calls. Keep all
fixtures outside production code. Update the milestone status with evidence
as work lands.

### 1. Build and verify the raw crate

1. Create the workspace, ignore Cargo output and record the supported Rust
   edition and minimum compiler tested. Use the standard library and installed
   tools. Keep normal builds offline without new registry dependencies.
   Do not fetch tools or packages implicitly.
2. Build and install the current 6.4 SDK to an isolated prefix. Support an
   explicit SDK prefix and link mode first, then native pkg-config discovery
   using the installed shared or static metadata. Prefer shared by default.
   Keep include paths, libraries, target architecture and runtime from one
   installation. Use Cargo's native `links` key and rerun directives for
   relevant files and environment changes. Reject unsupported ABI generations,
   absent libraries and ambiguous host/target combinations with actionable
   diagnostics. Follow the [versioning policy](../guides/versioning.md).
3. Use installed bindgen as a maintainer tool with a fixed allowlist and
   recorded target flags. Check in reviewed target declarations so consumers
   need no Clang installation. Share generated output only where layout and
   calling conventions agree. Avoid exporting unrelated platform headers.
   Verify Windows console parsing, import library names, static defines and
   dependencies against the [build guide](../guides/building.md). Keep MSVC
   and MinGW artifacts distinct. Fail clearly on unvalidated combinations.
4. Compare Rust sizes, alignments, offsets, signedness, constants and function
   signatures with a small test consumer compiled against the installed C
   header. Cover the full control structure, input events, pointer sizes,
   packed fields, platform-specific [`BOOL`](../reference/types.md#bool), callbacks and the variadic calling
   convention. Check applicable symbols against the public contract. Exercise
   a real call and callback, including Windows x86 when targeting that ABI.
   Make regeneration drift and missing mappings fail verification.

**Exit check.** From a clean consumer directory, compile and link raw Rust,
configure a silent local session, enable ANSI, position the cursor, display
text, verify the cursor advance and return to Rust after shutdown. Repeat
for both link modes. Include negative SDK discovery and ABI mismatch tests.
The earlier FreeBSD experiment is a starting point for this test.

### 2. Own the session and its failures

Model the [one-shot lifecycle](../guides/session-lifecycle.md) explicitly.

| State | Permitted transition |
| --- | --- |
| Configuring | Build any number of ordinary Rust builders without touching C. Validate all data before claiming the session. |
| Starting | Atomically claim exclusive process-wide access before any native configuration. Only the winner may enter C. |
| Active | A single private, non-cloneable session permits operations through exclusive access. |
| Closing | Block reentry, finish pending native work and release retained resources once. |
| Terminal | Reject another start and all later operational calls without entering C. |

Keep a failed start terminal once native setup begins. Reject invalid Rust
configuration before that point without using the attempt. Ensure the guard
is shared by all safe entry points and document the exclusivity requirement
for callers mixing raw FFI with safe Rust. Prevent two wrapper copies from
independently owning one native instance. Make `Door` neither `Send` nor
`Sync` initially as a wrapper policy. Test racing builders, recursive entry,
a forgotten owner and attempts to use a consumed session.

Use [the control accessor](../reference/api/od_control_get.md) for short,
bounded accesses. Never form long-lived references into mutable native
storage or references to unaligned fields. Keep Rust-owned buffers and
callback state stable for the entire native use, including shutdown. Audit
leak and panic paths so safety never depends on destructors running.

Set [`od_noexit`](../reference/control/customization.md#od_noexit) before initialization and register a minimal before-exit
notification. Observe automatic shutdown after every native call that can
run the kernel, including waits. Invalidate the session before returning to
application code. Skip a second shutdown if C already closed it. Implement
consuming `finish` and `hangup`, a non-panicking best-effort `Drop`, and
`run` with cleanup on success, error and Rust unwinding. Preserve both errors
if the application and cleanup fail. See [shutdown](../reference/api/od_exit.md).

Use a non-exhaustive Rust error type implementing `Display` and
`std::error::Error`. Distinguish invalid arguments, encoding, unsupported
operations, initialization, session end, connection loss, timeout, I/O and
native failures where observable. Follow each function's documented return
contract. A [stale error field](../reference/control/runtime.md#od_error)
cannot diagnose a successful call. Use targeted clearing only where the
native contract supports it. Never imply delivery confirmation for void
output or invent a specific cause for an unexplained shutdown.

**Exit check.** Run each lifecycle scenario in a fresh child process with a
timeout. Verify normal return, cleanup after an early error, explicit hangup,
automatic shutdown during input, no double close and rejection of restart.
Exercise fatal [initialization](../reference/api/od_init.md) and
[argument parsing](../reference/api/od_parse_cmd_line.md) separately.
Some V6 paths call C `exit` directly and bypass Rust destructors even with
[`od_noexit`](../reference/control/customization.md#od_noexit). Document this on affected public entry points.

### 3. Configure and inspect the caller

- Implement program identity, local mode, drop-file path, node, maximum time,
  inactivity policy, explicit encoding policy and optional standard arguments.
  Specify the precedence of builder defaults, arguments and BBS records.
  Parse the portable option subset in Rust to report help and bad arguments
  without process exit. Document native-only switches and platform differences.
  Handle OS paths without silently replacing bytes. Validate NULs, field
  capacities including terminators, integer ranges and duration units.
- Expose owned `User`, `SystemInfo`, terminal capabilities, dimensions and
  an opaque optional [caller ID](../reference/api/od_get_user_id.md). Bound
  reads of fixed arrays and copy returned strings before another native call.
  Keep changing values such as remaining time separate. Check signed V6
  minutes, limits and sentinel values before converting to Rust durations.
- Provide live time and inactivity updates where supported. Document V6
  drop-file write-back and its absence in the V7 draft. Avoid promising that
  changing local session data always updates the BBS.

**Exit check.** Use disposable local, DOOR.SYS, DOOR32.SYS and BBSDEV.DRP
fixtures, including malformed input, missing identity, non-ASCII data,
limit values and caller state surviving later native calls. Verify the
documented write-back behavior on copies only.

### 4. Text, screen and byte output

- Implement `print` and `println` with Rust formatting, explicit line endings
  and literal handling of percent signs and backticks. Format before entering
  C. Keep color commands separate. Use the [counted display
  API](../reference/api/od_disp.md) for ordinary V6 display where appropriate.
- Expose Unicode text and an explicit strict or replacement policy for
  characters outside CP437. Specify the default and replacement character.
  Account for [V6 output conversion](../guides/terminal-screen.md#character-translation)
  exactly once. Test ASCII controls, accented letters and box drawing on the
  local screen and remote wire. Keep opaque identifiers byte-preserving.
- Add zero-based cursor coordinates, dimensions, colors and attributes,
  clearing, boxes, scrolling, screen save/restore and display-file selection.
  Validate rectangles, inclusive endpoints and checked one-based V6 conversion.
  Keep saved screens opaque, scoped to their session and checked against
  current dimensions. Include a plain-text fallback in examples.
- Define a destination enum for remote, local and both. Specify encoded,
  emulated and raw operations separately. Reject unsupported combinations
  before writing. In V6, [counted remote sends](../reference/api/od_send.md)
  bypass text conversion but still perform Telnet framing. Expose accepted
  byte counts on partial progress and errors, preserve the exact retry suffix
  and bound retries by one deadline. Respect the NUL and echo rules of
  [emulated output](../reference/api/od_disp_emu.md).

**Exit check.** Assert captured bytes and local screen cells independently.
Cover embedded NUL, Telnet IAC and CR, short sends, timeouts, missing files,
ANSI disabled, corners, overflow and rejected operations with no side effects.

### 5. Input and cooperative processing

- Define non-exhaustive `Key`, `InputSource` and `InputEvent` types. Supply
  blocking key and event reads, polling, timed reads, line input, answer
  selection and queue clearing. Keep character, extended key and input source
  distinct. Use `Result<Option<InputEvent>>` for timed input. Only an empty
  queue or expired wait yields `Ok(None)`.
- Translate [input events](../reference/api/od_get_input.md) with separate
  handling of local keyboard and remote bytes. V6 does not decode incoming
  UTF-8. Retain incomplete sequences across timeouts, without combining input
  sources. Test invalid and split characters, extended keys, control keys
  and EOF. Define what happens to pending bytes before offering mixed raw
  and decoded reads. Reject modes that cannot preserve stream order.
- Implement `poll`, `sleep` and connection state, distinguishing local mode
  from carrier loss. Use [absolute deadlines](../reference/api/od_get_input_until.md)
  for finite V6 waits so escape-sequence translation cannot restart the
  timeout. Treat an immediate poll separately from an expired deadline.
  Check zero, sub-millisecond, maximum and unrepresentable durations.
- Size editable buffers by encoded capacity including terminators. Validate
  the returned length and encoding before constructing a Rust string. Keep
  application-owned editing history and game logic outside the library.

**Exit check.** Script local and socket sessions with fragmented input, idle
frames, translated arrows, function keys, local operator input, disconnects
during a wait and bounded timeout behavior. Run Hello through an actual
keystroke and verify orderly return to its launcher.

### 6. Notifications and shared resources

- Deliver input and supported session notifications as Rust values. Use small
  ABI-correct trampolines that record facts in stable storage and return.
  Drain events outside the native call. Define queue ordering, capacity,
  overflow and shutdown behavior. Test one notification per observed event,
  including nested calls. Do not infer a hangup from a generic exit.
- Map time warnings, chat transitions and disconnects only where V6 reports
  them reliably. Document any unavailable subscription as unsupported.
  Keep Windows frame-thread hooks out of application dispatch. No callback
  may create a second mutable door reference or unwind through C. Test
  registration, teardown, panic containment and callbacks fired during waits.
  Reserve synchronous V7 session-loading callbacks for a future restricted
  configuration view.
- Add the menu, paging, logging and reservation operations needed by Vote.
  Use a scoped reservation or closure for the single outstanding V6 request.
  Cancel on timeout, report release failures, close files before releasing
  ownership and avoid prompting while locked. Check session state after
  cooperative waits. Keep the registry and lock names compatible with C.

**Exit check.** Exercise competing child processes, timeout, cancellation,
early return and subsequent acquisition. Verify stable log entries, menu
fallback, and a callback-triggered shutdown without reentering C after exit.

### 7. Add three Rust examples alongside the originals

| New program | Acceptance test |
| --- | --- |
| `hello.rs` | Greet a fixture caller, handle local mode, wait for input and return to the BBS. |
| `vote.rs` | Add a question, vote once, reject a duplicate, show results and persist them across nodes. Read and update records in both directions with C Vote. |
| `ski.rs` | Run timed gameplay with and without input, steer, score, quit and reload scores. Exercise plain and ANSI displays. |

Use the [C programming tutorial](../guides/programming-tutorial.md) as the
behavior reference. Keep each binary's application logic separate from the
wrapper. For Vote, verify the 236-byte user and 664-byte question records,
little-endian fields, exact caller lookup rules, sidecar registry and
`VoteUsers` and `VoteQuestions` reservations. Test truncated records,
concurrent increments and failed writes. For Ski, give Rust scores a separate
filename and a documented portable format because the C file contains
ABI-dependent structures. Test game logic with deterministic inputs and keep
real terminal runs bounded. Never run examples against live user data.

**Exit check.** All three examples build without raw imports or unsafe blocks
and pass scripted runs against an installed SDK. Rebuild the original C
examples and check that all six existing targets, data files, DOS examples
and release staging remain intact. No C example may be removed, replaced or
renamed as part of this work.

### 8. Package, test and document

Start locally on FreeBSD. Establish Linux, macOS and Windows console coverage
in CI using matching native SDKs. Exercise shared and static consumers,
Windows x64 and x86 MSVC, and validate MinGW separately before advertising
it. Record the exact supported target triples, compiler versions, linkage and
runtime combinations. Report untested targets explicitly. Use existing tools
and offline dependencies. Do not make the native build fetch Rust tooling.

| Gate | Evidence |
| --- | --- |
| Every Rust change | Formatting, lint with warnings denied, isolated tests, compile-fail ownership tests, doctests, example builds and local lifecycle smoke |
| Header, SDK or backend change | Regeneration and contract comparison, installed C/Rust ABI parity, shared/static external consumers, invalid installation diagnostics |
| Integration | Fresh child per session, hard timeouts, disposable drop files, loopback or inherited sockets, screen and transcript assertions, C/Rust Vote interoperability |
| Compatibility | Native-only configure/build without Cargo, existing C examples and release layout preserved, existing C and DOS CI jobs unaffected |
| Documentation | Rustdoc with broken links denied, runnable quick start, strict online and offline reference builds and public contract checks |

Reuse the public acceptance controllers and fixture formats where practical.
Keep private implementation tests separate from downstream consumer tests.
Run applicable checks during development and add Rust CI triggers for native
header, SDK, workflow and Rust changes. Keep a longer transport test tier
for scenarios that need multiple processes. Test failures must retain enough
information to identify the target, SDK, link mode, scenario and exit status.

Provide a single documented local verification command that stages an SDK,
configures loader search paths for the child processes and runs the Rust
checks. The underlying workspace commands should also work with an already
configured SDK, from `rust/`.

```sh
cargo fmt --all -- --check
cargo clippy --workspace --all-targets --offline --locked -- -D warnings
cargo test --workspace --all-targets --offline --locked
cargo test --workspace --doc --offline --locked
cargo doc --workspace --no-deps --offline --locked
```

Include packaging metadata, license notices, crate version policy, a tested
out-of-tree consumer, troubleshooting for dynamic loading and wrong ABIs,
and a maintainer guide for regeneration. Document all safe API limitations
and every unsafe invariant. Review package contents without uploading them.
Follow repository checks for affected native code, including inventory and
strict unit validation. Record local results separately from hosted CI.
When a push is authorized, monitor the required CI runs through completion.

## V7 migration checklist

Keep these decisions in shared contract tests from the first V6 implementation.
The V7 column describes the [current draft](v7-api-design.md) and must be
rechecked against released headers before implementation.

| Rust contract | V6 implementation | V7 migration |
| --- | --- | --- |
| Explicit, exclusive initialization | Bounded control-field writes, then explicit initialization | Configuration setters and status-returning initialization |
| Owned user data and opaque IDs | Copy fixed arrays and transient pointers | Copy accessor results |
| Zero-based screen operations | Checked one-based conversion | Pass coordinates directly |
| Unicode text and keys | CP437 mapping and incremental decoding | UTF-8 text and validated code points |
| Timed events | Translate V6 events and enforce one deadline | Translate V7 events and timeout status |
| Encoded and raw streams | Document framing, partial sends and unsupported destinations | Recheck destination masks, byte count and progress semantics |
| Raw remote input | Read bytes after Telnet framing, preserving pending decoded input and operator keys | Verify byte transparency, timeout and event ordering on each transport |
| Scoped output suppression | Restore the previous flag and surface failures from deferred kernel work | Require equivalent nesting, unwinding and shutdown semantics or return an unsupported error |
| Inherited Telnet settings | Configure fallback before initialization and read effective directions and STATUS provenance | Check configuration and inspection separately. Report unsupported capabilities until each has a native equivalent |
| Disconnect and shutdown | Detect automatic shutdown and request returning cleanup | Report carrier loss, allow state saving and explicitly close |
| Application exit status | Separate from V6 cleanup error level | Returning shutdown with hangup choice |
| Portable errors | Interpret each native result individually | Translate negative status codes |
| Persistence | Some BBS files are rewritten on exit | Session setters only affect local state |

When V7 is available, generate its raw bindings independently, choose exactly
one compatible backend at build time and run the same public tests and
examples against both. Keep version-specific assertions for genuinely
different behaviors. Audit the public API diff and record any necessary
migration before changing defaults. V7 availability is not a prerequisite
for completing the V6 Rust work.

## Definition of done

The V6 implementation is complete when all eight milestones have evidence,
the common tests and three Rust programs run against installed libraries,
every applicable public declaration has a reviewed disposition, and the C
examples and native build paths are preserved. Record the commands, red and
green results, platform coverage, outstanding limitations and CI status in
the handoff. A clean build alone is insufficient evidence of ABI compatibility,
lifetime safety or correct door behavior.
