# `door::menu_bytes` (C++20)

Display a file and accept a hotkey from encoded choices.

## Synopsis

```cpp
std::optional<char> menu_bytes(std::string_view path, std::string_view choices, bool wait = true);
```

## Description

Pass a native file path and a nonempty byte string of allowed keys. V6 can stop
display as soon as a key matches. With `wait = false` it stops looking for input at
end of file. Use `menu` to restrict the list to printable ASCII.

## Return value

An optional matched `char`. A file-open failure or reaching the end without a choice
in nonwaiting mode returns `std::nullopt`.

## Errors

An empty path or embedded NUL reports `errc::invalid_argument`. Windows requires an
ASCII path. Embedded NUL or an empty choice list reports `errc::invalid_argument`.
Finish a partial decoded key or deliberately discard it with
[`clear_input`](door-clear_input.md) first. Pending decoded input reports
`errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
if (auto key = d.menu_bytes("welcome", "Q\r", false); key && *key == 'Q')
    d.println("Skipped");
```

## See also

[`door::menu`](door-menu.md),
[`door::answer_byte`](door-answer_byte.md),
[`door::send_file`](door-send_file.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[C++ exceptions](index.md#errors)
