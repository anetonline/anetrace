# Python binary I/O and services

[Python guide](../../guides/python.md) · [Session and errors](index.md) · [Display and input](terminal.md)

See [callbacks](startup.md#operator-callbacks), [child processes](operations.md#child-processes)
and [resource handles](resources.md).

## Raw transfers

| `Door` method | Result |
| --- | --- |
| [`read_raw(size, timeout=None)`](Door-read_raw.md) | Remote `bytes` before key or character translation, up to `size` and at most 64 KiB per call. |
| [`write_raw(data, timeout=None)`](Door-write_raw.md) | Number of source `bytes` accepted or a `SendError`. |
| [`suppress_unsolicited_output()`](Door-suppress_unsolicited_output.md) | Context manager that defers warnings and chat. |

Raw reads return any saved UTF-8 prefix first. Use `None` to
wait indefinitely, a zero `timedelta` for one attempt or a positive
`timedelta` for a bounded wait. Reads wait for the first byte then drain
available input. Expiry before progress raises `TimeoutError`.

Use `with door.suppress_unsolicited_output():` around an entire protocol
exchange. Enter and exit each scope on the owner thread in nesting order.
An exit attempted from another thread or inside a reservation raises
`OwnershipError` and leaves the scope available for normal owner cleanup.

Inspect `SendError.accepted` and `__cause__`. After timeout retry exactly
`unsent` before other writes. Keep CR LF together. Use `reset_inactivity()`
after meaningful completed protocol activity.

## Telnet

The [`telnet_binary`](Door-telnet_binary.md) property is `None` off Telnet or a
`TelnetStatus(mode, reported)`. `TelnetBinary` values are `NONE`, `RECEIVE`,
`TRANSMIT` and `BOTH`. The launcher fallback describes inherited state and
does no negotiation. Check after reads for a peer STATUS report changing
the effective mode. IAC escaping remains active. See the
[Binary example](../../guides/examples.md#binary).

## Notifications

With `notifications=True`, call [`drain_notifications()`](Door-drain_notifications.md) after native
operations and before leaving the context, including after automatic
shutdown. It returns a list of `Notification(kind, message, dropped)`
in order. The oldest 32 events are retained.

`NotificationKind` includes `CHAT_STARTED`, `CHAT_ENDED`, `DISCONNECTED`,
`SESSION_ENDING`, `TIME_MESSAGE` and `OVERFLOW`. Display intercepted
time and idle warnings from `message` yourself. An overflow reports
the `dropped` count.

## Shared files

[`with_reservation(name, work, timeout=timedelta())`](Door-with_reservation.md) calls `work()` and
returns its result. Use 1–31 printable ASCII bytes for the name and one
`registry` path across nodes. Zero timeout attempts acquisition once.
All local sessions share one reservation identity.

Finish protected work and close files inside the synchronous callable.
A returned coroutine or generator would run after release. Keep door calls
outside the synchronous callable. If the callable and cleanup both fail, the
exception group contains the application error first.

For a block of Python statements, prefer [reservation](Door-reservation.md).
Use [request_reservation](Door-request_reservation.md) to poll while keeping
your queue position. Both context managers release or cancel on exit.

## Messages and templates

Use the [startup mapping](startup.md#session-and-display) for log entries
written at initialization. Later, [read](Door-prompt.md),
[replace](Door-set_prompt.md) or [suppress](Door-suppress_prompt.md)
individual messages. Supply these substitutions exactly once in order.

| Message | Required fields |
| --- | --- |
| `Prompt.TIME_LEFT`, `Prompt.TIME_WARNING` | `{minutes}` or `{minutes:4}` |
| `Prompt.STATUS_CALLER` | `{name}`, `{location}`, `{baud}` |
| `Prompt.log(LogMessage.ENTRY)` | `{name}` |
| `Prompt.log(LogMessage.CHAT_REASON)` | `{reason}` |
| `Prompt.log(LogMessage.EXIT_CODE)` | `{code}` |

Double braces to show literal braces in templates. Percent signs remain
literal. Time warnings must fit 79 CP437 bytes after expansion, formatted
log entries 1,024 and continuation text 255. Other messages are literal.
Calendar and log entries reject control characters.

## Log and operator

- [`log(message)`](Door-log.md) appends and flushes one line to `log_file`. Omit control characters.
- [`menu(path, choices)`](Door-menu.md) displays a hotkey menu and returns a single character or `None` if the file cannot open. Use printable ASCII choices.
- [`page_sysop()`](Door-page_sysop.md) prompts for a reason and requests an operator page.
