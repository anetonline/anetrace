# `door::read_byte_event_until` (C++20)

Read a byte or extended key against a fixed session deadline.

## Synopsis

```cpp
std::optional<byte_event> read_byte_event_until(std::chrono::milliseconds deadline,
                                                input_mode mode = input_mode::translated);
```

## Description

Pass an absolute millisecond value from the `elapsed` clock. Reuse it when reading
multiple bytes under one time limit.

`input_mode::translated` recognizes terminal sequences and control-key alternatives.
`raw_controls` preserves Ctrl-letter shortcuts but still translates remote DEL
and terminal sequences. `raw` delivers
remote bytes individually, including NUL. These modes return saved bytes first.
Use `cp437` for CP437 input with translated controls or `cp437_raw_controls`
to preserve controls. Both skip malformed UTF-8 and unmappable characters,
including leftover continuation bytes after a raw read. An expired deadline
returns `std::nullopt` without consuming a saved byte. Use
[`read_byte_event(0ms, mode)`](door-read_byte_event.md) for an immediate poll. Use [`read_event`](door-read_event.md) for Unicode.

## Return value

An optional `byte_event` containing `unsigned char byte`, `bool extended` and
`origin source`. An extended event carries a key code. A timeout returns
`std::nullopt`.

## Errors

A negative deadline or one whose seconds exceed the native [`DWORD`](../types.md#dword) range reports
`errc::invalid_argument`. Carrier loss can report `errc::disconnected`. A replayed key can
block a wire byte read with `errc::unsupported`. Consume the event or clear input.

## Example

Use `opendoors` names and `std::chrono_literals` with an active `door& d`.

```cpp
auto end = d.elapsed() + 2s;
while (auto e = d.read_byte_event_until(end, input_mode::raw))
    if (!e->extended && e->byte == 13) break;
```

## See also

[`door::elapsed`](door-elapsed.md),
[`door::read_byte_event`](door-read_byte_event.md),
[`door::read_event_until`](door-read_event_until.md),
[`od_get_input_until`](../api/od_get_input_until.md),
[C++ exceptions](index.md#errors)
