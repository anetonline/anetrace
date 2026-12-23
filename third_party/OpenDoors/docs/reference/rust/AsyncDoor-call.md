# `AsyncDoor::call`

## Synopsis

```rust
pub async fn call<T: Send + 'static>(
    &mut self,
    work: impl FnOnce(&mut Door) -> Result<T> + Send + 'static,
) -> Result<T>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Run a synchronous operation on the worker. Return owned data. An operation already in progress runs to completion even if the future is dropped. Use the async input methods for cancellable waits.

Use a `Send` closure with owned captures. The worker cannot poll the kernel independently while the closure runs.

## Return value

Await the future for `Result<T>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let cursor = door.call(|d| d.cursor()).await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
