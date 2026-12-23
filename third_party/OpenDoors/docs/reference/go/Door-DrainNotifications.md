# `Door.DrainNotifications` (Go)

Take the queued operator and session notifications.

## Synopsis

```go
func (d *Door) DrainNotifications() ([]Notification, error)
```

## Description

Enable `Config.Notifications` before startup. The application then takes over display
of time and inactivity warnings. The bridge records chat, time and exit events
before invoking any corresponding [application hook](callbacks.md). Any goroutine may drain the queue. The oldest 32 events are kept in order. A
trailing overflow entry counts newer events dropped since the previous drain.
A time message holds at most 160 CP437 bytes before conversion.

`Notification.Kind` is a `NotificationKind`. Handle `ChatStarted`, `ChatEnded`,
`TimeMessage` (read `Message`), `CarrierLost`, `SessionEnding` and `Overflow` (read
`Dropped`). A disconnect event reflects an observed loss of carrier. A shutdown event
alone cannot tell you why the session ended.

## Return value

A `[]Notification` and nil error. Drain before the session callback returns,
even after native shutdown. Reading removes these events and resets the overflow count.

## Errors

The drain waits for active operations. Once the callback returns, access returns
`ErrSessionEnded`. Overflow is data in the batch. Do not attempt to display messages
on an ended session.

## Example

Handle a batch while the session is active.

```go
batch, err := d.DrainNotifications()
if err != nil {
    return err
}
for _, n := range batch {
    switch n.Kind {
    case opendoors.TimeMessage:
        if err := d.Print(n.Message); err != nil {
            return err
        }
    case opendoors.Overflow:
        fmt.Fprintln(os.Stderr, "notifications lost:", n.Dropped)
    }
}
return nil
```

## See also

[`Config.Run`](Config-Run.md),
[`Door.Poll`](Door-Poll.md),
[`Door.Connection`](Door-Connection.md),
[`od_kernel`](../api/od_kernel.md),
[Go errors](index.md#errors)
