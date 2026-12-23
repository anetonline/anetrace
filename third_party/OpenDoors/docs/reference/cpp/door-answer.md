# `door::answer` (C++20)

Wait for a printable choice without echo.

## Synopsis

```cpp
char answer(std::string_view choices);
```

## Description

Supply a nonempty sequence of printable ASCII characters (codes 32–126). The call
consumes keys until an ASCII character matches, ignoring case. Navigation keys and
unrelated characters are skipped. Enter cannot be included. Use a decoded key read to
implement a default on Enter. The call neither displays a prompt nor adds a newline.

## Return value

A `char` using the first matching spelling in the choices. For `"YN"`, pressing
lowercase y returns uppercase Y.

## Errors

An empty set, control character or non-ASCII choice reports `errc::invalid_argument`.
Malformed remote UTF-8 reports `errc::encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `errc::disconnected` or `errc::session_ended`
if the kernel has already shut down.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.print("Play again? [YN] ");
if (door.answer("YN") == 'Y') door.println("Starting");
```

## See also

[`door::read_key`](door-read_key.md),
[`door::read_line`](door-read_line.md),
[`door::menu`](door-menu.md),
[`od_get_input`](../api/od_get_input.md),
[C++ exceptions](index.md#errors)
