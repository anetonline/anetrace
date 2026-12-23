# `door::write_encoded` (C++20)

Display a counted buffer of CP437 bytes.

## Synopsis

```cpp
void write_encoded(std::string_view bytes, destination to = destination::both);
```

## Description

Choose `destination::both` to update the screen model and send to the caller, or
`destination::remote` to suppress the local echo and screen update. The buffer can
contain NUL. Ordinary controls affect the display but the model does not interpret
ANSI sequences on this path. Use the emulation method for terminal commands.

Outgoing UTF-8 conversion and Telnet framing still apply. Success gives neither a
delivery acknowledgment nor a resume offset. Use raw I/O for byte protocols.

## Return value

Returns `void` on success.

## Errors

`destination::local` reports `errc::unsupported`. A remote-only write in a local
session reports `errc::unsupported`. A count exceeding the native signed integer range
reports `errc::invalid_argument`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.write_encoded(std::string_view("A\0B", 3));
```

## See also

[`door::write_emulated`](door-write_emulated.md),
[`door::write_raw`](door-write_raw.md),
[`door::print`](door-print.md),
[`od_disp`](../api/od_disp.md),
[C++ exceptions](index.md#errors)
