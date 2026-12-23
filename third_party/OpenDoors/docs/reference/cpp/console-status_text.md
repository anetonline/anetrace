# `console::status_text` (C++20)

Copy the shared personality work buffer.

## Synopsis

```cpp
std::string status_text();
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

The built-in personalities can overwrite this buffer on the next callback. Take a
copy before performing other status work.

## Return value

An owned UTF-8 `std::string` decoded from CP437.

## Errors

Reading the buffer supplies no native error result.

## Example

Use `opendoors` names.

```cpp
auto label = console::status_text();
console::print(label);
```

## See also

[`console::set_status_text`](console-set_status_text.md),
[`console::print`](console-print.md),
[`szStatusText`](../personality/szStatusText.md),
[C++ exceptions](index.md#errors)
