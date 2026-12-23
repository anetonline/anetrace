# `console::set_attribute` (C++20)

Select an attribute for local personality output.

## Synopsis

```cpp
void set_attribute(unsigned char attribute);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Supply an IBM PC attribute byte. For example, `0x1f` selects bright white on blue.
The setting applies to subsequent output on the local screen.

## Return value

Returns `void` on success.

## Errors

The native procedure supplies no error result.

## Example

Use `opendoors` names.

```cpp
console::set_attribute(0x1f);
console::print("Ready");
```

## See also

[`console::print`](console-print.md),
[`console::set_cursor`](console-set_cursor.md),
[`ODScrnSetAttribute`](../personality/ODScrnSetAttribute.md),
[C++ exceptions](index.md#errors)
