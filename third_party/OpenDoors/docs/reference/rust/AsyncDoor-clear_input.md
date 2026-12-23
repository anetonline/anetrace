# `AsyncDoor::clear_input`

## Synopsis

```rust
pub async fn clear_input(&mut self) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Discard queued and partially decoded input.

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.clear_input().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
