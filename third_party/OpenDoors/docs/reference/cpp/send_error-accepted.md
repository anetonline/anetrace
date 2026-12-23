# `send_error::accepted` (C++20)

Locate the first unaccepted byte of a failed raw write.

## Synopsis

```cpp
std::size_t accepted() const noexcept;
```

## Description

The exception stores a count for this call. It holds no reference to your buffer. Keep
the original span and storage alive. A timeout may leave part of a Telnet escape on
the wire. Retry the exact unaccepted suffix before sending any new data. Count
original input bytes, including an escaped byte only after its full representation has
been accepted. Stop on other errors.

## Return value

A count between zero and the source span size, including on shutdown.

## Errors

The accessor is `noexcept`. Inspect `code()` to distinguish timeout from permanent
failure.

## Example

Include `<array>` and `<iostream>`. Report progress outside the protocol stream. Time
literals use `std::chrono_literals`.

```cpp
std::array<std::byte, 4> header{};
try {
    door.write_raw(header, 200ms);
} catch (const opendoors::send_error& e) {
    std::cerr << header.size() - e.accepted() << " bytes outstanding\n";
    throw;
}
```

## See also

[`door::write_raw`](door-write_raw.md),
[`error::code`](error-code.md),
[`od_send`](../api/od_send.md),
[C++ exceptions](index.md#errors)
