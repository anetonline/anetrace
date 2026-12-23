# `door_builder::notifications` (C++20)

Collect native notifications for application handling.

## Synopsis

```cpp
door_builder& notifications(bool enabled = true);
```

## Description

Enable this before startup to queue time and inactivity messages, chat transitions,
observed disconnects and shutdown. The application takes over display of intercepted
warnings. Drain regularly after operations and handle overflow. Pass `false` to
disable collection again before opening.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

The setter cannot fail. A full queue drops newer events and reports a count at the
next drain.

## Example

```cpp
auto cfg = opendoors::door::builder().notifications();
```

## See also

[`door::drain_notifications`](door-drain_notifications.md),
[`door::poll`](door-poll.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
