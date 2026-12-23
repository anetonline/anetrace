# `door::read_raw` (C++20)

Receive remote bytes before key and character translation.

## Synopsis

```cpp
std::size_t read_raw(std::span<std::byte> data, std::optional<duration> timeout = {});
```

## Description

Pass a writable span. Wait for the first byte, then drain immediately available input
up to capacity. A short read does not mark end of stream. Zero capacity returns
immediately. Omit the timeout or pass `std::nullopt` to wait indefinitely. A zero timeout
skips the initial wait and still drains available bytes. Finite waits round up to whole milliseconds. The maximum is
4,294,967,294 ms.

Telnet commands are consumed and IAC escaping is undone. NVT can translate CR
sequences. A local operator key is held for a decoded read. A raw read returns any saved
UTF-8 prefix first. A replayed event or operator key blocks the stream with
`errc::unsupported` until a decoded read consumes it or the input is cleared.

## Return value

The number of bytes placed in the span. After progress, the count takes precedence
over an interruption.

## Errors

Expiry before progress reports `errc::timeout`. A nonempty read on a local session
reports `errc::unsupported`. An operator key before progress reports
`errc::unsupported`. Invalid timeouts report `errc::invalid_argument`.

## Example

Inside a suppressed remote exchange, collect a two-byte header. This example allows
one second per call. For a single frame budget recompute the remaining time before
every read. Include `<array>`. Time literals use `std::chrono_literals`.

```cpp
std::array<std::byte, 2> header{};
std::size_t used = 0;
while (used < header.size()) {
    used += door.read_raw(std::span(header).subspan(used), 1s);
}
```

## See also

[`door::write_raw`](door-write_raw.md),
[`door::suppress_unsolicited_output`](door-suppress_unsolicited_output.md),
[`door::telnet_status`](door-telnet_status.md),
[`door::read_event`](door-read_event.md),
[`door::clear_input`](door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[C++ exceptions](index.md#errors)
