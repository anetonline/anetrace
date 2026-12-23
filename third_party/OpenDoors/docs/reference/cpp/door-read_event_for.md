# `door::read_event_for` (C++20)

Wait up to a relative timeout for a complete event.

## Synopsis

```cpp
std::optional<event> read_event_for(duration timeout);
```

## Description

Pass a nonnegative `opendoors::duration` (a floating-point millisecond duration) or a
convertible chrono value. Finite waits round up to whole milliseconds. The maximum is
4,294,967,294 ms. A positive wait uses one deadline across input and escape
translation. A partial remote UTF-8 sequence survives a timeout or an intervening
local event. Resume decoded reads to finish it. Clearing input discards it. Recompute
the time left to a fixed deadline after each event when servicing a frame. A zero
timeout checks the queue without an initial wait. V6 can still wait up to 250 ms
between bytes of an escape sequence during a poll. Use a positive remaining time for a
bounded animation frame.

## Return value

An engaged `std::optional<event>` for a key or an empty optional when no complete key
arrives.

## Errors

An invalid wait reports `errc::invalid_argument`. Expiry is a normal result. Malformed
remote UTF-8 reports `errc::encoding` in strict mode. Replacement mode yields U+FFFD.
Carrier loss may report `errc::disconnected` or `errc::session_ended` if the kernel
has already shut down.

## Example

`door` is an active `opendoors::door&`. Time literals use `std::chrono_literals`.

```cpp
if (auto ev = door.read_event_for(50ms)) {
    if (ev->value == opendoors::key{U'q'}) door.println("Quit");
}
```

## See also

[`door::read_event`](door-read_event.md),
[`door::poll_event`](door-poll_event.md),
[`door::key_pending`](door-key_pending.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[C++ exceptions](index.md#errors)
