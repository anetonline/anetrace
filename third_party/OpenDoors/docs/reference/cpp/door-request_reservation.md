# `door::request_reservation` (C++20)

Join the queue for a named resource without waiting for ownership.

## Synopsis

```cpp
[[nodiscard]] reservation request_reservation(std::string_view name);
```

## Description

Configure the same registry on every node. Use a case-sensitive name of 1 through 31
printable ASCII bytes. Only one ticket may be outstanding per session. Wait for
acquisition before accessing the shared file. Close the file before releasing the
ticket.

## Return value

A `reservation` guard. Scope exit cancels a pending ticket or releases an acquired
one. Explicit `release` reports cleanup failures.

## Errors

An invalid name reports `errc::invalid_argument`. A missing registry, another
outstanding ticket or an I/O failure can prevent the request.

## Example

Include `<fstream>` and configure the [registry](door_builder-registry.md) before opening.
Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto ticket = d.request_reservation("Scores");
if (ticket.wait_for(100ms)) {
    std::ifstream scores("scores.txt");
    // Read the protected file here.
}
ticket.release();
```

## See also

[`door_builder::registry`](door_builder-registry.md),
[`door::reserve`](door-reserve.md),
[`reservation::wait`](reservation-wait.md),
[`reservation::wait_for`](reservation-wait_for.md),
[`reservation::wait_until`](reservation-wait_until.md),
[`reservation::release`](reservation-release.md),
[`od_reserve_request`](../api/od_reserve_request.md),
[C++ exceptions](index.md#errors)
