# `door::menu` (C++20)

Display a file and wait for a valid hotkey.

## Synopsis

```cpp
std::optional<char> menu(std::string_view path, std::string_view choices);
```

## Description

Supply a nonempty display path and a nonempty sequence of printable ASCII choices.
Omit the extension to select a compatible variant. A valid key can interrupt display
before the end of the file. Otherwise the call waits for a choice. Matching ignores
case and returns the spelling in the choices. The binding excludes Enter and other
controls even though the C menu can accept them. Use native path bytes on Unix and
ASCII paths on Windows. Embedded NULs are invalid.

## Return value

A `std::optional<char>` with the key. An empty optional means file open failed. Use
the missing-file result to draw a plain fallback menu.

## Errors

Invalid choices report `errc::invalid_argument`. Other native failures can report
`errc::native`. Complete any partial character and consume any replayed key first.
Otherwise the call reports `errc::unsupported`. Clearing input explicitly discards
both and all queued type-ahead.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto key = door.menu("MAIN", "PQ");
if (!key) {
    door.print("Play or quit? [PQ] ");
    key = door.answer("PQ");
}
```

## See also

[`door::send_file`](door-send_file.md),
[`door::answer`](door-answer.md),
[`door::clear_input`](door-clear_input.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[C++ exceptions](index.md#errors)
