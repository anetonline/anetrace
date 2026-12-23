# `console::user_age` (C++20)

Obtain the caller’s age for an operator display.

## Synopsis

```cpp
std::optional<int> user_age();
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

The [native helper](../personality/ODStatGetUserAge.md) uses the caller’s
birthday only for RemoteAccess 2.x `EXITINFO.BBS` and Wildcat `DOOR.SYS`.
Test the optional before using it.

## Return value

An age in years, or `std::nullopt` for the native unknown marker.

## Errors

An unparseable numeric result reports `errc::native`.

## Example

Use `opendoors` names.

```cpp
auto years = console::user_age();
console::print(years ? std::to_string(*years) : "?");
```

## See also

[`console::print`](console-print.md),
[Field catalogue](fields.md),
[`ODStatGetUserAge`](../personality/ODStatGetUserAge.md),
[C++ exceptions](index.md#errors)
