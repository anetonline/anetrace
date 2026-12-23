# `door::emulate_byte` (C++20)

Feed one encoded byte to the terminal emulator.

## Synopsis

```cpp
void emulate_byte(char byte);
```

## Description

The emulator retains incomplete ANSI, AVATAR and RemoteAccess sequences between
calls. A NUL byte produces no output. Process trusted data only. Some codes can
pause for input or substitute caller information.

## Return value

Returns `void` on success.

## Errors

V6 does not report incomplete or unknown sequences. Using the door after shutdown
reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
for (char ch : std::string_view{"\x1b[2J"})
    d.emulate_byte(ch);
```

## See also

[`door::write_emulated`](door-write_emulated.md),
[`door::put_byte`](door-put_byte.md),
[`od_emulate`](../api/od_emulate.md),
[C++ exceptions](index.md#errors)
