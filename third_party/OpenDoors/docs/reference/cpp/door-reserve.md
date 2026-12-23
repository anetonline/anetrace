# `door::reserve` (C++20)

Acquire a named reservation for a short shared-file operation.

## Synopsis

```cpp
[[nodiscard]] reservation reserve(std::string_view name, std::optional<duration> timeout = {});
```

## Description

Configure `door_builder::registry` with the same path for every cooperating node. Use
1–31 printable ASCII bytes for the case-sensitive name. Distinct resources may proceed
independently. V6 allows one outstanding request per session. Local sessions share one
identity. See [multi-node operation](../../guides/multinode.md#named-reservations).

Retain the guard until protected files have been flushed and closed. Use `release()`
to check for errors. The destructor attempts release on scope exit. Omit the timeout
or pass `std::nullopt` to wait indefinitely. Zero requests a single attempt. Finite
waits round up to whole milliseconds. The maximum is 4,294,967,294 ms. The timeout
bounds ticket waiting. It cannot interrupt a blocking filesystem call and does not
bound work after acquisition. Prompt before requesting the ticket.

## Return value

A noncopyable `reservation` holding the ticket.

## Errors

An invalid name reports `errc::invalid_argument`. An expired wait reports
`errc::timeout` and triggers cancellation. An unconfigured registry, a second ticket
or a synchronization error can prevent acquisition. On cancellation failure,
`cleanup_error` can preserve both failures.

## Example

Read a score file with a two-second acquisition budget and a configured registry.
Include `<fstream>`. Time literals use `std::chrono_literals`.

```cpp
auto ticket = door.reserve("Scores", 2s);
std::ifstream file;
file.exceptions(std::ios::failbit | std::ios::badbit);
file.open("scores.txt");
std::string first;
std::getline(file, first);
file.close();
ticket.release();
```

## See also

[`door_builder::registry`](door_builder-registry.md),
[`reservation::release`](reservation-release.md),
[`door::log`](door-log.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[`od_reserve_wait_until`](../api/od_reserve_wait_until.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[C++ exceptions](index.md#errors)
