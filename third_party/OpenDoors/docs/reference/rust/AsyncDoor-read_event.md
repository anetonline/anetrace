# `AsyncDoor::read_event`

## Synopsis

```rust
pub async fn read_event(&mut self) -> Result<InputEvent>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`InputEvent`](types.md#inputevent)

## Description

Wait for input. Dropping the future preserves an uncollected event for the next async read, even if the worker already dequeued it.

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<InputEvent>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.read_event().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
