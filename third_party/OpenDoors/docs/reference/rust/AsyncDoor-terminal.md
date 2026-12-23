# `AsyncDoor::terminal`

## Synopsis

```rust
pub async fn terminal(&mut self) -> Result<Terminal>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`Terminal`](types.md#terminal)

## Description

Copy terminal capabilities.

The worker runs [`Door::terminal`](Door-terminal.md) on the session thread.

## Return value

Await the future for `Result<Terminal>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.terminal().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
