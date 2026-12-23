# `DoorBuilder::run` (Rust)

Run one application with checked shutdown.

## Synopsis

```rust
pub fn run<T>(self, application: impl FnOnce(&mut Door) -> Result<T>) -> Result<T>
```

## Description

Use one session per process. Validation precedes the native initialization claim.
After that claim, even failed startup uses the only attempt. Some fatal V6 startup
errors exit the process directly. The closure receives a mutable borrow and returns
`Result<T>`. Normal success and error paths both call `finish`. Panic unwinding
invokes best-effort cleanup through Drop.

## Return value

`Ok(value)` only if both application and shutdown succeed.

## Errors

Initialization failure skips the application. A single error propagates. On dual
failure, `Error::Cleanup { application, cleanup }` holds both boxed errors.

## Example

```rust
let name = Door::builder().program("Quiz", "1").run(|d| {
    d.println("Welcome")?;
    Ok(d.user()?.name)
})?;
```

## See also

[`DoorBuilder::init`](DoorBuilder-init.md),
[`Door::finish`](Door-finish.md),
[`od_exit`](../api/od_exit.md),
[Rust errors](index.md#errors)
