# `AsyncDoor::read_event_until`

## Synopsis

```rust
pub async fn read_event_until(&mut self, end: Duration) -> Result<Option<InputEvent>>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`InputEvent`](types.md#inputevent)

## Description

Wait until a deadline on [`elapsed`](AsyncDoor-elapsed.md).

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<Option<InputEvent>>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let deadline = door.elapsed().await? + std::time::Duration::from_secs(5);
let event = door.read_event_until(deadline).await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
