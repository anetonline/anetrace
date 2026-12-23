# `AsyncDoor::poll`

## Synopsis

```rust
pub async fn poll(&mut self) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Service the kernel immediately.

The worker runs [`Door::poll`](Door-poll.md) on the session thread.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.poll().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
