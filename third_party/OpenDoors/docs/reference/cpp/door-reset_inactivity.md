# `door::reset_inactivity` (C++20)

Start a new idle interval and rearm the warning.

## Synopsis

```cpp
void reset_inactivity();
```

## Description

Use this after meaningful protocol progress. The current time becomes the last
activity time. The configured policy, session minutes, queued keys and current I/O
deadlines are unchanged. Resetting the timer does not enable disabled checks or
reverse a shutdown already in progress.

## Return value

Returns `void` on success.

## Errors

An unavailable native input queue can report `errc::native`. An operation that
triggers native shutdown reports `errc::session_ended`.

## Example

During a remote transfer with unsolicited output suppressed, allow one second
for the peer to acknowledge the block. Only an ACK (0x06) counts as progress.
Time literals use `std::chrono_literals`.

```cpp
std::byte reply{};
if (door.read_raw(std::span(&reply, 1), 1s) == 1 && reply == std::byte{0x06})
    door.reset_inactivity();
```

## See also

[`door::inactivity`](door-inactivity.md),
[`door::read_raw`](door-read_raw.md),
[`door::poll`](door-poll.md),
[`od_reset_inactivity`](../api/od_reset_inactivity.md),
[C++ exceptions](index.md#errors)
