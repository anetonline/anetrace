# `AsyncDoor::reset_inactivity`

## Synopsis

```rust
pub async fn reset_inactivity(&mut self) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Restart the inactivity interval.

The worker runs [`Door::reset_inactivity`](Door-reset_inactivity.md) on the session thread.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.reset_inactivity().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
