# `AsyncDoor::read_key`

## Synopsis

```rust
pub async fn read_key(&mut self) -> Result<Key>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`Key`](types.md#key)

## Description

Wait for a key without its source.

See [input and cancellation](../../guides/rust.md#async-sessions) for timing and buffering rules.

## Return value

Await the future for `Result<Key>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.read_key().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
