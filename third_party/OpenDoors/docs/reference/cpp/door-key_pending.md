# `door::key_pending` (C++20)

Check for input without consuming the next key.

## Synopsis

```cpp
bool key_pending() const;
```

## Description

Use this as a hint to interrupt a long calculation. A queued byte can be the start of
a multibyte character, and a replayed sample can be waiting in the decoder. A true
result does not guarantee that a blocking read can finish immediately. Use the event
poll when the next step requires a complete key.

## Return value

A boolean indicating pending input.

## Errors

An operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
if (door.key_pending()) {
    if (auto ev = door.poll_event()) door.println("Input received");
}
```

## See also

[`door::read_event_for`](door-read_event_for.md),
[`door::clear_input`](door-clear_input.md),
[`od_key_pending`](../api/od_key_pending.md),
[C++ exceptions](index.md#errors)
