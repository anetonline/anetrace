# `AsyncDoor::elapsed`

## Synopsis

```rust
pub async fn elapsed(&mut self) -> Result<Duration>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Read the native session clock.

The worker runs [`Door::elapsed`](Door-elapsed.md) on the session thread.

## Return value

Await the future for `Result<Duration>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.elapsed().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
