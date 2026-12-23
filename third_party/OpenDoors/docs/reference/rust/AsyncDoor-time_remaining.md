# `AsyncDoor::time_remaining`

## Synopsis

```rust
pub async fn time_remaining(&mut self) -> Result<TimeRemaining>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`TimeRemaining`](types.md#timeremaining)

## Description

Read the caller's time balance.

The worker runs [`Door::time_remaining`](Door-time_remaining.md) on the session thread.

## Return value

Await the future for `Result<TimeRemaining>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.time_remaining().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
