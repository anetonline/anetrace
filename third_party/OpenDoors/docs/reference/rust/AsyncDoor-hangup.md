# `AsyncDoor::hangup`

## Synopsis

```rust
pub async fn hangup(self) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Request disconnection at shutdown.

This method consumes the handle. A failed shutdown still consumes the process’s one session.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.hangup().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
