# `SuppressedDoor::restore` (Rust)

Resume output and return the owned session.

## Synopsis

```rust
pub fn restore(mut self) -> (Door, Result<()>)
```

Related type · [`SuppressedDoor`](types.md#suppresseddoor)

## Description

This consumes the suppression scope. If the previous setting enabled output,
restoration can service pending warnings or enter chat. When the session has ended,
restoration skips the native call. Keep the returned door until you have handled the
result and any final notifications.

## Return value

A pair `(Door, Result<()>)`. The first item is returned even if restoration failed.

## Errors

Inspect the second item. Automatic shutdown during restoration can yield
`Error::SessionEnded`. Ownership alone does not imply an active session.

## Example

Recover the owner before testing the restoration result.

```rust
let d = Door::builder().parse_args()?.init()?;
let scope = d.suppress_unsolicited_output().map_err(|(_, e)| e)?;
let (mut d, restored) = scope.restore();
let final_events = d.drain_notifications();
restored?;
d.finish()?;
```

## See also

[`Door::suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`SuppressedDoor::door`](SuppressedDoor-door.md),
[`Door::drain_notifications`](Door-drain_notifications.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Rust errors](index.md#errors)
