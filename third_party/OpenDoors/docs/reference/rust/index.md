# Rust API reference

[Rust guide](../../guides/rust.md) · [Display and input](terminal.md) · [Binary I/O and services](services.md) · [Raw C bindings](sys.md)

See [types, fields and options](types.md) for the complete list of safe
exports, including [configuration keywords](types.md#configkeyword),
[caller data](types.md#user) and [callback signatures](types.md#hooks).
The pages below cover session operations. `Result<T>` means
`std::result::Result<T, Error>` and durations are `std::time::Duration`.
Examples assume `use opendoors::*;` and a function returning `Result<()>`.
In session examples, `door` is the `&mut Door` passed to
[`DoorBuilder::run`](DoorBuilder-run.md). In callback examples, `panel` is
the `&mut PersonalityContext` supplied to a
[personality handler](DoorBuilder-add_personality.md) and `control` is a
[`ChatControl`](Door-chat_control.md) captured by the callback.

The compile-time `opendoors::HEADER_VERSION` tuple contains the major, minor
and patch numbers from [the C header](../constants/general.md#od_version).
It does not probe the loaded library.

For native integration see [`opendoors-sys`](sys.md).

## AsyncDoor

The optional `async` feature provides [`AsyncDoor`](types.md#asyncdoor).
See [async sessions](../../guides/rust.md#async-sessions) for a complete example,
cancellation behavior and the worker's interaction with timers.

## DoorBuilder

[`Door::builder()`](Door-builder.md) returns a `DoorBuilder`. The following setters consume
and return the builder. Later settings win.

| Method | Effect |
| --- | --- |
| [`program(name, version)`](DoorBuilder-program.md) | Supply a nonempty name and a version. Each implements `Into<String>` and fits 39 CP437 bytes. |
| [`copyright`](DoorBuilder-copyright.md), [`legacy`](DoorBuilder-legacy.md), [`window`](DoorBuilder-window.md) | Supply program identification, compatibility data and Windows frame settings. |
| [`native_args`](DoorBuilder-native_args.md), [`native_byte_args`](DoorBuilder-native_byte_args.md), [`win_main_args`](DoorBuilder-win_main_args.md) | Parse native console arguments or a Windows GUI command tail. |
| [`config_file`](DoorBuilder-config_file.md), [`on_config_line`](DoorBuilder-on_config_line.md) | Enable native configuration and handle application lines. |
| [`config_keyword`](DoorBuilder-config_keyword.md), [`custom_line`](DoorBuilder-custom_line.md) | Rename a built-in keyword or custom drop-file field. |
| [`socket`](DoorBuilder-socket.md), [`serial_handle`](DoorBuilder-serial_handle.md) | Take ownership of an open connection and skip ordinary drop files. |
| [`serial`](DoorBuilder-serial.md), [`disable_dtr_command`](DoorBuilder-disable_dtr_command.md) | Configure serial settings and the modem cleanup command. |
| [`local()`](DoorBuilder-local.md), [`drop_file(path)`](DoorBuilder-drop_file.md) | Ignore launcher files or select a native file or directory (59 bytes). Outside local mode `BBSDEV_DRP` takes precedence. |
| [`silent()`](DoorBuilder-silent.md) | Suppress the name prompt and request silent presentation. |
| [`node(u16)`](DoorBuilder-node.md), [`max_time(Duration)`](DoorBuilder-max_time.md) | Default node 1–65535 and cap 1–1440 whole minutes. Zero duration removes the cap. |
| [`inactivity(Inactivity)`](DoorBuilder-inactivity.md), [`inactivity_timeout(Duration)`](DoorBuilder-inactivity_timeout.md) | Set both timers or use a ten-second warning when the limit exceeds ten seconds, otherwise no warning. |
| [`encoding(Encoding)`](DoorBuilder-encoding.md), [`encoding_errors(EncodingErrors)`](DoorBuilder-encoding_errors.md) | Select `Cp437` or `Utf8`, and `Strict` (default) or `Replace`. Explicit BBSDEV encoding wins. |
| [`color_name(word, name)`](DoorBuilder-color_name.md) | Replace one of the twelve color description keywords. |
| [`eight_bit(bool)`](DoorBuilder-eight_bit.md) | Set default character framing. Check the effective setting with `terminal()`. |
| [`port(u8)`](DoorBuilder-port.md), [`baud(u32)`](DoorBuilder-baud.md), [`connect_speed(u32)`](DoorBuilder-connect_speed.md) | Zero-based serial port, line rate and peer speed. |
| [`telnet_binary_fallback(TelnetBinary)`](DoorBuilder-telnet_binary_fallback.md) | Set inherited BINARY directions for [Telnet](services.md#telnet). |
| [`log_file(path)`](DoorBuilder-log_file.md), [`registry(path)`](DoorBuilder-registry.md) | Activity log (79 bytes maximum) and shared reservation registry. |
| [`deferred_log_file(path)`](DoorBuilder-deferred_log_file.md) | Wait to open the selected log until the first explicit open or write. |
| [`hooks(callbacks)`](DoorBuilder-hooks.md) | Select synchronous callbacks including chat cancellation and Windows menu commands. |
| [`notifications()`](DoorBuilder-notifications.md) | Queue [notifications](services.md#notifications) and take over time warnings. |

Builder paths implement `Into<PathBuf>`. Use native bytes on Unix and ASCII
on Windows. Avoid embedded NULs. [`parse_args()`](DoorBuilder-parse_args.md) reads process arguments.
[`args(iter)`](DoorBuilder-args.md) takes an `IntoIterator` of items convertible into `OsString`,
excluding the executable name. Both return `Result<DoorBuilder>`.
See [launcher options](../../guides/rust.md#startup-and-caller-data).
On `Error::HelpRequested`, print `USAGE`.

Read [program metadata](Door-program_info.md), [startup settings](Door-launch_settings.md),
[transport settings](Door-communications.md) and [Windows options](Door-window_options.md)
through owned snapshots. Use [`set_encoding`](Door-set_encoding.md) at an
agreed encoding boundary. A [chat control](Door-chat_control.md) can stop
a chat from an owner-thread callback. [`take_diagnostic`](Door-take_diagnostic.md)
returns and clears the current native diagnostic.

## Session policy

Use [`enable`](DoorBuilder-enable.md) and [`disable`](DoorBuilder-disable.md)
to configure individual features. Inspect [a switch](Door-feature_enabled.md)
or [change a runtime switch](Door-set_feature_enabled.md). Select
[initial graphics](DoorBuilder-graphics.md) for sessions without a drop file.
Set [input queue capacity](DoorBuilder-input_capacity.md) in usable events
and [query it](Door-input_capacity.md) independently of serial buffering.

The [initial session policy](DoorBuilder-session_policy.md) covers paging,
caller keyboard admission, inactivity enforcement, display behavior and
diagnostics. [Read](Door-session_policy.md) and
[update](Door-set_session_policy.md) the live policy. Configure
[logging suppression](DoorBuilder-logging_enabled.md) separately.

## Ownership and shutdown

| Call | Result |
| --- | --- |
| [`builder.init()`](DoorBuilder-init.md) | `Result<Door>`. Own the only session on the opening thread. |
| [`builder.run(application)`](DoorBuilder-run.md) | `Result<T>`. Call `FnOnce(&mut Door) -> Result<T>` and check shutdown. |
| [`door.finish()`](Door-finish.md), [`door.hangup()`](Door-hangup.md) | Consume the owner and return `Result<()>`. Return to the BBS or disconnect. |
| [`door.poll()`](Door-poll.md), [`door.sleep(duration)`](Door-sleep.md) | `Result<()>`. Service the kernel during work or a delay. |
| [`door.reset_inactivity()`](Door-reset_inactivity.md) | `Result<()>`. Restart the idle timer after meaningful activity. |

Use [`shutdown`](Door-shutdown.md) for an explicit signed status or
[`exit_process`](Door-exit_process.md) to terminate the process as well.
[Configure automatic exit](DoorBuilder-exit_policy.md) before initialization,
[inspect it](Door-exit_policy.md) or [change it](Door-set_exit_policy.md)
during the session. [Native diagnostics](Door-last_diagnostic.md) are
transient. Each operation reports its own result.

Validation precedes the single native attempt. Initialization failure
after that point, shutdown and unwinding all consume the attempt. Drop
tries to finish without reporting errors. Some fatal V6 startup failures
terminate the process and bypass destructors.

## Errors

`Error` is non-exhaustive. Match the variants relevant to your operation
and leave a fallback arm.

| Variant | Meaning |
| --- | --- |
| `HelpRequested`, `InvalidParameter(name)`, `Encoding` | Launcher help, invalid argument or failed conversion. |
| `AlreadyInitialized`, `Initialization` | Process already claimed or startup failed. |
| `SessionEnded`, `Disconnected`, `TimeExpired` | Shutdown, observed caller loss or known expiry. V6 can only report `SessionEnded` for expiry. |
| `NoAnsi`, `Unsupported(feature)`, `Timeout` | Missing screen capability, unsupported operation or expired wait. |
| `SectionNotFound` | The selected display file has no matching section marker. |
| `Native { operation, code }`, `Io(error)` | Native diagnostic or an `io::Error`. |
| `Cleanup { application, cleanup }` | Both the operation and cleanup failed. Each field holds a boxed `Error`. |

[Raw writes](services.md#raw-transfers) return a `SendError` containing
the error and progress.

## Caller and clock

These `Door` methods borrow `&mut self` and return `Result<T>` with the
success type shown.

| Call | Success value |
| --- | --- |
| [`user()`](Door-user.md), [`edit_user(edit)`](Door-edit_user.md) | Owned `User` profile and checked edits. Passwords and CRCs use [`Secret::new`](Secret-new.md) and [`Secret::expose`](Secret-expose.md). |
| [`system()`](Door-system.md), [`edit_system(edit)`](Door-edit_system.md) | `SystemInfo` with BBS identity, traffic, event settings and the current node. |
| [`drop_file_info()`](Door-drop_file_info.md) | Active `DropFileFormat`, extended record and RemoteAccess flags. |
| [`terminal()`](Door-terminal.md) | `Terminal` with `columns`, `rows`, `ansi`, `avatar`, `rip`, `rip_version`, `eight_bit` and `encoding`. |
| [`autodetect()`](Door-autodetect.md), [`local_display_is_tty()`](Door-local_display_is_tty.md) | Updated `Terminal` after probing, or `bool` reporting a local TTY. |
| [`set_ansi(bool)`](Door-set_ansi.md), [`set_avatar(bool)`](Door-set_avatar.md), [`set_rip(bool)`](Door-set_rip.md), [`set_eight_bit(bool)`](Door-set_eight_bit.md) | `()` after updating a capability. |
| [`line_settings()`](Door-line_settings.md) | `LineSettings` with port, line rate, peer rate and automatic carrier detection. |
| [`set_carrier_detection(bool)`](Door-set_carrier_detection.md), [`set_dtr(bool)`](Door-set_dtr.md) | `()` after changing carrier policy or DTR. Lowering DTR can disconnect the caller. |
| [`elapsed()`](Door-elapsed.md) | Session wall time as a `Duration`, for [input deadlines](Door-read_event_until.md). |
| [`connection()`](Door-connection.md) | `Connection::Local`, `Connected` or `Disconnected`. |
| [`time_remaining()`](Door-time_remaining.md), [`set_time_remaining(Duration)`](Door-set_time_remaining.md) | `TimeRemaining::Finite(Duration)` or `AtMaximum` on read, `()` on write. |
| [`inactivity()`](Door-inactivity.md), [`set_inactivity(Inactivity)`](Door-set_inactivity.md) | `Inactivity` on read, `()` on write. Construct with [`Inactivity::new(timeout, warning)`](Inactivity-new.md). |

[`UserId::as_bytes()`](UserId-as_bytes.md) and [`User::name_bytes()`](User-name_bytes.md) borrow byte slices.
`user()`, `system()` and `terminal()` return owned snapshots. Use
`User::id` as an optional opaque byte key. `name_bytes()` preserves the
original field for legacy name-based lookup. BBSDEV names are UTF-8 even
on an IBM437 connection. Other legacy fields use CP437.

Query `time_remaining()` and the [withheld time](Door-withheld_time.md) separately. The V6 signed minute counter saturates
at 32767, so `AtMaximum` cannot distinguish an unlimited session from a
distant deadline. With BBSDEV, the earlier of the launcher deadline and
the door's maximum time wins. A shorter door limit starts with a full
minute. Live balance changes require whole minutes and space for
the startup deduction. On exit V6 can add back the deduction when rewriting
[legacy drop files](../../guides/door-information-formats.md). DOOR32.SYS and BBSDEV.DRP
are left unchanged. Inactivity settings use whole seconds through 32767,
with a warning no greater than the timeout. Use `Inactivity::DISABLED` to
disable it.
