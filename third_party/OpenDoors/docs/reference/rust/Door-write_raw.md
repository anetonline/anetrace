# `Door::write_raw` (Rust)

Send a counted block to the remote transport with progress reporting.

## Synopsis

```rust
pub fn write_raw<'a>(
    &mut self,
    bytes: &'a [u8],
    to: Destination,
    timeout: Option<Duration>,
) -> std::result::Result<(), SendError<'a>>
```

Related types · [`Destination`](types.md#destination) · [`SendError`](types.md#senderror)

## Description

Use caller-encoded bytes. NUL is valid. There is no display conversion, emulation or
local echo. Telnet always doubles IAC. Outside transmit BINARY, a lone CR becomes CR
NUL. Keep CR LF in one block. Set `to` to `Destination::Remote`. A failed call borrows
the unsent suffix from the input slice.

`None` removes the deadline. Use `Some(duration)` for a finite wait. Zero requests a
single attempt. Finite waits round up to whole milliseconds. The maximum is
4,294,967,294 ms. The timeout covers retries for this block. A timeout may leave part
of a Telnet escape on the wire. Retry the exact unaccepted suffix before sending any
new data. Count original input bytes, including an escaped byte only after its full
representation has been accepted. Stop on other errors.

## Return value

`Ok(())` when the whole block is accepted. Only the receiving application can confirm
delivery.

## Errors

A `SendError` contains `accepted`, `unsent` and `error`. Match `Error::Timeout` for
expiry. Local sessions and other destinations produce `Error::Unsupported`. Invalid
length or timeout yields `Error::InvalidParameter`.

## Example

Inside the output suppression scope, allow one bounded retry. A second failure ends
the transfer.

```rust
use std::time::Duration;

let data = &[1u8, 2];
let to = Destination::Remote;
if let Err(e) = door.write_raw(data, to, Some(Duration::from_millis(100))) {
    if !matches!(e.error, Error::Timeout) { return Err(e.error); }
    door.write_raw(e.unsent, to, Some(Duration::from_secs(1)))
        .map_err(|e| e.error)?;
}
```

## See also

[`Door::read_raw`](Door-read_raw.md),
[`Door::with_unsolicited_output_disabled`](Door-with_unsolicited_output_disabled.md),
[`Door::telnet_binary`](Door-telnet_binary.md),
[`od_send`](../api/od_send.md),
[Rust errors](index.md#errors)
