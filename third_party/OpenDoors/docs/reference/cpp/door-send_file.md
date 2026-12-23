# `door::send_file` (C++20)

Display a file selected for the caller’s terminal.

## Synopsis

```cpp
void send_file(std::string_view path);
```

## Description

Supply a nonempty path to a trusted file. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid. A period in the last component selects an
explicit filename. Otherwise the native library tries `.rip`, `.avt`, `.ans` and
`.asc` in that order, skipping unsupported formats. For example, provide `WELCOME.ans`
and `WELCOME.asc` and request `WELCOME`. The automatic base path must fit in 1020
bytes.

The file can contain display and pause commands. To accept a selection before the file
finishes, use the hotkey menu method.

## Return value

Returns `void` on success.

## Errors

Bad paths can report `errc::invalid_argument` or `errc::encoding`. Failure to open a
file normally reports `errc::native`. A successful return does not guarantee delivery.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.send_file("WELCOME");
```

## See also

[`door::menu`](door-menu.md),
[`door::write_emulated`](door-write_emulated.md),
[`door::terminal`](door-terminal.md),
[`od_send_file`](../api/od_send_file.md),
[C++ exceptions](index.md#errors)
