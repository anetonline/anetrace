# Python API reference

[Python guide](../../guides/python.md) · [Display and input](terminal.md) · [Binary I/O and services](services.md)

Import public names from `opendoors`. Use `datetime.timedelta` for
durations and `str` or `os.PathLike[str]` for paths.

Browse [operations by task](operations.md), [all startup keywords and callbacks](startup.md),
[types and fields](types.md) or [resource and helper methods](resources.md).
The module also exports `HEADER_VERSION`, a tuple of the build header’s
major, minor and patch numbers, and [USAGE](types.md#usage), the portable
command-line synopsis.

## AsyncDoor

[`AsyncDoor`](AsyncDoor.md) runs a session on a dedicated worker and accepts
the same configuration as `Door`. Use one of these interfaces per process.
See the [asyncio example](../../guides/python.md#asyncio).

## Door configuration

```text
Door(*, name="Door", version="", local=False, silent=False, drop=None,
     node=None, max_time=timedelta(), errors="strict", encoding=None,
     telnet_binary=None, log_file=None, registry=None, notifications=False, **options)

Door.from_args(argv=None, *, name="Door", version="", errors="strict",
               registry=None, log_file=None, notifications=False, encoding=None, **options)
```

Both forms return a single-use context manager. Enter it with
[`with Door.from_args() as door:`](Door-from_args.md) or
[`with Door(...) as door:`](Door.md) to open the session. `Door.from_args` parses
[launcher options](../../guides/python.md#configure-the-launcher) from a
sequence of strings excluding the executable, or `sys.argv[1:]` by default.
Help raises `SystemExit(0)` and invalid usage raises `SystemExit(2)`.

| Option | Meaning |
| --- | --- |
| `name`, `version` | Nonempty program name and a version, each up to 39 CP437 bytes. |
| `local`, `silent` | Ignore launcher files or suppress the local name prompt and request silent presentation. Use actual booleans. |
| `drop` | Drop file or directory, up to 59 bytes. Mutually exclusive with `local=True`. `BBSDEV_DRP` takes precedence. |
| `node`, `max_time` | Default node 1–65535 and whole-minute cap up to 1440 minutes. Zero duration removes the cap. |
| `errors`, `encoding` | `"strict"` or `"replace"`. Select `Encoding.CP437`, `Encoding.UTF8` or leave the default. Explicit BBSDEV encoding wins. |
| `telnet_binary` | [`TelnetBinary`](services.md#telnet) fallback for inherited connections. |
| `log_file`, `registry` | Log path (79 bytes maximum) and shared reservation registry. Use ASCII paths on Windows. |
| `notifications` | Boolean. Enabling [notifications](services.md#notifications) makes the application responsible for time warnings. |

Both forms accept [additional keyword arguments](startup.md), including
configuration files, direct connections, features, prompts and callbacks.
The portable parser remains the default for `from_args`. Direct native
parsing is opt-in and can terminate the process.

## Ownership and errors

Configure freely before entering a context. Native initialization consumes
the only attempt in the process, even if setup fails. Some fatal V6 setup
paths exit immediately and bypass Python cleanup. Keep long-lived hosts
in another process.

The [C API](../../guides/windows.md#threads-and-serialized-api-access) permits
serialized thread handoff. The Rust owner stays on its original thread.
Keep instance operations there. Workers can use copied data and
send results back through a queue. On Unix a worker can also call
[`Door.notify_hangup()`](Door-notify_hangup.md) directly. Never use an inherited session after
fork, mix raw native calls with the package or open another session in a
subinterpreter. Free-threaded builds are outside the supported targets.

Context exit returns to the BBS, including on an exception. Call
[`close()`](Door-close.md) to return early or [`hangup()`](Door-hangup.md) to disconnect. Shutdown consumes
the owner. A body error and a cleanup error together produce an exception
group in that order. Avoid relying on garbage collection for shutdown.

Catch `DoorError` for toolkit failures. `OwnershipError` covers reentry,
wrong-thread access and closed sessions. `InitializationError` indicates
a returning startup failure. `SessionEnded` can occur during a kernel
call or input wait. Only more specific errors such as `Disconnected` or
`TimeExpired` identify a cause. `Unsupported` reports missing capabilities.
`NativeError.operation` names the failed operation and `NativeError.code`
gives the numeric OpenDoors error. Both remain in `args` in that order.
`SectionNotFound` identifies a missing [file section](Door-send_file_section.md).
Check for [deferred hook exceptions](Door-check_callbacks.md) after native
operations that invoke callbacks. Validation, encoding, timeouts and file errors use Python's corresponding
built-in exceptions.

`Disconnected` and `TimeExpired` derive from `SessionEnded`. V6 may
report only `SessionEnded` on time expiry. [`SendError`](services.md#raw-transfers)
preserves write progress and chains the cause.

## Caller and clock

Read these properties on an active [`Door`](Door.md). The caller, system and terminal
values are frozen snapshots. Assign a modified `user` or `system` using
`dataclasses.replace`. See the [complete field list](types.md#user).

| Property | Value |
| --- | --- |
| [`user`](Door-user.md) | [User](types.md#user) with identity, profile and legacy counters. Preserve `name_bytes` for exact legacy lookup. `id` is opaque bytes or `None`. |
| [`system`](Door-system.md) | [SystemInfo](types.md#systeminfo) with BBS identity, node, traffic and event data. |
| [`terminal`](Door-terminal.md) | [Terminal](types.md#terminal) with dimensions, encoding, framing, ANSI, AVATAR, RIP and version. |
| [`connection`](Door-connection.md) | `Connection.LOCAL`, `CONNECTED` or `DISCONNECTED`. |
| [`time_remaining`](Door-time_remaining.md) | Whole-minute `timedelta` or `TimeRemaining.AT_MAXIMUM` for a saturated counter. Assign a whole-minute duration, leaving room for any legacy startup deduction. |
| [`inactivity`](Door-inactivity.md) | Read or assign `Inactivity(timeout, warning=timedelta())`. Use whole seconds through 32767 with warning at most timeout. Zero disables the corresponding timer. |

Call [`poll()`](Door-poll.md) during computation, [`sleep(duration)`](Door-sleep.md) for a finite,
nonnegative cooperative delay and [`reset_inactivity()`](Door-reset_inactivity.md) after meaningful
activity. All three return `None`.
