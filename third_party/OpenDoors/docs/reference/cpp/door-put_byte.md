# `door::put_byte` (C++20)

Write a single encoded byte to the text display.

## Synopsis

```cpp
void put_byte(char byte);
```

## Description

The input is already encoded. Carriage return, line feed, backspace, tab and bell
retain their screen meanings. Other byte values are display characters. Character
translation and Telnet escaping may expand remote output. Use `write_raw` for a
binary protocol.

## Return value

Returns `void` on success.

## Errors

V6 gives no per-byte delivery status. Using the door after shutdown
reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.put_byte('>');
d.put_byte(' ');
```

## See also

[`door::emulate_byte`](door-emulate_byte.md),
[`door::write_encoded`](door-write_encoded.md),
[`door::write_raw`](door-write_raw.md),
[`od_putch`](../api/od_putch.md),
[C++ exceptions](index.md#errors)
