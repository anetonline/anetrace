# `AsyncDoor::open`

## Synopsis

```rust
pub async fn open(factory: impl FnOnce() -> Result<Door> + Send + 'static) -> Result<Self>
```

Related type · [`AsyncDoor`](types.md#asyncdoor)

## Description

Run the factory on the owner thread. On Unix arrange SIGHUP delivery in the host and set `host_managed_sighup(true)` before initialization.

The factory runs once on the worker. It can build callbacks that stay on that thread.

## Return value

Await the future for `Result<Self>`.

## Errors

Worker creation can return `Error::Io`. Initialization and factory failures propagate.

## Example

Enable the `async` feature and use this in an async function returning `Result<()>`.

```rust
let mut door = AsyncDoor::open(|| {
    let b = Door::builder();
    #[cfg(unix)]
    let b = b.host_managed_sighup(true);
    b.init()
}).await?;
```

## See also

[Async sessions](../../guides/rust.md#async-sessions), [`AsyncDoor`](types.md#asyncdoor)
