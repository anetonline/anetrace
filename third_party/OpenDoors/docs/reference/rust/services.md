# Rust binary I/O and services

[Rust guide](../../guides/rust.md) · [Session and errors](index.md) · [Display and input](terminal.md) · [Raw C bindings](sys.md)

## Raw transfers

[`set_unsolicited_output(enabled)`](Door-set_unsolicited_output.md) returns
the prior policy. Prefer a scoped change when restoring it on errors matters.

| `Door` method | Result |
| --- | --- |
| [`read_raw(bytes: &mut [u8], timeout: Option<Duration>)`](Door-read_raw.md) | `Result<usize>` counting remote bytes. |
| [`read_byte_timeout(timeout: Duration)`](Door-read_byte_timeout.md) | `Result<Option<u8>>` for one byte. |
| [`write_raw(bytes: &[u8], to: Destination, timeout: Option<Duration>)`](Door-write_raw.md) | `std::result::Result<(), SendError<'_>>`. Use `Destination::Remote`. |

Use `door.read_raw(&mut buf, timeout)` for remote bytes before character
and key translation. It waits for the first byte, then takes as many
immediately available bytes as fit. An empty buffer returns zero. A timeout
before any progress gives `Error::Timeout`. After progress, use the count
and call again for the remainder. `None` waits indefinitely for the first
byte. `read_byte_timeout(duration)` distinguishes `Ok(None)` on timeout
from `Ok(Some(0))` for NUL.

Local sessions do not provide a remote stream. Raw reads return a saved UTF-8 prefix first.
A pending replay or an operator key blocks raw reads with
`Error::Unsupported` once there are no bytes to return. Resume with
`read_event` or explicitly discard queued input with `clear_input`.

`SendError` carries the underlying `error`, the source byte count
`accepted` and the borrowed suffix `unsent`. On `Error::Timeout`, retry
exactly that suffix before sending new data. Keep CR LF together.
`None` permits indefinite retries and `Some(Duration::ZERO)` makes a
single attempt. Success means the transport accepted the data.

## Output suppression

[`with_unsolicited_output_disabled(work)`](Door-with_unsolicited_output_disabled.md) takes a
`FnOnce(&mut Door) -> Result<T>` and returns `Result<T>`.

Wrap the whole exchange, including retries, in
`door.with_unsolicited_output_disabled(|door| { ... })`. Nested scopes
restore the previous setting on success or error and attempt restoration
during panic unwinding. Restoring can deliver deferred time warnings or
operator requests and can end the session. If the exchange and restoration
both fail, `Error::Cleanup` contains both errors. Explicit writes, callbacks,
carrier checks, time limits and inactivity checks still apply.

For a scope spanning calls, [`suppress_unsolicited_output(self)`](Door-suppress_unsolicited_output.md) returns
`std::result::Result<SuppressedDoor, (Door, Error)>`. Borrow the active
owner with [`SuppressedDoor::door(&mut self) -> &mut Door`](SuppressedDoor-door.md). Consuming
[`restore(self)`](SuppressedDoor-restore.md) returns `(Door, Result<()>)` even on restoration failure.
Dropping the guard attempts restoration and then closes the door.

## Telnet

