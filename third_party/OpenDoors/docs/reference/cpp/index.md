# C++20 API reference

[C++20 guide](../../guides/cpp.md) · [Display and input](terminal.md) · [Binary I/O and services](services.md) · [Settings, editors and operator display](capabilities.md)

Include `<opendoors.hpp>`. Public binding names are in `opendoors`.
The examples use `std::chrono_literals` for time values. In session
examples, `door` is the `opendoors::door&` passed to
[`door_builder::run`](door_builder-run.md).

## Door builder

[`door::builder()`](door-builder.md) returns a `door_builder`. Each setting returns
`door_builder&` for chaining. String arguments are copied. Later settings
win, including the choice between local mode and a drop file. Startup [field assignments](door_builder-set.md) follow
these defaults. The [field catalogue](fields.md) lists each tag, its type,
limits and the phases in which you can write it.

| Setting | Effect |
| --- | --- |
| [`program(name, version)`](door_builder-program.md) | Nonempty name and a version, each up to 39 CP437 bytes. |
| [`local()`](door_builder-local.md), [`drop_file(path)`](door_builder-drop_file.md) | Ignore launcher records or select a file or directory (59 bytes). Outside local mode `BBSDEV_DRP` takes precedence. |
| [`silent(enabled = true)`](door_builder-silent.md) | Suppress the name prompt and request silent presentation. |
| [`node(int)`](door_builder-node.md), [`max_time(std::chrono::minutes)`](door_builder-max_time.md) | Default node 1–65535 and cap 1–1440 minutes. Zero minutes removes the cap. |
| [`inactivity(inactivity_policy)`](door_builder-inactivity.md) | Set the initial timeout and warning. |
| [`text_encoding(encoding)`](door_builder-text_encoding.md), [`errors(encoding_errors)`](door_builder-errors.md) | Choose `cp437` or `utf8` and `strict` (default) or `replace`. BBSDEV can override the charset. |
| [`telnet_binary_fallback(telnet_binary)`](door_builder-telnet_binary_fallback.md) | Set the inherited mode to `none`, `receive`, `transmit` or `both`. |
| [`log_file(path)`](door_builder-log_file.md), [`registry(path)`](door_builder-registry.md) | Activity log (79 bytes) and shared reservation registry. |
| [`notifications(enabled = true)`](door_builder-notifications.md) | Queue [notifications](services.md#notifications) and take responsibility for time warnings. |
| [`parse_args(argc, argv)`](door_builder-parse_args.md) | Parse [launcher options](../../guides/cpp.md#launch-and-lifetime) starting at `argv[1]`. Help throws `errc::help_requested`. |
| [`set(tag, value)`](door_builder-set.md) | Copy a typed setting. Use the [field catalogue](fields.md) to select a tag. |
| [`configuration(path)`](door_builder-configuration.md), [`enable_logging()`](door_builder-enable_logging.md) | Enable configuration processing or native logging. |
| [`port(index)`](door_builder-port.md), [`eight_bit(enabled)`](door_builder-eight_bit.md) | Choose a zero-based port and default character capability. |
| [`callbacks(hooks)`](door_builder-callbacks.md), [`hotkey(code, callback)`](door_builder-hotkey.md) | Install callbacks or extra operator keys. |
| [`native_args(args)`](door_builder-native_args.md), [`native_command_line(line)`](door_builder-native_command_line.md) | Run the V6 parser at startup. [`split_command_line`](split_command_line.md) tokenizes a command tail separately. |
| [`enable_personalities()`](door_builder-enable_personalities.md), [`add_personality(...)`](door_builder-add_personality.md) | Set up the Windows console operator interface. |

Names, versions and paths accept `std::string_view`. Avoid embedded NULs.
Use native path bytes on Unix and ASCII on Windows.

## Opening and closing

| Call | Contract |
| --- | --- |
| [`builder.open()`](door_builder-open.md) | Return a noncopyable, nonmovable `door`. Pass it by reference and serialize access. |
| [`builder.run(work)`](door_builder-run.md) | Invoke `work(door&)`, check shutdown and return the result by value, or return `void` for a void callable. |
| [`door.finish()`](door-finish.md), [`door.hangup()`](door-hangup.md) | Return to the BBS or request disconnection. Both return `void`. |
| [`door.poll()`](door-poll.md), [`door.sleep(duration)`](door-sleep.md) | Service the kernel during computation or a delay. Both return `void`. |

Keep all guards within the lifetime of the door. Let the binding own native
hooks and shutdown. Any application thread may take over between operations.
[The caller serializes access](../../guides/cpp.md#sharing-a-session-between-threads),
including guard cleanup and destruction. Avoid reentrant calls. Threaded Unix
applications should disable native SIGHUP handling before opening the door
and use [`door::notify_hangup()`](door-notify_hangup.md) outside the lock.

An invalid builder setting can be corrected before native startup. Once
startup begins the process has used its single attempt, even on failure.
Some fatal V6 startup paths still terminate the process. Run a door as a
separate program. A cooperative call can end the session and throw
`errc::session_ended`.

Call `finish()` to return to the BBS and report shutdown errors, including
failed drop-file writes. Use `hangup()` only to request disconnection.
Repeated cleanup is harmless. Scope exit also attempts cleanup and cannot
throw. If both `work` and cleanup fail in `builder.run(work)`, the
[`application()`](cleanup_error-application.md) and [`cleanup()`](cleanup_error-cleanup.md) accessors on `opendoors::cleanup_error`
return exception pointers for `std::rethrow_exception`.

## Errors

Catch `opendoors::error` (derived from `std::runtime_error`). Its [`code()`](error-code.md)
is an `errc`, [`operation()`](error-operation.md) is a borrowed string view and [`native_code()`](error-native_code.md)
is an optional integer.

| Category | `errc` values |
| --- | --- |
| Configuration and ownership | `invalid_argument`, `help_requested`, `already_initialized`, `initialization` |
| Operations | `encoding`, `unsupported`, `timeout`, `native` |
| Session and cleanup | `disconnected`, `session_ended`, `cleanup` |

`errc::wrong_thread` remains available for compatibility. The binding no longer
raises it.

Catch [`send_error`](services.md#raw-transfers) before the base class to
retain progress on a failed write.

## Caller and clock

| `door` method | Result |
| --- | --- |
| [`user()`](door-user.md) | `user_info` with `name`, `alias`, `location`, `security`, `name_bytes` and optional `id`. |
| [`system()`](door-system.md) | `system_info` with `name`, `sysop` and `node`. |
| [`terminal()`](door-terminal.md) | `terminal_info` with `columns`, `rows`, `ansi`, `rip` and `charset`. |
| [`connection()`](door-connection.md) | `connection::local`, `connected` or `disconnected`. |
| [`time_remaining()`](door-time_remaining.md), [`set_time_remaining(minutes)`](door-set_time_remaining.md) | Read a `time_balance` or set whole `std::chrono::minutes`. |
| [`inactivity()`](door-inactivity.md), [`set_inactivity(policy)`](door-set_inactivity.md) | Read or replace an `inactivity_policy{timeout, warning}`. |
| [`reset_inactivity()`](door-reset_inactivity.md) | Restart the inactivity timer after meaningful activity. |
| [`get(tag)`](door-get.md), [`set(tag, value)`](door-set.md) | Read an owned value or replace a writable field. |
| [`elapsed()`](door-elapsed.md) | Read the session clock in milliseconds for [input](door-read_event_until.md) and [reservation](reservation-wait_until.md) deadlines. |
| [`autodetect()`](door-autodetect.md), [`local_display_is_tty()`](door-local_display_is_tty.md) | Probe the caller terminal or query the operator display. |
| [`eight_bit()`](door-eight_bit.md), [`set_eight_bit(enabled)`](door-set_eight_bit.md) | Query or override eight-bit support. |
| [`set_dtr(raised)`](door-set_dtr.md) | Control the remote DTR state. Lowering it can disconnect the caller. |

`user()`, `system()` and `terminal()` return owned snapshots. Caller
`name` is UTF-8. Keep `name_bytes` for byte-exact legacy lookups and
treat the optional `id` as opaque. BBSDEV text is UTF-8 even on a CP437
terminal. Legacy fields use CP437. Check `connection()` for local,
connected or disconnected state.

`time_remaining()` returns a variant of whole minutes and
`opendoors::at_maximum`. At 32767 minutes V6 cannot distinguish unlimited
time from a distant deadline. A call such as `set_time_remaining(5min)` must leave room
for the startup deduction that V6 can add back to a writable
[drop file](../../guides/door-information-formats.md). DOOR32.SYS and BBSDEV.DRP
remain unchanged. The session cap also applies to the balance derived from a
BBSDEV deadline.

`door.set_inactivity({5min, 30s})` sets the timeout and warning interval.
Both are whole seconds, with the warning no greater than the timeout and
a maximum of 32767 seconds. Use `{}` to disable this timer.
