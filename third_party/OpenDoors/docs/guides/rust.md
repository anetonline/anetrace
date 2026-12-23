# Writing a Rust door

OpenDoors 6.4 has an optional Rust workspace under `rust/`. Use
`opendoors` for an application and [`opendoors-sys`](../reference/rust/sys.md)
for direct C integration.
Both compile the native console library by default. Existing C examples,
native build commands and DOS toolchains remain independent of Cargo.

Browse the [method reference](../reference/rust/index.md) and
[types, fields and options](../reference/rust/types.md). For a searchable
offline copy, run `cargo doc --no-deps -p opendoors --open` from `rust/` with
the same build settings you use for the door.

## Add the dependency

Use Rust 1.100 or later and a C toolchain for the target. On Windows
include the Windows SDK resource tools for MSVC or windres for MinGW.
From an existing project, point Cargo at a local checkout.

```sh
cargo add --path /path/to/OpenDoors/rust/opendoors
```

When the Rust workspace is available on GitHub, use
`cargo add opendoors --git https://github.com/RealDeuce/OpenDoors`.
After the first crates.io release, use `cargo add opendoors`.
The default build links OpenDoors statically. It does not require an SDK,
CMake, or a separate OpenDoors shared library at runtime. Cargo needs
its normal access to the build dependencies or a populated offline cache.

To run the included Hello from the OpenDoors repository, use

```sh
cargo run --manifest-path rust/Cargo.toml --locked -p opendoors --example hello -- --local --silent
```

On Unix, leave `OPENDOORS_LOCAL_DISPLAY` unset for interactive input.

## Write a door

Put the following in the application's `src/main.rs` and run
`cargo run -- --local --silent` from the application directory.

```rust
use opendoors::{Door, EncodingErrors, Error, Result, USAGE};

fn main() -> Result<()> {
    let builder = Door::builder()
        .program("Hello", env!("CARGO_PKG_VERSION"))
        .encoding_errors(EncodingErrors::Replace);
    let builder = match builder.parse_args() {
        Err(Error::HelpRequested) => {
            println!("Hello {USAGE}");
            return Ok(());
        }
        result => result?,
    };
    builder.run(|door| {
        let user = door.user()?;
        door.println(format_args!("Hello, {}!", user.name))?;
        door.println("Press any key to return to the BBS.")?;
        door.read_key()?;
        Ok(())
    })
}
```

## Installed libraries

For a system package or the optional graphical display use
`cargo add opendoors --no-default-features`. Native Unix builds discover
the shared SDK with pkg-config. Set `OPENDOORS_PREFIX` to the absolute
SDK prefix for Windows, cross builds or a private installation. Set
`OPENDOORS_LINK=static` for an installed static library. Either variable
selects the installed SDK even if another dependency enables bundling.

