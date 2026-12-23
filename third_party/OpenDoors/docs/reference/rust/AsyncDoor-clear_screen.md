# `AsyncDoor::clear_screen`

## Synopsis

```rust
pub async fn clear_screen(&mut self) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Clear the terminal.

The worker runs [`Door::clear_screen`](Door-clear_screen.md) on the session thread.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.clear_screen().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
