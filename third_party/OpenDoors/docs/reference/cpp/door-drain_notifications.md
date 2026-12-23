# `door::drain_notifications` (C++20)

Take the queued operator and session notifications.

## Synopsis

```cpp
std::vector<notification> drain_notifications();
```

## Description

Enable `door_builder::notifications()` before startup. The application then takes over
display of time and inactivity warnings. Native hooks only queue data. Drain after
calls. The oldest 32 events are kept in order. A trailing overflow
entry counts newer events dropped since the previous drain. A time message holds at
most 160 CP437 bytes before conversion.

`notification.kind` is a `notification_kind`. Handle `chat_started`, `chat_ended`,
`time_message` (read `text`), `disconnected`, `session_ending` and `overflow` (read
`dropped`). A disconnect event reflects an observed loss of carrier. A shutdown event
alone cannot tell you why the session ended.

## Return value

A `std::vector<notification>`. You may drain after `finish()` while the door
object exists. Reading removes these events and resets the overflow count.

## Errors

Overflow is data in the batch. Do not attempt to display messages on an ended session.

## Example

Handle a batch while the session is active. Include `<iostream>`.

```cpp
for (const auto& n : door.drain_notifications()) {
    if (n.kind == opendoors::notification_kind::time_message) door.print(n.text);
    if (n.kind == opendoors::notification_kind::overflow)
        std::cerr << n.dropped << " notifications lost\n";
}
```

## See also

[`door_builder::notifications`](door_builder-notifications.md),
[`door::poll`](door-poll.md),
[`door::connection`](door-connection.md),
[`od_kernel`](../api/od_kernel.md),
[C++ exceptions](index.md#errors)
