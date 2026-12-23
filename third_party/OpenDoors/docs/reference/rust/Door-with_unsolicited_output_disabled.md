# `Door::with_unsolicited_output_disabled` (Rust)

Defer unsolicited output during a protocol exchange.

## Synopsis

```rust
pub fn with_unsolicited_output_disabled<T>(
    &mut self,
    work: impl FnOnce(&mut Door) -> Result<T>,
) -> Result<T>
```

## Description

Keep suppression in effect from the first protocol byte through the final reply,
including retries. Warnings, chat and shell requests are deferred. Explicit writes,
callbacks, carrier detection, idle checks and session limits remain active. Restoring
output can dispatch pending work and end the session.

The closure borrows the active door. Nested calls restore the previous setting rather
than unconditionally enabling output. Panic unwinding attempts restoration. If
shutdown has already occurred there is nothing to restore.

## Return value

`Ok(value)` from the closure after successful restoration.

## Errors

A failure entering the scope skips the closure. Both failures together produce
`Error::Cleanup`. A single failure propagates directly.

## Example

Send one acknowledgment on a remote protocol connection. A failed write ends this
exchange.

```rust
use std::time::Duration;

door.with_unsolicited_output_disabled(|d| {
    d.write_raw(&[6], Destination::Remote, Some(Duration::from_secs(1)))
        .map_err(|e| e.error)
})?;
```

## See also

[`Door::write_raw`](Door-write_raw.md),
[`Door::read_raw`](Door-read_raw.md),
[`Door::reset_inactivity`](Door-reset_inactivity.md),
[`Door::suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Rust errors](index.md#errors)
