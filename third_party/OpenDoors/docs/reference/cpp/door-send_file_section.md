# `door::send_file_section` (C++20)

Display the lines following a named marker in a display file.

## Synopsis

```cpp
void send_file_section(std::string_view path, std::string_view section);
```

## Description

For a marker line beginning `@#HELP`, pass `"HELP"`. The match is case-sensitive and
tests a prefix, so `MAIN` also matches `MAINMENU`. Display ends at the next marker
or end of file. Use a specific file name or omit the extension for automatic
selection. When supplying separate local and remote files, keep their line layouts
aligned.

## Return value

Returns `void` on success.

## Errors

An empty path or embedded NUL reports `errc::invalid_argument`. Windows requires an
ASCII path. Section names must be NUL-free and at most 253 bytes. File, lookup and
native limit failures throw `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.send_file_section("menus.ans", "HELP");
```

## See also

[`door::send_file`](door-send_file.md),
[`door::menu_bytes`](door-menu_bytes.md),
[`od_send_file_section`](../api/od_send_file_section.md),
[C++ exceptions](index.md#errors)
