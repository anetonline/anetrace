# `AsyncDoor::drain_notifications`

## Synopsis

```rust
pub async fn drain_notifications(&mut self) -> Result<Vec<Notification>>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`Notification`](types.md#notification)

## Description

Drain notifications, including the final ones after shutdown.

The worker runs [`Door::drain_notifications`](Door-drain_notifications.md) on the session thread.

## Return value

Await the future for `Result<Vec<Notification>>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.drain_notifications().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
