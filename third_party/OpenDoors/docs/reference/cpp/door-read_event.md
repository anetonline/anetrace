# `door::read_event` (C++20)

Read a complete key together with its origin.

## Synopsis

```cpp
event read_event();
```

## Description

`event.value` holds the key. `event.source` is `origin::local` or `origin::remote`.
Local keyboard bytes use CP437. Remote character decoding follows the connection
encoding. A partial remote UTF-8 sequence survives a timeout or an intervening local
event. Resume decoded reads to finish it. Clearing input discards it.

## Return value

An `event` after a complete key arrives.

## Errors

Malformed remote UTF-8 reports `errc::encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `errc::disconnected` or `errc::session_ended`
if the kernel has already shut down.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto ev = door.read_event();
if (ev.source == opendoors::origin::local) door.println("Local key");
```

## See also

[`door::read_key`](door-read_key.md),
[`door::clear_input`](door-clear_input.md),
[`door::read_event_for`](door-read_event_for.md),
[`od_get_input`](../api/od_get_input.md),
[C++ exceptions](index.md#errors)
