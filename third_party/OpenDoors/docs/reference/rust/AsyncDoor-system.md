# `AsyncDoor::system`

## Synopsis

```rust
pub async fn system(&mut self) -> Result<SystemInfo>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`SystemInfo`](types.md#systeminfo)

## Description

Copy the system information.

The worker runs [`Door::system`](Door-system.md) on the session thread.

## Return value

Await the future for `Result<SystemInfo>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.system().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
