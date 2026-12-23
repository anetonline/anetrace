# `door_builder::telnet_binary_fallback` (C++20)

Describe BINARY directions inherited from the BBS.

## Synopsis

```cpp
door_builder& telnet_binary_fallback(telnet_binary mode);
```

## Description

`telnet_binary` has `none`, `receive`, `transmit` and `both`. Receive means bytes
arriving at the door. Transmit means bytes sent to the peer. This overrides
`OPENDOORS_TELNET_BINARY` without changing the environment or starting negotiation. A
peer STATUS report can supersede the setting during input.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

Invalid mode strings fail during argument parsing. Failure to install a typed fallback
at startup reports `errc::initialization`.

## Example

```cpp
auto cfg = opendoors::door::builder().telnet_binary_fallback(opendoors::telnet_binary::both);
```

## See also

[`door::telnet_status`](door-telnet_status.md),
[`door::write_raw`](door-write_raw.md),
[`door_builder::open`](door_builder-open.md),
[`od_set_telnet_binary_fallback`](../api/od_set_telnet_binary_fallback.md),
[C++ exceptions](index.md#errors)
