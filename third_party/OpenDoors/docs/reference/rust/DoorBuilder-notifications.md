# `DoorBuilder::notifications` (Rust)

Collect native notifications for application handling.

## Synopsis

```rust
pub fn notifications(mut self) -> Self
```

## Description

Enable this before startup to queue time and inactivity messages, chat transitions,
observed disconnects and shutdown. The application takes over display of intercepted
warnings. Drain regularly after operations and handle overflow. By default the toolkit
displays its own time messages.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

The setter cannot fail. A full queue drops newer events and reports a count at the
next drain.

## Example

```rust
let cfg = Door::builder().notifications();
```

## See also

[`Door::drain_notifications`](Door-drain_notifications.md),
[`Door::poll`](Door-poll.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
