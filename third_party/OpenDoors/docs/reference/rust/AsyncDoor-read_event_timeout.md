# `AsyncDoor::read_event_timeout`

## Synopsis

```rust
pub async fn read_event_timeout(&mut self, timeout: Duration) -> Result<Option<InputEvent>>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`InputEvent`](types.md#inputevent)

## Description

Wait up to one relative timeout. Zero selects [`poll_event`](AsyncDoor-poll_event.md).

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<Option<InputEvent>>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let event = door.read_event_timeout(std::time::Duration::from_secs(5)).await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
