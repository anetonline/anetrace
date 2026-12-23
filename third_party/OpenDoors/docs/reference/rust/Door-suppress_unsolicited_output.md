# `Door::suppress_unsolicited_output` (Rust)

Move the owner into an output suppression scope.

## Synopsis

```rust
pub fn suppress_unsolicited_output(
    self,
) -> std::result::Result<SuppressedDoor, (Door, Error)>
```

Related types · [`Error`](types.md#error) · [`SuppressedDoor`](types.md#suppresseddoor)

## Description

Use this when a protocol spans several calls that cannot share a closure. Keep
suppression in effect from the first protocol byte through the final reply, including
retries. Warnings, chat and shell requests are deferred. Explicit writes, callbacks,
carrier detection, idle checks and session limits remain active. Restoring output can
dispatch pending work and end the session. Borrow the session with `scope.door()` and
regain ownership with `scope.restore()`. Dropping the scope attempts restoration and
then drops the session.

## Return value

`Ok(SuppressedDoor)` on success.

## Errors

`Err((door, error))` returns the original owner alongside the reason. Discarding that
owner also drops the session.

## Example

This function returns `Result<()>` and chooses to drop the owner on setup failure.

```rust
let d = Door::builder().parse_args()?.init()?;
let mut scope = d.suppress_unsolicited_output().map_err(|(_, e)| e)?;
scope.door().poll()?;
let (d, result) = scope.restore();
result?;
d.finish()?;
```

## See also

[`Door::with_unsolicited_output_disabled`](Door-with_unsolicited_output_disabled.md),
[`SuppressedDoor::door`](SuppressedDoor-door.md),
[`SuppressedDoor::restore`](SuppressedDoor-restore.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Rust errors](index.md#errors)
