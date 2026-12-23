# `AsyncDoor::poll_event`

## Synopsis

```rust
pub async fn poll_event(&mut self) -> Result<Option<InputEvent>>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`InputEvent`](types.md#inputevent)

## Description

Poll using the native escape-sequence translation rules.

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<Option<InputEvent>>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.poll_event().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
