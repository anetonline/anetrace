# `AsyncDoor::read_line`

## Synopsis

```rust
pub async fn read_line(&mut self, capacity: usize) -> Result<String>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Read an edited line. Cancelling leaves already echoed edits in place.

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<String>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let name = door.read_line(40).await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
