# C++20 binary I/O and services

[C++20 guide](../../guides/cpp.md) · [Session and errors](index.md) · [Display and input](terminal.md) · [Settings, editors and operator display](capabilities.md)

## Raw transfers

| `door` method | Result |
| --- | --- |
| [`read_raw(std::span<std::byte> data, timeout = {})`](door-read_raw.md) | `std::size_t` bytes read from the remote stream. |
| [`write_raw(std::span<const std::byte> data, timeout = {})`](door-write_raw.md) | `std::size_t` source bytes accepted, or `send_error` on failure. |
| [`suppress_unsolicited_output()`](door-suppress_unsolicited_output.md) | An `output_guard` that defers unsolicited output. |
| [`set_unsolicited_output(enabled)`](door-set_unsolicited_output.md) | Return the previous state. No output guard may be active. |
| [`telnet_status()`](door-telnet_status.md) | `std::optional<telnet_info>` with `telnet_binary mode` and `bool reported`. |

Keep a named `auto quiet = door.suppress_unsolicited_output();` guard
across the whole exchange, including retries. Suppression nests. Call
[`quiet.restore()`](output_guard-restore.md) to observe deferred warnings or shutdown. In a catch
block use `quiet.restore(std::current_exception());` followed by
`throw;` to preserve both failures. The destructor attempts restoration
on every exit.

Both timeouts are `std::optional<duration>`. Omit the timeout to wait indefinitely or
pass zero to poll. Empty buffers transfer zero bytes. Reads block for
the first byte and then drain available bytes, so a frame can take
several calls. Timeout before progress raises `errc::timeout`. Raw reads
return any saved UTF-8 prefix first. Reset inactivity after meaningful protocol progress.

On a failed write, catch `opendoors::send_error`. Its [`accepted()`](send_error-accepted.md) counts
original bytes even when the wire representation expands. Keep the
original storage alive and retry only `pending.subspan(e.accepted())`
before sending any new data. Bound retries by an overall deadline.

Raw transfers still use Telnet framing, including doubled IAC and NVT
CR handling. `telnet_status()` is empty off Telnet. Its `mode` gives the
effective directions and `reported` indicates a peer STATUS report.
The launcher fallback describes inherited state and does not negotiate
it. Check again after reads.
See the [Binary example protocol](../../guides/examples.md#binary).

## Shared files

[`reserve(name, timeout = {})`](door-reserve.md) returns a `reservation` guard. Pass a
`std::string_view` and an optional `duration`. Omit the wait for an
indefinite request or use zero for one attempt.

Set `.registry("VOTE.SYN")` before opening. Use a short scope for
`auto lock = door.reserve("VoteUsers", 2s);`. All nodes must use the same
registry and names. A name takes 1 to 31 printable ASCII bytes. V6 allows
one outstanding request. Close files before [`lock.release()`](reservation-release.md), and keep
prompts outside the scope. A timed-out request is cancelled. Release
also runs on scope exit.

Use [`request_reservation(name)`](door-request_reservation.md) to keep a
pending request queued across multiple waits. Block with [`wait()`](reservation-wait.md),
poll or wait for a duration with [`wait_for(timeout)`](reservation-wait_for.md),
or reuse a session deadline with [`wait_until(deadline)`](reservation-wait_until.md).

Use `release(std::current_exception())` inside a catch block to preserve
both failures if release also fails. Rethrow the original exception on
successful release.

## Log and operator

- [`open_log(path)`](door-open_log.md) opens the activity log if the builder left it unconfigured.
- [`chat()`](door-chat.md) enters operator chat.
- [`menu_bytes(path, choices, wait)`](door-menu_bytes.md) accepts encoded hotkeys and can return at end of file.
- [`set_personality(name)`](door-set_personality.md) and [`set_status_line(line)`](door-set_status_line.md) select the Windows console layout.
- [`log(message)`](door-log.md) writes one line to the configured log. Pass UTF-8 text without control characters.
- [`page_sysop()`](door-page_sysop.md) starts the native page prompt.
- [`menu(path, choices)`](door-menu.md) takes two string views and returns `std::optional<char>`.
  Use printable ASCII choices. A missing menu returns an empty optional.

## Child processes

[`spawn(path, args, environment, mode)`](door-spawn.md) launches an executable
and returns a status. Use [`run_command(command)`](door-run_command.md) for a
trusted command line that requires the platform command processor.

## Notifications

Opt in with `.notifications()` to intercept time messages and receive
chat, observed disconnect and shutdown events. Your door must display
intercepted warnings. Drain regularly with [`drain_notifications()`](door-drain_notifications.md),
including after shutdown. The queue holds 32 entries
with up to 160 message bytes each. Overflow reports the dropped count.

`drain_notifications()` returns `std::vector<notification>` in order.
The `notification_kind` in `kind` is `chat_started`, `chat_ended`,
`time_message` (see `text`), `disconnected`, `session_ending` or
`overflow` (see `dropped`).
