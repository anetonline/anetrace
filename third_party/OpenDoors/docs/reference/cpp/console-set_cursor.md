# `console::set_cursor` (C++20)

Move the local operator cursor to a screen cell.

## Synopsis

```cpp
void set_cursor(position at);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Pass `position{row, column}` with zero-based coordinates. Row 24 and column 0 select
the beginning of the last line. Use rows your personality has reserved for status
output.

## Return value

Returns `void` on success.

## Errors

Rows outside 0 through 24 or columns outside 0 through 79 report
`errc::invalid_argument`.

## Example

Use `opendoors` names.

```cpp
console::set_cursor({24, 0});
console::print("Online");
```

## See also

[`console::print`](console-print.md),
[`console::set_attribute`](console-set_attribute.md),
[`ODScrnSetCursorPos`](../personality/ODScrnSetCursorPos.md),
[C++ exceptions](index.md#errors)
