# `AsyncDoor::print`

## Synopsis

```rust
pub async fn print(&mut self, text: impl Into<String>) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Write text using the session encoding.

The worker runs [`Door::print`](Door-print.md) on the session thread.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.print("Name? ").await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
