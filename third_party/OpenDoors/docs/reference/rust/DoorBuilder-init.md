# `DoorBuilder::init` (Rust)

Initialize OpenDoors and take ownership of the session.

## Synopsis

```rust
pub fn init(self) -> Result<Door>
```

## Description

Use one session per process. Validation precedes the native initialization claim.
After that claim, even failed startup uses the only attempt. Some fatal V6 startup
errors exit the process directly. Borrow the active door on the opening thread. It
cannot cross threads. Startup discovers caller information unless local mode is
forced, opens configured services and installs hooks. Do not access native globals,
initialize another wrapper or leave guards alive after the owner. The builder is
consumed. Pass `&mut Door` to application helpers.

## Return value

`Ok(Door)`. Dropping the owner attempts cleanup and discards any shutdown error.

## Errors

Bad settings can report `Error::InvalidParameter` or `Error::Encoding`. A second
attempt reports `Error::AlreadyInitialized`. Setup can report `Error::Initialization`,
`Error::SessionEnded` or `Error::Io` for log creation without a native code.

## Example

```rust
let mut d = Door::builder().program("Quiz", "1").local().silent().init()?;
d.println("Ready")?;
d.finish()?;
```

## See also

[`DoorBuilder::run`](DoorBuilder-run.md),
[`Door::finish`](Door-finish.md),
[`Door::hangup`](Door-hangup.md),
[`od_init`](../api/od_init.md),
[Rust errors](index.md#errors)
