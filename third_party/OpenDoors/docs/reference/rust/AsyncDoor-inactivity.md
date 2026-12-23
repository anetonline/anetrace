# `AsyncDoor::inactivity`

## Synopsis

```rust
pub async fn inactivity(&mut self) -> Result<Inactivity>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`Inactivity`](types.md#inactivity)

## Description

Read the inactivity policy.

The worker runs [`Door::inactivity`](Door-inactivity.md) on the session thread.

## Return value

Await the future for `Result<Inactivity>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.inactivity().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
