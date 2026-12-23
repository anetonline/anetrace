# `AsyncDoor::user`

## Synopsis

```rust
pub async fn user(&mut self) -> Result<User>
```

Related types · [`AsyncDoor`](types.md#asyncdoor) · [`User`](types.md#user)

## Description

Copy the caller profile.

The worker runs [`Door::user`](Door-user.md) on the session thread.

## Return value

Await the future for `Result<User>`.

## Errors

The future propagates worker and native errors. A panic in application work reports `Error::CallbackPanicked`.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.
Here `door` is an open `AsyncDoor`.

```rust
let value = door.user().await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
