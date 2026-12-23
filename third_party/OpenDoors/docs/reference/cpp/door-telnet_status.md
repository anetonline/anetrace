# `door::telnet_status` (C++20)

Sample the effective Telnet BINARY directions.

## Synopsis

```cpp
std::optional<telnet_info> telnet_status() const;
```

## Description

This query reads current transport state without sending a negotiation or waiting for
the peer. Receive and transmit are relative to the door. `telnet_info.mode` is
`telnet_binary::none`, `receive`, `transmit` or `both`. The reported flag records
whether a valid peer STATUS reply has arrived. Before then, the inherited fallback
applies.

Input can process a report that changes either direction. Check again after reads. A
later report cannot repair previously translated NVT bytes. IAC escaping stays active
in BINARY mode.

## Return value

An optional `telnet_info` with `mode` and `reported`. No value for non-Telnet
transports.

## Errors

An absent status is expected on a plain socket or a local session. A failed query can
report `errc::native`. An operation that triggers native shutdown reports
`errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto status = door.telnet_status();
if (status && status->mode != opendoors::telnet_binary::both)
    throw std::runtime_error("Bidirectional BINARY required");
```

## See also

[`door::read_raw`](door-read_raw.md),
[`door::write_raw`](door-write_raw.md),
[`door_builder::telnet_binary_fallback`](door_builder-telnet_binary_fallback.md),
[`od_get_telnet_binary`](../api/od_get_telnet_binary.md),
[C++ exceptions](index.md#errors)
