# `AsyncDoor::connection`

## Synopsis

```rust
pub async fn connection(&mut self) -> Result<Connection>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`Connection`](types.md#connection)

## Description

Check the carrier.

The worker runs [`Door::connection`](Door-connection.md) on the session thread.

## Return value

Await the future for `Result<Connection>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.connection().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
