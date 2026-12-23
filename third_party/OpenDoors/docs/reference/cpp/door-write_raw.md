# `door::write_raw` (C++20)

Send a counted block to the remote transport with progress reporting.

## Synopsis

```cpp
std::size_t write_raw(std::span<const std::byte> data, std::optional<duration> timeout = {});
```

## Description

Use caller-encoded bytes. NUL is valid. There is no display conversion, emulation or
local echo. Telnet always doubles IAC. Outside transmit BINARY, a lone CR becomes CR
NUL. Keep CR LF in one block. The span must stay valid through the call and any retry.

Omit the timeout or pass `std::nullopt` to wait indefinitely. Zero requests a single
attempt. Finite waits round up to whole milliseconds. The maximum is 4,294,967,294 ms.
The timeout covers retries for this block. A timeout may leave part of a Telnet escape
on the wire. Retry the exact unaccepted suffix before sending any new data. Count
original input bytes, including an escaped byte only after its full representation has
been accepted. Stop on other errors.

## Return value

The full input size on success. Only the receiving application can confirm delivery.

## Errors

Catch `send_error` before `error`. Inspect `accepted()` even on shutdown. Its code can
be `errc::timeout`, `errc::unsupported` for a local session or
`errc::invalid_argument` for excessive size or wait.

## Example

Inside the output suppression scope, allow one bounded retry. A second failure ends
the transfer. Include `<array>`. Time literals use `std::chrono_literals`.

```cpp
std::array<std::byte, 2> data{std::byte{1}, std::byte{2}};
auto pending = std::span<const std::byte>(data);
try {
    door.write_raw(pending, 100ms);
} catch (const opendoors::send_error& e) {
    if (e.code() != opendoors::errc::timeout) throw;
    door.write_raw(pending.subspan(e.accepted()), 1s);
}
```

## See also

[`door::read_raw`](door-read_raw.md),
[`door::suppress_unsolicited_output`](door-suppress_unsolicited_output.md),
[`door::telnet_status`](door-telnet_status.md),
[`send_error::accepted`](send_error-accepted.md),
[`od_send`](../api/od_send.md),
[C++ exceptions](index.md#errors)
