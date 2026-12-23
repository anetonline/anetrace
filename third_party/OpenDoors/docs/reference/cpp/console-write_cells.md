# `console::write_cells` (C++20)

Replace a rectangle on the local operator display.

## Synopsis

```cpp
void write_cells(rect r, std::span<const screen_cell> cells);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Supply a zero-based inclusive `rect{left, top, right, bottom}` and one cell for each
position in row-major order. The binding converts the characters to CP437 and
preserves the byte attributes.

## Return value

Returns `void` on success.

## Errors

Invalid bounds outside the 80 by 25 screen or mismatched cell counts report
`errc::invalid_argument`. An unrepresentable character reports `errc::encoding`. A
failed native write reports `errc::native`.

## Example

Use `opendoors` names.

```cpp
auto row = console::read_cells({0, 24, 79, 24});
for (auto& cell : row) cell.attribute = 0x1f;
console::write_cells({0, 24, 79, 24}, row);
```

## See also

[`console::read_cells`](console-read_cells.md),
[`door::write_cells`](door-write_cells.md),
[`ODScrnPutText`](../personality/ODScrnPutText.md),
[C++ exceptions](index.md#errors)
