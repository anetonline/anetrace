# `console::write_encoded` (C++20)

Send a counted byte sequence to the operator display.

## Synopsis

```cpp
void write_encoded(std::string_view bytes);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Pass already encoded display bytes. The length comes from the view, including
embedded NULs. Empty input does nothing. The buffer is borrowed for this call.

## Return value

Returns `void` on success.

## Errors

Lengths exceeding `INT_MAX` report `errc::invalid_argument`. The native procedure
supplies no error result.

## Example

Use `opendoors` names.

```cpp
console::write_encoded("\xC4\xC4\xC4");
```

## See also

[`console::print`](console-print.md),
[`console::set_attribute`](console-set_attribute.md),
[`ODScrnDisplayBuffer`](../personality/ODScrnDisplayBuffer.md),
[C++ exceptions](index.md#errors)
