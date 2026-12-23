# `console::print` (C++20)

Print UTF-8 text on the local operator display.

## Synopsis

```cpp
void print(std::string_view text);

#if defined(__cpp_lib_format) && __cpp_lib_format >= 202106L
template<class... Args> requires (sizeof...(Args) > 0)
void print(std::format_string<Args...> fmt, Args&&... args);
#endif
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Text undergoes strict CP437 conversion. When the standard library supports checked
format strings, supply a format and at least one argument for formatted output. A
single string argument prints literally.

## Return value

Returns `void` on success.

## Errors

Unrepresentable text reports `errc::encoding`. Output exceeding `INT_MAX` bytes
reports `errc::invalid_argument`. The formatted overload can propagate formatting
exceptions.

## Example

Use `opendoors` names.

```cpp
console::set_cursor({24, 0});
console::print("Operator online");
```

## See also

[`console::write_encoded`](console-write_encoded.md),
[`console::set_cursor`](console-set_cursor.md),
[`ODScrnDisplayBuffer`](../personality/ODScrnDisplayBuffer.md),
[C++ exceptions](index.md#errors)
