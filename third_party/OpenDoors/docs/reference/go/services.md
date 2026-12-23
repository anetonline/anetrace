# Go binary I/O and services

[Go guide](../../guides/go.md) · [Session and errors](index.md) · [Display and input](terminal.md)

See also [Session settings, editors and operator display](capabilities.md).

For a queued request that survives a timeout, use
[RequestReservation](Door-RequestReservation.md). See [OpenLog](Door-OpenLog.md)
for late logging and [RunProgram](Door-RunProgram.md) for child processes.

## Raw transfers

| `*Door` method | Result |
| --- | --- |
| [`ReadRaw(p []byte, timeout time.Duration) (int, error)`](Door-ReadRaw.md) | Bytes read before key or character translation. |
| [`WriteRaw(p []byte, timeout time.Duration) (int, error)`](Door-WriteRaw.md) | Source bytes accepted before framing. |
| [`RawStream() *RawStream`](Door-RawStream.md) | An `io.Reader` and `io.Writer` with independent absolute deadlines. |
| [`WithUnsolicitedOutputDisabled(work func() error) error`](Door-WithUnsolicitedOutputDisabled.md) | Defer unsolicited output while `work` runs. |
| [`TelnetBinary() (TelnetStatus, bool, error)`](Door-TelnetBinary.md) | `Mode` and `Reported`. The boolean is false with nil error off Telnet. |

`ReadRaw` and `WriteRaw` operate on remote bytes. Raw reads return
any saved UTF-8 prefix first. Zero makes a single
attempt, a positive duration bounds the wait, and `WaitForever` removes
the deadline. Reads wait for the first byte then drain available input.
Check the count even on `ErrTimeout`. Resume a write with exactly
`p[n:]` because the count refers to original bytes before framing.

[`RawStream.Read(p []byte)`](RawStream-Read.md) and [`Write(p []byte)`](RawStream-Write.md) return `(int, error)`.
[`SetDeadline(t time.Time)`](RawStream-SetDeadline.md), [`SetReadDeadline(t time.Time)`](RawStream-SetReadDeadline.md) and
[`SetWriteDeadline(t time.Time)`](RawStream-SetWriteDeadline.md) each return an error.
Use `RawStream` with absolute deadlines and `io.ReadFull` for fixed records.
Deadlines beyond the finite wait limit return `ErrInvalidParameter` and
leave the previous deadlines in effect. A zero `time.Time` clears a deadline.

Wrap the whole exchange including retries in
`WithUnsolicitedOutputDisabled`. Restoration may deliver deferred
warnings or end the session. If the exchange already ended the session,
for example with `Hangup`, restoration is skipped. Telnet still escapes
IAC and NVT can translate CR. Keep CR LF together. The fallback does
no negotiation.
Check `TelnetBinary` after reads for a STATUS report changing either
direction. On Unix and Windows, inherited sockets stay nonblocking when
control returns to the BBS.
See the [Binary protocol](../../guides/examples.md#binary).

## Notifications

[`DrainNotifications() ([]Notification, error)`](Door-DrainNotifications.md) works until the callback
returns, including after native shutdown. Each `Kind` is a `NotificationKind`
of `ChatStarted`, `ChatEnded`, `TimeMessage` (see `Message`), `CarrierLost`,
`SessionEnding` or `Overflow` (see `Dropped`).

With `Config.Notifications` enabled, drain events after calls and before
returning from the callback. The oldest 32 are retained in order with
an overflow count for later events. The door assumes responsibility for
displaying intercepted time and idle warnings. Messages fit 160 CP437
bytes. Chat transitions, observed loss of carrier and exit are events.
An exit event does not identify every shutdown cause.

## Shared files

[`WithReservation(name string, timeout time.Duration, work func() error) error`](Door-WithReservation.md)
takes a name of 1–31 printable ASCII bytes. Use zero for one attempt or
`WaitForever` to wait indefinitely. An expired wait returns `ErrTimeout`.

Use a common `Config.Registry` on every node. Keep `WithReservation`
callbacks short. Prompt outside the callback and finish writing, flushing
and closing files before release. Door calls can run during the work.
Another ticket request returns `ErrBusy`. Session shutdown releases the ticket. The timeout covers ticket waiting. Filesystem operations
may take longer. Local sessions share a single identity.

## Log and operator

- [`Log(message string) error`](Door-Log.md) appends and flushes one line to `Config.LogFile`. Omit control characters.
- [`Menu(path, choices string) (rune, bool, error)`](Door-Menu.md) displays a hotkey menu and waits for a printable ASCII choice. A missing file returns false and a nil error.
- [`PageSysop() error`](Door-PageSysop.md) prompts for a reason and requests an operator page.

Complete partial input or call `ClearInput()` before a native menu or page.
