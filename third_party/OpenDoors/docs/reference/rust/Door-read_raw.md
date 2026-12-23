# `Door::read_raw` (Rust)

Receive remote bytes before key and character translation.

## Synopsis

```rust
pub fn read_raw(&mut self, bytes: &mut [u8], timeout: Option<Duration>) -> Result<usize>
```

## Description

Supply a mutable slice. Wait for the first byte, then drain immediately available
input up to capacity. A short read does not mark end of stream. Zero capacity returns
immediately. `None` removes the deadline. Use `Some(duration)` for a finite wait. Zero
requests a single attempt. Finite waits round up to whole milliseconds. The maximum is
4,294,967,294 ms.

Telnet commands are consumed and IAC escaping is undone. NVT can translate CR
sequences. A local operator key is held for a decoded read. A raw read returns any saved
UTF-8 prefix first. A replayed event or operator key blocks the stream with
`Error::Unsupported` until a decoded read consumes it or the input is cleared.

## Return value

`Ok(n)` means the first `n` bytes have been filled. After progress the count takes
precedence over an interruption.

## Errors

Expiry before progress reports `Error::Timeout`. A nonempty read on a local session
reports `Error::Unsupported`. An operator key before progress reports
`Error::Unsupported`. Invalid timeouts report `Error::InvalidParameter`.

## Example

Inside a suppressed remote exchange, collect a two-byte header. This example allows
one second per call. For a single frame budget recompute the remaining time before
every read.

```rust
use std::time::Duration;

let mut header = [0u8; 2];
let mut used = 0;
while used < header.len() {
    used += door.read_raw(&mut header[used..], Some(Duration::from_secs(1)))?;
}
```

## See also

[`Door::write_raw`](Door-write_raw.md),
[`Door::with_unsolicited_output_disabled`](Door-with_unsolicited_output_disabled.md),
[`Door::telnet_binary`](Door-telnet_binary.md),
[`Door::read_event`](Door-read_event.md),
[`Door::clear_input`](Door-clear_input.md),
[`Door::read_byte_timeout`](Door-read_byte_timeout.md),
[`od_get_input`](../api/od_get_input.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[Rust errors](index.md#errors)
