# `AsyncDoor::sleep`

## Synopsis

```rust
pub async fn sleep(&mut self, duration: Duration) -> Result<()>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Delay while servicing the kernel. Cancellation stops further slices.

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<()>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
door.sleep(std::time::Duration::from_millis(100)).await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
