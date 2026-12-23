# `door::poll_event` (C++20)

Take a queued event without an initial wait.

## Synopsis

```cpp
std::optional<event> poll_event();
```

## Description

A zero timeout checks the queue without an initial wait. V6 can still wait up to 250
ms between bytes of an escape sequence during a poll. Use a positive remaining time
for a bounded animation frame. Unlike the pending hint, this call consumes a complete
event when available. A partial remote UTF-8 sequence survives a timeout or an
intervening local event. Resume decoded reads to finish it. Clearing input discards
it.

## Return value

An engaged `std::optional<event>` for a key or an empty optional when no complete key
arrives.

## Errors

Malformed remote UTF-8 reports `errc::encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `errc::disconnected` or `errc::session_ended`
if the kernel has already shut down.

## Example

`door` is an active `opendoors::door&`.

```cpp
if (auto ev = door.poll_event()) {
    if (ev->source == opendoors::origin::remote) door.println("Caller key");
}
```

## See also

[`door::read_event_for`](door-read_event_for.md),
[`door::key_pending`](door-key_pending.md),
[`door::clear_input`](door-clear_input.md),
[`od_get_input`](../api/od_get_input.md),
[C++ exceptions](index.md#errors)
