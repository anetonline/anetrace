# `Door::drain_notifications` (Rust)

Take the queued operator and session notifications.

## Synopsis

```rust
pub fn drain_notifications(&mut self) -> Vec<Notification>
```

Related type · [`Notification`](types.md#notification)

## Description

Enable `DoorBuilder::notifications()` before startup. The application then takes over
display of time and inactivity warnings. Native hooks only queue data. Drain after
calls on the owner thread. The oldest 32 events are kept in order. A trailing overflow
entry counts newer events dropped since the previous drain. A time message holds at
most 160 CP437 bytes before conversion.

Match `Notification::ChatStarted`, `ChatEnded`, `TimeMessage(String)`, `Disconnected`,
`SessionEnding` and `Overflow(usize)`. Keep a wildcard arm for later variants. A
disconnect event reflects an observed loss of carrier. A shutdown event alone cannot
tell you why the session ended.

## Return value

A `Vec<Notification>` directly. Drain before consuming the door, even if a native call
already ended the session. Reading removes these events and resets the overflow count.

## Errors

This operation returns no error wrapper. Overflow is data in the batch. Do not attempt
to display messages on an ended session.

## Example

Handle a batch while the session is active.

```rust
for note in door.drain_notifications() {
    match note {
        Notification::TimeMessage(message) => door.print(message)?,
        Notification::Overflow(n) => eprintln!("{n} notifications lost"),
        _ => {}
    }
}
```

## See also

[`DoorBuilder::notifications`](DoorBuilder-notifications.md),
[`Door::poll`](Door-poll.md),
[`Door::connection`](Door-connection.md),
[`od_kernel`](../api/od_kernel.md),
[Rust errors](index.md#errors)
