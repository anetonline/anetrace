# `door::suppress_unsolicited_output` (C++20)

Defer unsolicited output during a protocol exchange.

## Synopsis

```cpp
[[nodiscard]] output_guard suppress_unsolicited_output();
```

## Description

Keep suppression in effect from the first protocol byte through the final reply,
including retries. Warnings, chat and shell requests are deferred. Explicit writes,
callbacks, carrier detection, idle checks and session limits remain active. Restoring
output can dispatch pending work and end the session.

Store the returned guard in a named variable. An unnamed temporary restores output at
the end of the expression. Guards may nest. The last restore reinstates the original
setting. Destroy guards before destroying the door.

## Return value

A noncopyable `output_guard`. Use `restore()` to observe restoration failures.

## Errors

An initial failure throws `error`. The guard destructor suppresses restoration
exceptions. Explicit restoration can report `errc::session_ended`.

## Example

Send one acknowledgment on a remote protocol connection. A failed write ends this
exchange. Time literals use `std::chrono_literals`.

```cpp
auto quiet = door.suppress_unsolicited_output();
try {
    std::byte ack{6};
    door.write_raw(std::span(&ack, 1), 1s);
} catch (...) {
    quiet.restore(std::current_exception());
    throw;
}
quiet.restore();
```

## See also

[`door::write_raw`](door-write_raw.md),
[`door::read_raw`](door-read_raw.md),
[`door::reset_inactivity`](door-reset_inactivity.md),
[`output_guard::restore`](output_guard-restore.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[C++ exceptions](index.md#errors)