Use a 6.4 SDK with the correct architecture and runtime for the Rust target.
The 6.3 ABI is incompatible. In installed mode Cargo checks the declarations and
links a small target program without running it. The default static bundle
skips SDK discovery and this probe. For shared linking, make the matching
library visible to the runtime
loader. Use the SDK's bin directory on Windows and lib directory on Unix.
See the [Rust workspace guide](https://github.com/RealDeuce/OpenDoors/tree/master/rust)
for platform coverage and redistribution considerations.

## Session ownership

One process hosts one session, owned on one thread. Pass `&mut Door` to
application functions. The builder validates data before claiming the
only initialization attempt. The claim remains consumed on native failure,
shutdown, unwinding or a forgotten owner. Do not operate the same native
instance through another wrapper, plugin or raw API in parallel.

On Unix, use [`host_managed_sighup(true)`](../reference/rust/DoorBuilder-host_managed_sighup.md)
when the host manages `SIGHUP`. A listener thread can call
[`Door::notify_hangup()`](../reference/rust/Door-notify_hangup.md) without
borrowing the session.

`run` returns to the BBS on success and on application error. A simultaneous
cleanup error is preserved in `Error::Cleanup`. Use `init` and a consuming
`finish` or `hangup` to choose explicitly. Drop attempts cleanup without
reporting errors. V6 can exit the process on fatal startup errors and
bypass Rust destructors. Run doors in separate processes. Use trusted
launcher files and inherited handles intended for the door.

## Async sessions

Enable the optional `async` feature to use `AsyncDoor` with your executor.
The default `Door` keeps its synchronous timers and input methods. Enabling
the feature adds no runtime dependency. A worker starts only when you await
[`AsyncDoor::open`](../reference/rust/AsyncDoor-open.md).

```toml
[dependencies]
opendoors = { version = "6.4.0", features = ["async"] }
```

```rust
use opendoors::{AsyncDoor, Door, Result};

async fn greet() -> Result<()> {
    let mut door = AsyncDoor::open(|| {
        let builder = Door::builder().silent();
        #[cfg(unix)]
        let builder = builder.host_managed_sighup(true);
        builder.init()
    }).await?;
    door.println("Your name?").await?;
    let name = door.read_line(40).await?;
    door.println(format!("Hello, {name}!")).await?;
    door.finish().await
}
```

On Unix, arrange [SIGHUP delivery](../reference/rust/Door-notify_hangup.md)
before opening the session. The example assumes the host does this.
Build inside the factory so even callbacks that capture `Rc` stay on the worker.
The handle can move between executor threads. Its `&mut self` methods keep
operations exclusive. The worker polls the cooperative kernel while idle.
A failure during idle polling reaches the next ordinary operation or shutdown.

You can race `read_key()` or `read_event()` against another future. Cancelling
the read stops new waits. One native slice may finish and its event remains
available to the next async read. An interrupted line leaves already echoed
edits on screen and discards the partial line. Use `clear_input()` to flush
buffered input. Ordinary waiting reads use 25 ms slices. A zero-time poll
uses native escape translation, which can wait up to 250 ms between bytes.

Use [`call`](../reference/rust/AsyncDoor-call.md) for other synchronous
operations, including a complete reservation scope. Return owned values.
A started closure runs to completion even when its future is cancelled.
Keep it short so the worker can service the kernel. Use the async readers
consistently to preserve input order after cancellation. Await shutdown to
check errors. Dropping the handle requests cleanup in the background.

## Startup and caller data

`parse_args` reads the process arguments. `args` accepts an iterator
excluding the executable name. These methods implement a portable subset
in Rust. Use the [V6 parser](../reference/rust/DoorBuilder-native_args.md)
for the full set of native launch options.

| Option | Effect |
| --- | --- |
| `-l`, `--local` | Ignore drop files, including BBSDEV_DRP, and run locally. |
| `-d`, `--drop PATH` | Supply a native file or directory path. A launcher BBSDEV_DRP takes precedence. |
| `-n`, `--node NUMBER` | Default node, 1 through 65535. A BBS record or node environment setting may override it. |
| `-t`, `--time MINUTES` | Native maximum of 1 through 1440 minutes. Zero removes the cap. |
| `--silent` | Suppress the name prompt and request silent local presentation. |
| `--telnet-binary none`, `rx`, `tx` or `both` | Set the inherited Telnet BINARY fallback from the door's perspective. |
| `-h`, `--help` | Return `Error::HelpRequested`. The examples print `USAGE` and exit successfully. |

For [DOORDROP.INI](../reference/control/connection.md#doordropini-sessions),
set `DOORDROP_INI` to the absolute path before starting the door. This also
works for paths longer than 59 bytes. Identity fields use UTF-8 even on
CP437 connections.

On Unix, [local mode](../reference/rust/DoorBuilder-local.md) automatically
converts CP437 display text to UTF-8 for a UTF-8 terminal locale. Use
`.encoding(Encoding::Cp437)` to keep a legacy terminal's byte stream
in CP437. Check `door.terminal()?.encoding` for the effective setting.

Later builder settings win, including the choice of local mode or a drop
file. Reject embedded NULs and out-of-range values. Program name and version
each fit 39 CP437 bytes. Drop-file paths fit 59 bytes and log paths 79.
Unix paths retain their bytes. Windows paths must be ASCII because the
native runtime uses narrow paths.

### Native arguments and configuration

The [configured example](https://github.com/RealDeuce/OpenDoors/blob/master/rust/opendoors/examples/configured.rs)
reads an optional `door.cfg` and handles a custom `Greeting` line.
Run it from the Rust workspace with
`cargo run --example configured -- -LOCAL`. A configuration file containing
`Greeting Good morning` changes the greeting. To select another file, use
`-CONFIG game.cfg`. V6 treats an explicit filename as required.

```rust
use opendoors::{ConfigFile, ConfigKeyword, Door, Result};

fn main() -> Result<()> {
    Door::builder()
        .config_file(ConfigFile::Default)
        .config_keyword(ConfigKeyword::SystemName, "Board")
        .native_args(std::env::args_os().skip(1))
        .run(|door| {
            let system = door.system()?;
            door.println(format_args!("Welcome to {}", system.name))
        })
}
```

The native parser runs after builder defaults, before configuration and
drop-file processing. It can exit on help or missing arguments. Use
[custom flags](../reference/rust/DoorBuilder-on_native_flag.md) for
standalone options and [value handlers](../reference/rust/DoorBuilder-on_native_option.md)
for multiword arguments. A Windows GUI executable must pass its original
[WinMain command tail](../reference/rust/DoorBuilder-win_main_args.md).
Windows console executables use the argument vector. V6 exits on a subsystem
mismatch. The configuration component accepts all 49 built-in keywords and
[25 custom drop-file mappings](../reference/rust/DoorBuilder-custom_line.md).
Inspect the effective [startup settings](../reference/rust/Door-launch_settings.md)
after initialization.

### Existing connections

A Rust launcher can move a connected `TcpStream` into
[`socket`](../reference/rust/DoorBuilder-socket.md) or give
[`serial_handle`](../reference/rust/DoorBuilder-serial_handle.md) an
open synchronous Windows serial device or duplex Unix descriptor.
Either choice skips ordinary drop-file discovery. A numeric `-HANDLE`
or `-SOCKET` argument must match the supplied resource. The door releases
the resource at shutdown. Use a trusted launcher drop file for the
native inherited-connection protocol.

```rust
use opendoors::{Door, Result};
use std::net::TcpStream;

fn serve(stream: TcpStream) -> Result<()> {
    Door::builder().socket(stream).silent().run(|door| {
        let link = door.communications()?;
        door.println(format_args!("Connected over {:?}", link.method))
    })
}
```

### Caller records

Read the caller with `door.user()?` and keep the optional ID opaque.
See [caller and clock](../reference/rust/index.md#caller-and-clock) for
the snapshot fields and live time limits.

Use [the record format](../reference/rust/Door-drop_file_info.md) to
interpret BBS-specific fields. For example, an EXITINFO.BBS file can
supply the caller's access level at login.

```rust
let source = door.drop_file_info()?;
let user = door.user()?;
if source.extended && user.login_security != i32::from(user.security) {
    door.println("Your access level changed during this call.")?;
}
```

[Edit a caller](../reference/rust/Door-edit_user.md) or
[edit the BBS record](../reference/rust/Door-edit_system.md) with a closure.
Each edit checks all changes before committing them to session memory.
The BBS format determines which changes survive shutdown. Prefer
`finish()` or `run` to report write errors. Password fields and checksums
require explicit access and are redacted in debug output. Avoid logging
snapshots because they also contain personal details and private comments.

### Reading a legacy password

For a host that supplies CP437 password bytes, decode them only at the point of
use. The [caller record](../reference/rust/Door-user.md#fields) has its own
encoding even when the terminal uses UTF-8. [Decoding](../reference/rust/Encoding-decode.md)
returns a result, so use `?` to obtain a `String` in a fallible function.

```rust
let user = door.user()?;
let password: String = opendoors::Encoding::Cp437.decode(user.password.expose())?;
```

An empty field can mean that the launcher supplied no password. A checksum
cannot be decoded as text. [Secret](../reference/rust/Secret-expose.md)
redacts its debug output, but the decoded string is ordinary plaintext.

## Local graphics

Run `cargo run -p opendoors --example bitmap -- --local` from the Rust
workspace with a local-display SDK selected. The example displays a
four-color pattern for five seconds or until a key or close request.
It falls back to text when the operator display is unavailable, including
with the bundled build. A remote caller can keep using the terminal while
[the operator window shows graphics](../reference/rust/terminal.md#local-bitmap-display).

## Output and input

`door.println` accepts `format_args!`. Use `door.read_event()?` to keep the
key source or `door.read_key()?` when only the key matters. Ski demonstrates
[timed input and screen updates](../reference/rust/terminal.md).

To see what the launcher reported and the origin of one key, run the
`terminal` example. It uses [color markup](../reference/rust/Door-print_colored.md)
only when ANSI or AVATAR is active and exits after ten seconds without input.

```sh
cargo run --manifest-path rust/Cargo.toml --locked -p opendoors --example terminal -- --local --silent
```

For a frame with several keys, calculate one deadline from the session
clock. Each read uses the same deadline, including time spent translating
escape sequences. A partial UTF-8 character carries over to the next frame.

```rust
use opendoors::{Door, Key, Result};
use std::time::Duration;

fn quit_this_frame(door: &mut Door) -> Result<bool> {
    let end = door.elapsed()? + Duration::from_millis(50);
    while let Some(event) = door.read_event_until(end)? {
        if event.key == Key::Char('q') { return Ok(true); }
    }
    Ok(false)
}
```

For a byte-oriented program, [read a byte event](../reference/rust/Door-read_byte_event.md)
to distinguish NUL from timeout and retain the local or remote source.
The [legacy byte queue](../reference/rust/Door-read_key_byte.md) discards LF.
Read [terminal capabilities](../reference/rust/Door-terminal.md) before
choosing a protocol. Active [detection](../reference/rust/Door-autodetect.md)
can discard queued input. Eight-bit framing, wire encoding and Telnet BINARY
are independent settings.

Choose a [formatted field](../reference/rust/Door-edit_field.md) for a fixed pattern
such as a phone number. The [multiline editor](../reference/rust/Door-edit_multiline.md)
edits a byte document. Its [menu callback](../reference/rust/Door-edit_multiline_with.md)
can inspect the current bytes and borrow the door until it returns.
The native editors operate on individual bytes. Prefer `read_line` for
editing decoded UTF-8 characters.

For a temporary highlight, copy a rectangle and change only the attributes.
This example assumes a graphics-capable screen with at least 12 columns
and two rows. All coordinates start at zero and include the last cell.

```rust
use opendoors::{Door, Rect, Result};

fn highlight(door: &mut Door) -> Result<()> {
    let label = Rect::new(2, 1, 11, 1);
    let original = door.read_cells(label)?;
    let mut selected = original.clone();
    for cell in &mut selected {
        cell.attribute = 0x1e;
    }
    door.write_cells(label, &selected)?;
    door.read_key()?;
    door.write_cells(label, &original)
}
```

For a whole screen, use [`save_screen`](../reference/rust/Door-save_screen.md).
The [legacy local snapshot](../reference/rust/Door-save_local_screen.md)
captures the operator window. Restoring it during a call can reveal private
local text to the caller.

## Binary transfers

Build the `binary` example with
`cargo build --manifest-path rust/Cargo.toml -p opendoors --example binary`.
Launch it through the BBS with a dedicated [ODBIN1 client](examples.md#binary).
See [raw transfers](../reference/rust/services.md#raw-transfers) for retry
semantics and output suppression.

## Callbacks

Use [Hooks](../reference/rust/DoorBuilder-hooks.md) for decisions that
must happen during a native operation. This example suppresses the
built-in chat loop and still allows normal cleanup.

```rust
use opendoors::{ChatDecision, Door, Hooks, Result};

fn main() -> Result<()> {
    Door::builder().local().silent().hooks(Hooks {
        before_chat: Some(Box::new(|| ChatDecision::Cancel)),
        ..Hooks::default()
    }).run(|door| {
        door.chat()?;
        door.check_callbacks()
    })
}
```

Console callbacks run synchronously on the calling thread. They can
capture `Rc<Cell<_>>`. Run `cargo run -p opendoors --example operator -- --local`
from the Rust workspace for an example. On a classic Windows console with
static linkage it also draws a [status panel](../reference/rust/terminal.md#console-personalities).

Windows GUI Help and Config handlers run on the frame thread. Signal the
owner through a channel for work requiring the door. The same approach
works for [operator shortcuts](../reference/rust/Door-bind_key.md).

## Notifications and shared files

Enable `notifications()` only if your door displays intercepted warnings.
For Vote and Ski, finish all protected I/O inside the
[reservation closure](../reference/rust/services.md#shared-files).

When an operation needs multiple waits, keep its
[reservation guard](../reference/rust/Door-request_reservation.md).
The following example gives other nodes up to one second to finish.
The file is closed before the ticket is released.

```rust
use opendoors::{Door, ReservationStatus, Result};
use std::time::Duration;

fn scores(door: &mut Door) -> Result<Option<Vec<u8>>> {
    let deadline = door.elapsed()? + Duration::from_secs(1);
    let mut ticket = door.request_reservation("Scores")?;
    let data = match ticket.wait_until(deadline)? {
        ReservationStatus::Pending => None,
        ReservationStatus::Acquired => Some(std::fs::read("scores.dat")?),
    };
    ticket.end()?;
    Ok(data)
}
```

## Example data

Run the [Rust examples](https://github.com/RealDeuce/OpenDoors/tree/master/rust/opendoors/examples)
in a disposable working directory. Vote and Ski use the [shared example
formats](examples.md) for records, scores and reservation names.
Like the C examples, both display dates in the host’s local time.

In [Grand Slalom](https://github.com/RealDeuce/OpenDoors/blob/master/rust/opendoors/examples/ski.rs),
press Enter to race, H to see the top 15, or E to return to the BBS
with exit status 10. Q steers left and W steers right. Each frame uses
one 100 ms deadline for drawing and input. A bell marks each narrowing
of the course.

In [Vote](https://github.com/RealDeuce/OpenDoors/blob/master/rust/opendoors/examples/vote.rs),
press A to create a question, V to answer one, or R to see results.
Use 1 through 9 and A through H to select a question, N and P to
change pages, and Q to leave the list. By default R lists only questions
you have answered. Add `ViewUnanswered Yes` to `door.cfg` to include
the others. P on the main menu pages the operator. E returns to the
BBS and H asks for confirmation before hanging up.

The [implementation plan](../development/rust-implementation-plan.md)
describes the V7 migration contract and the verification gates.
