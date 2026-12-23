# `door::key_byte` (C++20)

Read one byte from the native line-feed-filtered key queue.

## Synopsis

```cpp
char key_byte(bool wait = true);
```

## Description

Pass `false` for a nonblocking read. Line feeds are discarded, including the second
byte of CRLF. This queue does no extended-key translation. A DOS-style extended key
can arrive as zero and a scan code.

## Return value

One `char`. A nonblocking zero can mean either NUL or no available input. Use
`read_byte_event` to distinguish them or to inspect the input source.

## Errors

Finish a partial decoded key or deliberately discard it with
[`clear_input`](door-clear_input.md) first. Pending decoded input reports
`errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
if (d.key_byte(false) == 27)
    d.println("Cancelled");
```

## See also

[`door::read_byte_event`](door-read_byte_event.md),
[`door::read_key`](door-read_key.md),
[`od_get_key`](../api/od_get_key.md),
[C++ exceptions](index.md#errors)