[`telnet_binary()`](Door-telnet_binary.md) returns `Result<Option<TelnetStatus>>`.
For [Telnet connections](../../guides/terminal-screen.md#telnet-connections), configure
`DoorBuilder::telnet_binary_fallback(TelnetBinary::Both)` only if the BBS
already negotiated both directions. The other choices are `None`, `Receive`
and `Transmit`. The last builder or argument setting overrides
`OPENDOORS_TELNET_BINARY` without changing the environment. This setting
does not initiate BINARY negotiation. `door.telnet_binary()?` returns
`None` on other transports. A Telnet snapshot gives the effective `mode`
and a `reported` flag that becomes true on a valid peer STATUS reply.
Input processing may change the mode. Raw reads still consume Telnet
commands and undo IAC escaping. NVT translation can change CR sequences
before a report arrives. On Unix and Windows, inherited sockets stay
nonblocking when control returns to the BBS.

## Callbacks and operator keys

Use [hooks](DoorBuilder-hooks.md) to cancel chat, handle missed drop files,
receive shell, time, exit and kernel callbacks or enable Windows GUI menus.
[Check for callback failures](Door-check_callbacks.md) after a dispatch.
[Read](Door-operator_keys.md) and [change](Door-set_operator_keys.md)
built-in commands, or [bind](Door-bind_key.md) an additional
[operator key](OperatorKey-new.md). [List](Door-hotkeys.md) and
[remove](Door-unbind_key.md) keys or query the [last one](Door-last_hotkey.md).
Headless sessions retain assignments without generating operator keystrokes.

## Notifications

[`drain_notifications()`](Door-drain_notifications.md) returns `Vec<Notification>` directly. Match
`ChatStarted`, `ChatEnded`, `TimeMessage(String)`, `Disconnected`,
`SessionEnding` and `Overflow(usize)` with a fallback for future variants.

Opt in with `DoorBuilder::notifications`. Drain notifications after native
operations. The queue stores the oldest 32 events in order and appends an
overflow count for dropped events. It never runs application code inside
a native callback. Time messages replace native display of those messages.
The application must handle them, including inactivity warnings. Messages
are bounded to 160 CP437 bytes. Chat callbacks report start and end.
A failed carrier check with no native error can report disconnection.
An automatic exit during a call can instead return `SessionEnded`.
V6 reports `SessionEnded` even on time expiry. `TimeExpired` is reserved
for backends that can identify that cause. V6 exposes no reliable general
shutdown reason. Drain any remaining
facts before consuming the owner.

## Messages and templates

Set [startup messages](DoorBuilder-prompt.md) before opening a log.
[Read](Door-prompt.md), [replace](Door-set_prompt.md) or
[suppress](Door-suppress_prompt.md) individual messages during a session.
Use [page_keys](Door-page_keys.md) and [set_page_keys](Door-set_page_keys.md)
for continuation responses.

| Prompt | Required substitutions in order |
| --- | --- |
| `TimeLeft`, `TimeWarning` | `{minutes}` or `{minutes:4}` |
| `StatusCaller` | `{name}`, `{location}`, `{baud}` |
| `Log(LogMessage::Entry)` | `{name}` |
| `Log(LogMessage::ChatReason)` | `{reason}` |
| `Log(LogMessage::ExitCode)` | `{code}` |

Double literal braces in templates. Percent signs are literal everywhere.
The time warning must fit 79 CP437 bytes after expansion, formatted log
messages 1024 and the continuation prompt 255. Other prompts are literal.
Calendar indices run from Sunday (0) to Saturday (6) and January (1)
to December (12).

## Log and operator

- [`open_log()`](Door-open_log.md) starts logging after initialization. [`logging_enabled()`](Door-logging_enabled.md) and [`set_logging_enabled(bool)`](Door-set_logging_enabled.md) read and change the policy.
- [`hotkey_menu(path, choices, wait)`](Door-hotkey_menu.md) accepts byte choices during display or waits for a selection afterwards.
- [`chat()`](Door-chat.md) starts native operator chat and [`chat_active()`](Door-chat_active.md) reads the current flag.
- [`log(message: &str) -> Result<()>`](Door-log.md) appends and flushes a line to `log_file`. Omit control characters.
- [`menu(path: impl AsRef<Path>, choices: &str) -> Result<Option<char>>`](Door-menu.md) waits for a printable ASCII choice or returns `Ok(None)` if the file cannot open.
- [`page_sysop() -> Result<()>`](Door-page_sysop.md) prompts for a reason. Enter cancels.

If the native log cannot start and supplies no OpenDoors error code,
`init()` returns `Error::Io` with the requested path. On Unix the error also
includes the system diagnostic.

## Command lines and child programs

Use [`DoorBuilder::split_command_line`](DoorBuilder-split_command_line.md)
before initialization or [`Door::split_command_line`](Door-split_command_line.md)
later to obtain the native argument bytes, including position zero.

Build a [`Program`](Program-new.md) with [`arg`](Program-arg.md) or
[`args`](Program-args.md). Optionally replace [argument zero](Program-arg0.md)
and the [environment](Program-environment.md).
[`run_program`](Door-run_program.md) waits for a status.
[`launch_program`](Door-launch_program.md) starts the program asynchronously.
[`run_command`](Door-run_command.md) accepts trusted platform command text.
Read [`spawn_freeze_time`](Door-spawn_freeze_time.md) or
[set the time policy](Door-set_spawn_freeze_time.md) before launching.

## Shared files

[`with_reservation(name: &str, timeout: Duration, work: impl FnOnce() -> Result<T>)`](Door-with_reservation.md)
returns `Result<T>`. Use 1–31 printable ASCII bytes for the name.
`Duration::ZERO` tries once. Timeout and unwinding cancel the request.

For repeated attempts, [`request_reservation(name)`](Door-request_reservation.md)
returns a borrowing guard. [Poll](Reservation-poll.md), [wait indefinitely](Reservation-wait.md),
[wait with a timeout](Reservation-wait_timeout.md) or [share a deadline](Reservation-wait_until.md).
A pending guard keeps its ticket. [Borrow the door](Reservation-door.md)
between waits and [end the request](Reservation-end.md) to check cleanup.

Configure one registry path across all cooperating nodes. Use
`with_reservation` for short file operations. Flush changes and close
protected files inside the closure before returning. Prompt outside the
closure. The timeout governs ticket waiting. The underlying filesystem and initial
request can take additional time. A local session uses the single Local
identity regardless of its node number.
