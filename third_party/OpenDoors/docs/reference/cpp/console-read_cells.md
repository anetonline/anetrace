# `console::read_cells` (C++20)

Copy cells from the local 80-column operator screen.

## Synopsis

```cpp
std::vector<screen_cell> read_cells(rect r);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Use a zero-based inclusive `rect{left, top, right, bottom}`. The full 80 by 25
operator screen is addressable, including reserved status rows.

## Return value

A row-major `std::vector<screen_cell>` with Unicode characters decoded from CP437
and byte attributes.

## Errors

Invalid bounds report `errc::invalid_argument`. A failed read reports
`errc::native`.

## Example

Use `opendoors` names.

```cpp
auto last_row = console::read_cells({0, 24, 79, 24});
```

## See also

[`console::write_cells`](console-write_cells.md),
[`door::read_cells`](door-read_cells.md),
[`ODScrnGetText`](../personality/ODScrnGetText.md),
[C++ exceptions](index.md#errors)
